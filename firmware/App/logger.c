/**
 * logger.c — AO Logger: власник microSD і журналу траєкторії (FR-07..FR-09).
 * Замінює задачу journal ЛР4, чергу q_rec (тепер — події REC_SAMPLE) і м'ютекс журналу/SD
 * (тепер SD чіпає лише Logger; dump читає блоки через нього, запитами DUMP_REQ).
 *
 * Машина станів (docs/statecharts/logger.puml):
 *   nosd          — SD не готова при старті: на DUMP_REQ — помилка
 *   ready         — суперстан: MODE → відповідний підстан; DUMP_REQ — читання для Capture
 *     idle        — LIVE: записи REC_SAMPLE запізнілі — ігноруються
 *     recording   — REC_SAMPLE → кодування → блок на SD; exit: дописати блок і каталог
 *     playing     — PLAY_TICK кожні 20 мс → PLAY_POS для Sensor; кінець журналу → PLAY done
 * Запис блоку на SD — один RTC-крок ≈ 4.5 мс (драйвер SPI на опитуванні; ділити блок на
 * частини протокол SD не дозволяє). Sensor (6) вищий за Logger (5) і витісняє цей крок.
 */
#include <string.h>
#include "ao.h"
#include "meas.h"
#include "plat.h"
#include "status.h"

Q_DEFINE_THIS_MODULE("logger")

typedef struct {
  QActive super;
  QTimeEvt play_tick;
  uint32_t play_next;
#ifdef LR5_QPTEST
  QTimeEvt qpt;                       /* стенд §9.2 (інверсія): навантаження CPU кожен тік */
#endif
  sdcard_t *sd;
  traj_dir_t dir;
  bool dir_ok;
  traj_enc_t enc;
  uint32_t rec_prev;
  uint16_t play_blk, play_i, play_n;
  uint32_t play_t0, play_records;
  bool play_done;
  int32_t rd_blk_no;                  /* номер блоку в rd_blk (-1 — немає) */
  uint8_t blk[TRAJ_BLOCK];            /* запис / відтворення */
#ifndef LR5_QPTEST
  uint8_t rd_blk[TRAJ_BLOCK];         /* читання для dump — окремий буфер, як у ЛР4 */
#endif
} Logger;

static Logger l_logger;
QActive * const AO_Logger = &l_logger.super;

static bool s_sd_ok;

static QState Logger_initial(Logger *me, void const *par);
static QState Logger_nosd(Logger *me, QEvt const *e);
static QState Logger_ready(Logger *me, QEvt const *e);
static QState Logger_idle(Logger *me, QEvt const *e);
static QState Logger_recording(Logger *me, QEvt const *e);
static QState Logger_playing(Logger *me, QEvt const *e);

static int sd_read(Logger *me, uint32_t lba, uint8_t *buf);

/* До будь-яких викликів QP (main.c): перша критична секція QP до старту планувальника лишає
   переривання вимкненими (журнал ЛР4 П-22), а читанню SD потрібні таймаути за uwTick */
bool Logger_load(sdcard_t *sd, bool sd_ok, traj_dir_t *dir_out)
{
  Logger *me = &l_logger;
  me->sd = sd;
  me->rd_blk_no = -1;
  s_sd_ok = sd_ok;
  me->dir_ok = sd_ok && sd_read(me, TRAJ_DIR_LBA, me->blk) == ST_OK && traj_dir_read(me->blk, &me->dir);
  if (!me->dir_ok) memset(&me->dir, 0, sizeof me->dir);
  *dir_out = me->dir;
  return me->dir_ok;
}

void Logger_ctor(void)
{
  Logger *me = &l_logger;
  QActive_ctor(&me->super, Q_STATE_CAST(&Logger_initial));
  QTimeEvt_ctorX(&me->play_tick, &me->super, PLAY_TICK_SIG, 0U);
#ifdef LR5_QPTEST
  QTimeEvt_ctorX(&me->qpt, &me->super, QPT_TICK_SIG, 0U);
#endif
}

static QState Logger_initial(Logger *me, void const *par)
{
  Q_UNUSED_PAR(par);
  QActive_subscribe(&me->super, MODE_SIG);
  return s_sd_ok ? Q_TRAN(&Logger_idle) : Q_TRAN(&Logger_nosd);
}

static int sd_write(Logger *me, uint32_t lba, const uint8_t *buf)
{
  plat_probe(PROBE_LONG, true);
  uint32_t t0 = plat_cycles();
  int s = sd_write_block(me->sd, lba, buf);
  meas_done(B_SD_WRITE, t0);
  plat_probe(PROBE_LONG, false);
  return s;
}

static int sd_read(Logger *me, uint32_t lba, uint8_t *buf)
{
  plat_probe(PROBE_LONG, true);
  uint32_t t0 = plat_cycles();
  int s = sd_read_block(me->sd, lba, buf);
  meas_done(B_SD_READ, t0);
  plat_probe(PROBE_LONG, false);
  return s;
}

