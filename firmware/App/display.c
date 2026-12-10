/**
 * display.c — AO Display: OLED 4 рядки (FR-10). Замінює задачу oled ЛР4: дані — знімок від
 * Sensor (а не читання чужих змінних), кожна транзакція I²C — запит до Bus (а не м'ютекс).
 *
 * Режими `oled 0|1|2` ті самі, що в ЛР3–ЛР4: 0 — увесь кадр (20 транзакцій) за період 200 мс,
 * 1 — рядок (5 транзакцій) кожні 50 мс, 2 — одна транзакція кожні 10 мс.
 *
 * Машина станів (docs/statecharts/display.puml):
 *   idle      — OLED_TICK → QUERY до Sensor → drawing
 *   drawing   — SNAPSHOT/BUS_DONE → наступна транзакція; останню виконано → idle;
 *               OLED_TICK під час кадру — пропущений період (кадр ще не намальовано)
 *   absent    — OLED не знайдено при старті (FR-12): нічого не робить
 */
#include <stdlib.h>
#include <string.h>
#include "ao.h"
#include "meas.h"
#include "plat.h"
#include "status.h"

Q_DEFINE_THIS_MODULE("display")

#define OLED_LINES 4u
/* П-39: обмін Bus — один RTC-крок пріоритету 8, і поки він триває, тік Sensor (6) чекає. 32 Б
   даних OLED @100 кГц ≈ 3.3 мс → джитер Sensor до 4.5 мс (S1–S2 першого прогону). Шматок 8 Б
   ≈ 1 мс: довгий обмін поділено на короткі кроки, як вимагає модель AO */
#define OLED_CHUNK 8u
#define OLED_PARTS (1u + (SSD1306_LINE_BYTES + OLED_CHUNK - 1u) / OLED_CHUNK)   /* вікно + 16 шматків ≤ 8 Б */

typedef struct {
  QActive super;
  QTimeEvt tick;
  bool oled_ok;
  uint8_t mode, step, left;
  uint32_t t0, next;
  SnapEvt snap;                          /* копія знімка (подія дійсна лише до кінця кроку) */
  uint8_t buf[SSD1306_LINE_BYTES];
  uint16_t hash[OLED_LINES];             /* П-43: що вже показано в рядку (рядок без змін не шлемо) */
  uint8_t valid;
} Display;

static Display l_display;
QActive * const AO_Display = &l_display.super;

static QState Display_initial(Display *me, void const *par);
static QState Display_absent(Display *me, QEvt const *e);
static QState Display_active(Display *me, QEvt const *e);
static QState Display_idle(Display *me, QEvt const *e);
static QState Display_drawing(Display *me, QEvt const *e);

void Display_ctor(bool oled_ok)
{
  Display *me = &l_display;
  QActive_ctor(&me->super, Q_STATE_CAST(&Display_initial));
  QTimeEvt_ctorX(&me->tick, &me->super, OLED_TICK_SIG, 0U);
  me->oled_ok = oled_ok;
}

static uint32_t period_ms(Display *me)
{
  uint32_t steps = me->mode == 0 ? 1u : (me->mode == 1 ? OLED_LINES : OLED_LINES * OLED_PARTS);
  return OLED_PERIOD_MS / steps;
}

static void arm(Display *me)
{
  (void)QTimeEvt_disarm(&me->tick);
  me->next = plat_millis();
  ao_arm_next(&me->tick, &me->next, period_ms(me));
}

static QState Display_initial(Display *me, void const *par)
{
  Q_UNUSED_PAR(par);
  if (!me->oled_ok) return Q_TRAN(&Display_absent);
  arm(me);
  return Q_TRAN(&Display_idle);
}

static QState Display_absent(Display *me, QEvt const *e)
{
  (void)me; (void)e;
  return Q_SUPER(&QHsm_top);
}

static void line_text(Display *me, unsigned line, char *s, size_t n)
{
  SnapEvt const *a = &me->snap;
  int32_t p = a->pitch_cd, r = a->roll_cd;
  switch (line) {
    case 0: plat_fmt(s, n, "%-4s DZ %ld.%ld %s", app_mode_str(a->mode), (long)(a->dz_cd / 100),
                     (long)(a->dz_cd % 100 / 10), a->imu_st == ST_OK ? "" : "IMU!"); break;
    case 1: plat_fmt(s, n, "P%c%ld.%02ld R%c%ld.%02ld", p < 0 ? '-' : '+', (long)(abs(p) / 100),
                     (long)(abs(p) % 100), r < 0 ? '-' : '+', (long)(abs(r) / 100), (long)(abs(r) % 100)); break;
    case 2: plat_fmt(s, n, "PAN %u TLT %u", a->pan_us, a->tilt_us); break;
    default:
      if (a->mode == MODE_REC) plat_fmt(s, n, "REC %u S", a->rec_s);
      else if (a->mode == MODE_PLAY) plat_fmt(s, n, "PLAY %u/%u", a->play_s, a->play_total_s);
      else plat_fmt(s, n, "T %lu S", (unsigned long)(plat_millis() / 1000u));
  }
}

