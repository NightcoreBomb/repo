/**
 * console.c — AO Console: власник UART TX і командний інтерфейс (FR-11). Замінює задачу cmd
 * ЛР4, сповіщення від RX ISR (тепер — подія LINE з рядком) і м'ютекс UART (тепер у консоль
 * пише лише Console: інші AO надсилають готові рядки подією LOG).
 *
 * Плоска машина з одним станом serving: команди ті самі, що в ЛР3–ЛР4 (формат відповідей
 * незмінний — tools/lr3_metrics.py), нові: `qstat`, `tasks`. Команди, що стосуються інших AO,
 * стають подіями до власника відповідного стану (таблиця в docs/qp-design.md §4).
 */
#include <stdlib.h>
#include <string.h>
#include "ao.h"
#include "meas.h"
#include "plat.h"
#include "status.h"
#include "os.h"
#include "bsp.h"

Q_DEFINE_THIS_MODULE("console")

typedef struct {
  QActive super;
  bool evt;                      /* `evt on|off`: друкувати рядки EVT */
  bool sd_ok;
  uint8_t mode;                  /* копія режиму (подія MODE) — для `stats` */
  uint8_t st_wait;               /* П-46: `status`, що чекають одного SNAPSHOT */
  uint8_t oled_mode;
  uint16_t telem_ms, dir_blocks;
  uint32_t busy_us;
  int fault;
} Console;

static Console l_console;
QActive * const AO_Console = &l_console.super;

static QState Console_initial(Console *me, void const *par);
static QState Console_serving(Console *me, QEvt const *e);

void Console_ctor(bool sd_ok, uint16_t dir_blocks)
{
  Console *me = &l_console;
  QActive_ctor(&me->super, Q_STATE_CAST(&Console_initial));
  me->evt = true;
  me->sd_ok = sd_ok;
  me->dir_blocks = dir_blocks;
  me->telem_ms = TELEM_PERIOD_MS;
}

static QState Console_initial(Console *me, void const *par)
{
  Q_UNUSED_PAR(par);
  return Q_TRAN(&Console_serving);
}

static void post_cfg(Console *me, QActive *to, uint8_t key, int32_t a, int32_t b, int32_t c)
{
  Q_UNUSED_PAR(me);
  CfgEvt *e = Q_NEW(CfgEvt, CFG_SIG);
  e->key = key; e->a = a; e->b = b; e->c = c;
  QACTIVE_POST(to, &e->super, &me->super);
}

static void post_u32(Console *me, QActive *to, enum_t sig, uint32_t v)
{
  Q_UNUSED_PAR(me);
  U32Evt *e = Q_NEW(U32Evt, sig);
  e->v = v;
  QACTIVE_POST(to, &e->super, &me->super);
}

#ifndef LR5_QPTEST
static void help(void)
{
  plat_log("cmds: status mode calib dump stats hist evt telem oled rate load angle fault note "
           "reset tasks qstat trace\r\n");
}
#endif

/* Ціле зі знаком (замість strtol newlib). *end — куди дочитали. */
static long parse_long(const char *p, const char **end)
{
  while (*p == ' ') p++;
  int neg = (*p == '-');
  if (neg || *p == '+') p++;
  long v = 0;
  while (*p >= '0' && *p <= '9') v = v * 10 + (*p++ - '0');
  if (end) *end = p;
  return neg ? -v : v;
}