static void dir_info(Logger *me)
{
  U32Evt *e = Q_NEW(U32Evt, DIR_INFO_SIG);
  e->v = me->dir.blocks;
  QACTIVE_POST(AO_Console, &e->super, &me->super);
}

/* ---------- запис ---------- */
static void rec_flush(Logger *me)
{
  if (me->enc.n == 0) return;
  traj_enc_finish(&me->enc);
  if (sd_write(me, TRAJ_DIR_LBA + 1u + g_meas.rec_blocks, me->blk) == ST_OK) g_meas.rec_blocks++;
  else ao_log(&me->super, "ERR sd_write blk=%u\r\n", g_meas.rec_blocks);
  me->enc.n = 0;
#ifdef LR5_QPTEST
  for (uint32_t k = 0; k < g_qpt.log_block_ms; k++) qpt_block_ms(1);   /* §9.3.2: «while (busy) vTaskDelay(1)» */
#endif
}

static void rec_add(Logger *me, RecEvt const *r)
{
  uint32_t t0 = plat_cycles();
  meas_t *m = &g_meas;
  if (m->rec_records) {
    uint32_t dt = r->t_ms - me->rec_prev;
    if (dt > REC_GAP_MS) m->rec_gaps++;
    if (dt > m->rec_max_int) m->rec_max_int = dt;
  }
  me->rec_prev = r->t_ms;
  m->rec_records++;
  if (traj_enc_add(&me->enc, r->pan, r->tilt)) {
    rec_flush(me);
    if (m->rec_blocks >= TRAJ_MAX_BLOCKS) ao_log(&me->super, "REC full\r\n");
    else traj_enc_begin(&me->enc, me->blk, m->rec_blocks, m->rec_records * REC_PERIOD_MS);
  }
  meas_done(T_REC, t0);
}

static void rec_stop(Logger *me)
{
  meas_t *m = &g_meas;
  rec_flush(me);
  me->dir.blocks = m->rec_blocks;
  me->dir.records = m->rec_records;
  me->dir.duration_ms = m->rec_records * REC_PERIOD_MS;
  me->dir.period_ms = REC_PERIOD_MS;
  traj_dir_write(me->blk, &me->dir);
  me->dir_ok = (sd_write(me, TRAJ_DIR_LBA, me->blk) == ST_OK);
  me->rd_blk_no = -1;                          /* журнал змінився — кеш dump недійсний */
  ao_log(&me->super, "REC stop records=%lu blocks=%u duration_ms=%lu gaps=%lu max_int_ms=%lu\r\n",
         (unsigned long)m->rec_records, m->rec_blocks, (unsigned long)me->dir.duration_ms,
         (unsigned long)m->rec_gaps, (unsigned long)m->rec_max_int);
  ao_log(&me->super, "EVT t_us=%lu name=rec_stop\r\n", (unsigned long)plat_us());
  dir_info(me);
}

/* ---------- відтворення ---------- */
static bool play_load(Logger *me)
{
  if (me->play_blk >= me->dir.blocks) return false;
  if (sd_read(me, TRAJ_DIR_LBA + 1u + me->play_blk, me->blk) != ST_OK) return false;
  int n = traj_block_check(me->blk, me->play_blk);
  if (n < 0) { ao_log(&me->super, "ERR play blk=%u crc\r\n", me->play_blk); return false; }
  me->play_n = (uint16_t)n;
  me->play_i = 0;
  return true;
}

static void play_step(Logger *me)
{
  uint32_t t0 = plat_cycles();
  if (me->play_i >= me->play_n) {
    me->play_blk++;
    if (!play_load(me)) {
      me->play_done = true;
      (void)QTimeEvt_disarm(&me->play_tick);
      ao_log(&me->super, "PLAY done records=%lu duration_ms=%lu rec_ms=%lu\r\n",
             (unsigned long)me->play_records, (unsigned long)(plat_millis() - me->play_t0),
             (unsigned long)me->dir.duration_ms);
      ao_log(&me->super, "EVT t_us=%lu name=play_done\r\n", (unsigned long)plat_us());
      meas_done(T_PLAY, t0);
      return;
    }
  }
  PosEvt *p = Q_NEW(PosEvt, PLAY_POS_SIG);
  traj_block_step(me->blk, me->play_i++, &p->pan, &p->tilt);
  me->play_records++;
  p->play_s = (uint16_t)(me->play_records / 50u);
  p->total_s = (uint16_t)(me->dir.duration_ms / 1000u);
  QACTIVE_POST(AO_Sensor, &p->super, &me->super);   /* серво — власність Sensor */
  meas_done(T_PLAY, t0);
}