static uint16_t text_hash(const char *s)
{
  uint16_t h = 0x9DC5u;
  while (*s) h = (uint16_t)((h ^ (uint8_t)*s++) * 0x0193u);
  return h;
}

/* Наступна транзакція кадру → Bus. Частина 0 рядка — вікно (рендер тексту тут же).
   П-43: рядок, текст якого не змінився з минулого показу, пропускається без обміну (у PLAY/LIVE
   змінюються 1–2 рядки з 4). false — до кінця кроків кадру обмінів більше немає. */
static bool next_txn(Display *me)
{
  for (;;) {
    unsigned line = me->step / OLED_PARTS, part = me->step % OLED_PARTS;
    char s[24];
    if (part == 0) {
      line_text(me, line, s, sizeof s);
      uint16_t h = text_hash(s);
      if ((me->valid & (1u << line)) && me->hash[line] == h) {
        unsigned k = me->left < OLED_PARTS ? me->left : OLED_PARTS;
        me->step = (uint8_t)((me->step + OLED_PARTS) % (OLED_LINES * OLED_PARTS));
        if (me->step == 0) g_meas.oled_frames++;
        me->left = (uint8_t)(me->left - k);
        if (me->left == 0) return false;
        continue;
      }
      me->hash[line] = h;
      me->valid |= (uint8_t)(1u << line);
      ssd1306_render_line(s, me->buf);
    }
    BusReqEvt *r = Q_NEW(BusReqEvt, BUS_REQ_SIG);
    r->reply = &me->super;
    if (part == 0) {
      r->op = BUS_OLED_WIN;
      r->d[0] = (uint8_t)line;
    } else {
      size_t off = (part - 1u) * OLED_CHUNK, k = SSD1306_LINE_BYTES - off < OLED_CHUNK ? SSD1306_LINE_BYTES - off : OLED_CHUNK;
      r->op = BUS_OLED_DATA;
      r->n = (uint8_t)k;
      memcpy(r->d, me->buf + off, k);
    }
#ifdef LR5_MUTEX
    if (part == OLED_PARTS - 1u) r->op |= 0x80u;    /* останній шматок рядка — звільнити м'ютекс */
    bus_direct(r);                                  /* §9.3.1: м'ютекс тримається весь рядок */
#else
    QACTIVE_POST(AO_Bus, &r->super, &me->super);
#endif
    return true;
  }
}

static QState Display_active(Display *me, QEvt const *e)
{
  switch (e->sig) {
    case CFG_SIG:
      if (Q_EVT_CAST(CfgEvt)->key != CFG_OLED) return Q_HANDLED();
      me->mode = (uint8_t)Q_EVT_CAST(CfgEvt)->a;
      me->step = 0;
      arm(me);
      return Q_HANDLED();
    default:
      return Q_SUPER(&QHsm_top);
  }
}

static QState Display_idle(Display *me, QEvt const *e)
{
  switch (e->sig) {
    case OLED_TICK_SIG: {
      ao_arm_next(&me->tick, &me->next, period_ms(me));
      QueryEvt *q = Q_NEW(QueryEvt, QUERY_SIG);
      q->reply = &me->super;
      q->kind = Q_OLED;
      QACTIVE_POST(AO_Sensor, &q->super, &me->super);
      return Q_TRAN(&Display_drawing);
    }
    default:
      return Q_SUPER(&Display_active);
  }
}

static QState Display_drawing(Display *me, QEvt const *e)
{
  switch (e->sig) {
    case Q_ENTRY_SIG:
      me->t0 = plat_cycles();
      me->left = (uint8_t)(me->mode == 0 ? OLED_LINES * OLED_PARTS : (me->mode == 1 ? OLED_PARTS : 1u));
      return Q_HANDLED();
    case Q_EXIT_SIG:
      meas_done(T_OLED, me->t0);
      return Q_HANDLED();
    case SNAPSHOT_SIG:
      me->snap = *Q_EVT_CAST(SnapEvt);
      if (!next_txn(me)) return Q_TRAN(&Display_idle);
      return Q_HANDLED();
    case BUS_DONE_SIG:                             /* помилку I²C рахує Bus; кадр продовжуємо */
      if (Q_EVT_CAST(BusDoneEvt)->st != ST_OK) me->valid = 0;   /* рядок міг не дійти — перемалювати */
      me->step = (uint8_t)((me->step + 1u) % (OLED_LINES * OLED_PARTS));
      if (me->step == 0) g_meas.oled_frames++;
      if (--me->left == 0) return Q_TRAN(&Display_idle);
      if (!next_txn(me)) return Q_TRAN(&Display_idle);
      return Q_HANDLED();
    case OLED_TICK_SIG:                            /* кадр ще малюється — період пропущено */
      ao_arm_next(&me->tick, &me->next, period_ms(me));
      return Q_HANDLED();
    default:
      return Q_SUPER(&Display_active);
  }
}