static void command(Console *me, char *line)
{
  char *arg = strchr(line, ' ');
  if (arg) *arg++ = '\0'; else arg = line + strlen(line);
  long v = parse_long(arg, NULL);

  if (!strcmp(line, "status")) {                     /* знімок — у Sensor; друк — SNAPSHOT */
    /* П-46: поки запит у дорозі, наступні `status` не створюють нових SNAPSHOT (пул 3): пачка з трьох
       команд у S3 тримала до 10 знімків у черзі Console — пул 3 мав 0 вільних блоків з 10 */
    if (me->st_wait++) return;
    QueryEvt *q = Q_NEW(QueryEvt, QUERY_SIG);
    q->reply = &me->super;
    q->kind = Q_STATUS;
    QACTIVE_POST(AO_Sensor, &q->super, &me->super);
    return;
  }
  else if (!strcmp(line, "mode")) {
    uint32_t m = !strcmp(arg, "live") ? MODE_LIVE : !strcmp(arg, "rec") ? MODE_REC
               : !strcmp(arg, "play") ? MODE_PLAY : 3u;
    post_u32(me, AO_Controller, MODE_REQ_SIG, m);
  }
  else if (!strcmp(line, "calib") || !strcmp(line, "dump")) {
    post_u32(me, AO_Capture, CAPTURE_REQ_SIG, line[0] == 'c' ? CAP_CALIB : CAP_DUMP);
    return;                                          /* OK calib — після завершення (Capture) */
  }
  else if (!strcmp(line, "stats")) {
    if (!strcmp(arg, "reset")) { meas_reset(); plat_log("STATS reset\r\n"); }
    else meas_print_stats(app_mode_str(me->mode), me->oled_mode, me->telem_ms, me->busy_us);
  }
  else if (!strcmp(line, "hist"))  meas_print_hist();
  else if (!strcmp(line, "evt"))   me->evt = !strcmp(arg, "on");
  else if (!strcmp(line, "telem")) {
    me->telem_ms = (uint16_t)(v > 0 ? v : 0);
    post_cfg(me, AO_Telem, CFG_TELEM, me->telem_ms, 0, 0);
  }
  else if (!strcmp(line, "oled")) {
    me->oled_mode = (uint8_t)(v > 2 ? 2 : (v < 0 ? 0 : v));
    post_cfg(me, AO_Display, CFG_OLED, me->oled_mode, 0, 0);
  }
#ifndef LR5_QPTEST
  else if (!strcmp(line, "rate")) {
    if (v >= 10 && v <= 2000) {
      /* період — ціле число тіків (часова подія), як у ЛР4: 400 Гц при 1 кГц → 2 мс… 3 мс */
      uint32_t us = 1000000u / (uint32_t)v, tick_us = 1000000u / BSP_TICKS_PER_SEC;
      us = (us / tick_us) * tick_us;
      if (!us) us = tick_us;
      g_meas.jit_imu.period_us = us;
      meas_reset();
      post_cfg(me, AO_Sensor, CFG_RATE, (int32_t)us, 0, 0);
      plat_log("RATE period_us=%lu hz=%lu\r\n", (unsigned long)us, (unsigned long)(1000000u / us));
    }
  }
#endif
  else if (!strcmp(line, "load")) {
    me->busy_us = (uint32_t)(v > 0 ? v : 0);
    post_cfg(me, AO_Capture, CFG_LOAD, (int32_t)me->busy_us, 0, 0);
  }
#ifndef LR5_QPTEST
  else if (!strcmp(line, "angle")) {
    const char *end;
    int on = strcmp(arg, "off") != 0;
    long p = parse_long(arg, &end), r = parse_long(end, NULL);
    post_cfg(me, AO_Sensor, CFG_ANGLE, on, (int32_t)p, (int32_t)r);
  }
#endif
  else if (!strcmp(line, "fault")) {
    me->fault = strstr(arg, "1") != NULL;
    post_cfg(me, AO_Bus, CFG_FAULT, me->fault, 0, 0);
    plat_log("FAULT i2c=%d\r\n", me->fault);
  }
  else if (!strcmp(line, "note"))  { plat_log("NOTE %s\r\n", arg); return; }
  else if (!strcmp(line, "reset")) plat_reset();
#ifndef LR5_QPTEST
  else if (!strcmp(line, "help"))  help();
#else
  else if (!strcmp(line, "qp"))    { qpt_command(&me->super, arg); return; }
#endif
  else if (!strcmp(line, "tasks")) { bsp_tasks_report(); return; }
  else if (!strcmp(line, "qstat")) { bsp_qstat_report(); return; }
#ifndef LR5_QPTEST
  else if (!strcmp(line, "trace")) bsp_trace_pins(!strcmp(arg, "pins"));
#endif
  else { plat_log("ERR unknown '%s'\r\n", line); return; }
  if (strcmp(line, "stats") && strcmp(line, "hist")) plat_log("OK %s\r\n", line);
}

static void print_status(Console *me, SnapEvt const *s)
{
  plat_log("STATUS mode=%s pitch_cd=%ld roll_cd=%ld pan_us=%u tilt_us=%u dz_cd=%ld imu=%s sd=%d "
           "dir=%u t=%lu\r\n", app_mode_str(s->mode), (long)s->pitch_cd, (long)s->roll_cd,
           s->pan_us, s->tilt_us, (long)s->dz_cd, st_str(s->imu_st), me->sd_ok, me->dir_blocks,
           (unsigned long)plat_millis());
}

static QState Console_serving(Console *me, QEvt const *e)
{
  switch (e->sig) {
    case LINE_SIG: {
      LineEvt const *l = Q_EVT_CAST(LineEvt);
      uint32_t t0 = plat_cycles();
      char line[sizeof l->s];
      if (l->t_eol_cyc) perf_add_us(&g_meas.lat[L_CMD], meas_cyc_us(t0 - l->t_eol_cyc));
      memcpy(line, l->s, sizeof line);             /* подія — лише для читання */
      command(me, line);
      meas_done(T_CMD, t0);
      return Q_HANDLED();
    }
    case LOG_SIG: {                                /* рядок від іншого AO → UART */
      LogEvt const *l = Q_EVT_CAST(LogEvt);
      if (!me->evt && !strncmp(l->s, "EVT ", 4)) return Q_HANDLED();
      uint32_t t0 = plat_cycles();
      plat_log("%s", l->s);
      meas_done(B_UART_LINE, t0);
      return Q_HANDLED();
    }
    case SNAPSHOT_SIG:                             /* одна відповідь на кожен `status` з пачки */
      do print_status(me, Q_EVT_CAST(SnapEvt)); while (me->st_wait && --me->st_wait);
      return Q_HANDLED();
    case READY_SIG:   /* П-37: початковий перехід QP виконує ще в QActive_start (до планувальника) — рано */
      plat_log("READY (type 'help')\r\n");
      return Q_HANDLED();
    case DIR_INFO_SIG:
      me->dir_blocks = (uint16_t)Q_EVT_CAST(U32Evt)->v;
      return Q_HANDLED();
    case MODE_SIG:
      me->mode = (uint8_t)Q_EVT_CAST(U32Evt)->v;
      return Q_HANDLED();
    default:
      return Q_SUPER(&QHsm_top);
  }
}