/* ---------- dump: читання для Capture ---------- */
#ifndef LR5_QPTEST
static void dump_reply(Logger *me, DumpReqEvt const *q, bool sd)
{
  DumpDataEvt *d = Q_NEW(DumpDataEvt, DUMP_DATA_SIG);
  d->blk = q->blk;
  d->off = q->off;
  d->st = ST_OK;
  if (!sd || !me->dir_ok) {
    d->st = ST_ENORESP;
  } else if (q->blk == DUMP_INFO) {            /* каталог: blk = блоків, off = записів */
    d->blk = me->dir.blocks;
    d->off = (uint16_t)me->dir.records;
  } else {
    if (me->rd_blk_no != (int32_t)q->blk) {
      d->st = (int8_t)sd_read(me, TRAJ_DIR_LBA + 1u + q->blk, me->rd_blk);
      me->rd_blk_no = d->st == ST_OK ? (int32_t)q->blk : -1;
    }
    if (d->st == ST_OK) memcpy(d->d, &me->rd_blk[q->off], sizeof d->d);
  }
  QACTIVE_POST(q->reply, &d->super, &me->super);
}
#endif

static QState Logger_nosd(Logger *me, QEvt const *e)
{
  switch (e->sig) {
#ifndef LR5_QPTEST
    case DUMP_REQ_SIG:
      dump_reply(me, Q_EVT_CAST(DumpReqEvt), false);
      return Q_HANDLED();
#endif
    default:
      return Q_SUPER(&QHsm_top);                 /* MODE, REC_SAMPLE — Controller не пускає без SD */
  }
}

static QState Logger_ready(Logger *me, QEvt const *e)
{
  switch (e->sig) {
    case MODE_SIG: {
      uint32_t m = Q_EVT_CAST(U32Evt)->v;
      return m == MODE_REC ? Q_TRAN(&Logger_recording)
           : (m == MODE_PLAY ? Q_TRAN(&Logger_playing) : Q_TRAN(&Logger_idle));
    }
#ifndef LR5_QPTEST
    case DUMP_REQ_SIG:
      dump_reply(me, Q_EVT_CAST(DumpReqEvt), true);
      return Q_HANDLED();
#endif
#ifdef LR5_QPTEST
    case CFG_SIG:
      if (Q_EVT_CAST(CfgEvt)->key != CFG_QP_MID) return Q_HANDLED();
      (void)QTimeEvt_disarm(&me->qpt);
      /* fall through */
    case QPT_TICK_SIG:                       /* §9.2: CPU зайнятий mid_us кожен тік */
      if (!g_qpt.mid_us) return Q_HANDLED();
      if (e->sig == QPT_TICK_SIG) qpt_spin_us(g_qpt.mid_us);
      (void)QTimeEvt_disarm(&me->qpt);
      QTimeEvt_armX(&me->qpt, 1U, 0U);
      return Q_HANDLED();
#endif
    default:
      return Q_SUPER(&QHsm_top);
  }
}

static QState Logger_idle(Logger *me, QEvt const *e)
{
  switch (e->sig) {
    case Q_ENTRY_SIG:
      if (me->dir.blocks || me->dir_ok) dir_info(me);
      return Q_HANDLED();
    default:                                       /* REC_SAMPLE, PLAY_TICK — запізнілі */
      return Q_SUPER(&Logger_ready);
  }
}

static QState Logger_recording(Logger *me, QEvt const *e)
{
  switch (e->sig) {
    case Q_ENTRY_SIG: {
      meas_t *m = &g_meas;
      m->rec_records = m->rec_blocks = 0;
      m->rec_gaps = m->rec_max_int = m->rec_drops = 0;
      traj_enc_begin(&me->enc, me->blk, 0, 0);
      return Q_HANDLED();
    }
    case Q_EXIT_SIG:                               /* за будь-якого виходу — дописати журнал */
      rec_stop(me);
      return Q_HANDLED();
    case REC_SAMPLE_SIG:
      if (g_meas.rec_blocks < TRAJ_MAX_BLOCKS) rec_add(me, Q_EVT_CAST(RecEvt));
      return Q_HANDLED();
    default:
      return Q_SUPER(&Logger_ready);
  }
}

static QState Logger_playing(Logger *me, QEvt const *e)
{
  switch (e->sig) {
    case Q_ENTRY_SIG:
      me->play_blk = 0;
      me->play_records = 0;
      me->play_t0 = plat_millis();
      me->play_done = !me->dir_ok || !play_load(me);
      if (me->play_done) ao_log(&me->super, "ERR no recording\r\n");
      else { me->play_next = me->play_t0; ao_arm_next(&me->play_tick, &me->play_next, REC_PERIOD_MS); }
      return Q_HANDLED();
    case Q_EXIT_SIG:
      (void)QTimeEvt_disarm(&me->play_tick);
      return Q_HANDLED();
    case PLAY_TICK_SIG:                            /* П-35: одноразова, перевзвести до дедлайну */
      if (!me->play_done) { ao_arm_next(&me->play_tick, &me->play_next, REC_PERIOD_MS); play_step(me); }
      return Q_HANDLED();
    default:
      return Q_SUPER(&Logger_ready);
  }
}
