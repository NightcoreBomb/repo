/**
 * capture.c — AO Capture: довгі операції dump і calib (команди FR-11) і штучне навантаження
 * `load N`. Замінює задачу long_op ЛР4 і чергу q_long (тепер — події CAPTURE_REQ; якщо
 * операція вже триває, нова відкладається QActive_defer і виконується після неї).
 *
 * Довга операція ділиться на короткі RTC-кроки: dump — 32 байти журналу за крок (блок читає
 * власник SD Logger, рядок друкує власник UART Console), calib — одне читання IMU кожні 5 мс
 * через Bus. Тому Capture з найнижчим пріоритетом не блокує нікого й нічого не тримає.
 *
 * Машина станів (docs/statecharts/capture.puml):
 *   capture             — CFG load, LOAD_TICK (у всіх станах)
 *     idle              — CAPTURE_REQ → dumping / calibrating
 *     busy              — CAPTURE_REQ → відкласти (defer); exit: recall
 *       dumping         — DUMP_DATA → рядок → наступні 32 Б; кінець → idle
 *       calibrating     — CAPTURE_TICK 5 мс → BUS_REQ; BUS_DONE → сума; 200 відліків → idle
 */
#include "ao.h"
#include "meas.h"
#include "plat.h"
#include "status.h"

Q_DEFINE_THIS_MODULE("capture")

#define CALIB_N 200

typedef struct {
  QActive super;
  QTimeEvt tick, load_tick;
  QEQueue deferQ;
  QEvtPtr deferSto[4];                 /* QEQueue: 4 у кільці + frontEvt = 5 місць */
  bool imu_ok;
  uint32_t busy_us, t0;
  uint16_t blocks, blk, off;
  int32_t sum[3];
  int n, i;
#ifndef LR5_QPTEST
  char line[LOG_LEN];               /* рядок dump, що чекає місця в черзі Console */
  bool line_pending;
#endif
#ifdef LR5_QPTEST
  QTimeEvt qto;                     /* стенд §9.3.6: таймаут calib */
  uint32_t to_us;                   /* мить, коли таймаут мав спрацювати */
#endif
} Capture;

static Capture l_capture;
QActive * const AO_Capture = &l_capture.super;

static QState Capture_initial(Capture *me, void const *par);
static QState Capture_top(Capture *me, QEvt const *e);
static QState Capture_idle(Capture *me, QEvt const *e);
static QState Capture_busy(Capture *me, QEvt const *e);
#ifndef LR5_QPTEST
static QState Capture_dumping(Capture *me, QEvt const *e);
#endif
static QState Capture_calibrating(Capture *me, QEvt const *e);

void Capture_ctor(bool imu_ok)
{
  Capture *me = &l_capture;
  QActive_ctor(&me->super, Q_STATE_CAST(&Capture_initial));
  QTimeEvt_ctorX(&me->tick, &me->super, CAPTURE_TICK_SIG, 0U);
  QTimeEvt_ctorX(&me->load_tick, &me->super, LOAD_TICK_SIG, 0U);
#ifdef LR5_QPTEST
  QTimeEvt_ctorX(&me->qto, &me->super, QPT_TICK_SIG, 0U);
#endif
  QEQueue_init(&me->deferQ, me->deferSto, Q_DIM(me->deferSto));
  me->imu_ok = imu_ok;
}

uint16_t capture_defer_min_free(void) { return (uint16_t)l_capture.deferQ.nMin; }

static QState Capture_initial(Capture *me, void const *par)
{
  Q_UNUSED_PAR(par);
  (void)me;
  return Q_TRAN(&Capture_idle);
}

static void op_begin(Capture *me, const char *name)
{
  me->t0 = plat_cycles();
  plat_probe(PROBE_LONG, true);
  ao_log(&me->super, "EVT t_us=%lu name=%s_start\r\n", (unsigned long)plat_us(), name);
}

static void op_end(Capture *me, const char *name)
{
  meas_done(B_LONG, me->t0);
  plat_probe(PROBE_LONG, false);
  ao_log(&me->super, "EVT t_us=%lu name=%s_done dur_us=%lu\r\n", (unsigned long)plat_us(), name,
         (unsigned long)meas_cyc_us(plat_cycles() - me->t0));
}

#ifndef LR5_QPTEST
static void dump_request(Capture *me, uint16_t blk, uint16_t off)
{
  DumpReqEvt *q = Q_NEW(DumpReqEvt, DUMP_REQ_SIG);
  q->reply = &me->super;
  q->blk = blk;
  q->off = off;
  QACTIVE_POST(AO_Logger, &q->super, &me->super);
}

/* Рядок dump → Console. Пул рядків або черга Console заповнені — повтор через 2 тіки (не чекаємо) */
static bool flush_line(Capture *me)
{
  if (!me->line_pending) return true;
  if (!ao_log_str(&me->super, me->line)) {
    QTimeEvt_armX(&me->tick, 2U, 0U);
    return false;
  }
  me->line_pending = false;
  return true;
}
#endif

static QState Capture_top(Capture *me, QEvt const *e)
{
  switch (e->sig) {
    case CFG_SIG:
      if (Q_EVT_CAST(CfgEvt)->key != CFG_LOAD) return Q_HANDLED();
      me->busy_us = (uint32_t)Q_EVT_CAST(CfgEvt)->a;
      (void)QTimeEvt_disarm(&me->load_tick);
      if (me->busy_us) QTimeEvt_armX(&me->load_tick, 1U, 0U);
      return Q_HANDLED();
    case LOAD_TICK_SIG: {                       /* `load N`: N мкс роботи CPU кожен тік (точка зламу) */
      uint32_t t0 = plat_cycles(), need = me->busy_us * plat_cyc_per_us();
      while (plat_cycles() - t0 < need) { }
      (void)QTimeEvt_disarm(&me->load_tick);       /* П-38: могли перевзвести командою load */
      QTimeEvt_armX(&me->load_tick, 1U, 0U);       /* П-35: одноразова, не накопичується */
      return Q_HANDLED();
    }
#ifdef LR5_QPTEST
    case BUS_DONE_SIG:                          /* §9.3.6: запізніла відповідь після таймауту */
      ao_log(&me->super, "EVT t_us=%lu name=late_bus_done ignored\r\n", (unsigned long)plat_us());
      return Q_HANDLED();
#endif
    default:
      return Q_SUPER(&QHsm_top);
  }
}

static QState Capture_idle(Capture *me, QEvt const *e)
{
  switch (e->sig) {
    case Q_ENTRY_SIG:
      (void)QActive_recall(&me->super, &me->deferQ);   /* відкладена операція — наступною */
      return Q_HANDLED();
    case CAPTURE_REQ_SIG:
#ifndef LR5_QPTEST
      if (Q_EVT_CAST(U32Evt)->v == CAP_DUMP) return Q_TRAN(&Capture_dumping);
#else
      if (Q_EVT_CAST(U32Evt)->v == CAP_DUMP) return Q_HANDLED();   /* стенд: dump немає */
#endif
      if (me->imu_ok) return Q_TRAN(&Capture_calibrating);
      op_begin(me, "calib");                       /* без IMU (FR-12): 0 відліків, як у ЛР3–ЛР4 */
      op_end(me, "calib");
      ao_log(&me->super, "CALIB n=0 bias_mdps=0,0,0\r\nOK calib\r\n");
      return Q_HANDLED();
    default:
      return Q_SUPER(&Capture_top);
  }
}

static QState Capture_busy(Capture *me, QEvt const *e)
{
  switch (e->sig) {
    case Q_EXIT_SIG:
      (void)QTimeEvt_disarm(&me->tick);
      return Q_HANDLED();
    case CAPTURE_REQ_SIG:
      if (!QActive_defer(&me->super, &me->deferQ, e))
        ao_log(&me->super, "ERR busy: long_op queue full\r\n");
      return Q_HANDLED();
    default:
      return Q_SUPER(&Capture_top);
  }
}

#ifndef LR5_QPTEST
static void dump_end(Capture *me)
{
  ao_log(&me->super, "DUMP end\r\n");
  op_end(me, "dump");
}

static QState Capture_dumping(Capture *me, QEvt const *e)
{
  switch (e->sig) {
    case Q_ENTRY_SIG:
      op_begin(me, "dump");
      me->blocks = DUMP_INFO;                      /* перша відповідь — каталог */
      me->blk = me->off = 0;
      dump_request(me, DUMP_INFO, 0);
      return Q_HANDLED();
    case DUMP_DATA_SIG: {
      DumpDataEvt const *d = Q_EVT_CAST(DumpDataEvt);
      if (me->blocks == DUMP_INFO) {               /* каталог: blk = блоків, off = записів */
        me->blocks = d->st == ST_OK ? d->blk : 0u;
        ao_log(&me->super, "DUMP blocks=%u records=%u\r\n", me->blocks, d->st == ST_OK ? d->off : 0u);
        if (me->blocks == 0) { dump_end(me); return Q_TRAN(&Capture_idle); }
        dump_request(me, 0, 0);
        return Q_HANDLED();
      }
      if (d->st != ST_OK) { dump_end(me); return Q_TRAN(&Capture_idle); }
      size_t n = plat_fmt(me->line, sizeof me->line, "D %u %03u ", d->blk, d->off);
      for (unsigned i = 0; i < 32u; i++) n += plat_fmt(me->line + n, sizeof me->line - n, "%02X", d->d[i]);
      plat_fmt(me->line + n, sizeof me->line - n, "\r\n");
      me->line_pending = true;
      me->off = (uint16_t)(d->off + 32u);
      me->blk = d->blk;
      if (me->off >= TRAJ_BLOCK) { me->off = 0; me->blk++; }
      if (!flush_line(me)) return Q_HANDLED();     /* наступний запит — після повтору */
      if (me->blk >= me->blocks) { dump_end(me); return Q_TRAN(&Capture_idle); }
      dump_request(me, me->blk, me->off);
      return Q_HANDLED();
    }
    case CAPTURE_TICK_SIG:                          /* повтор рядка, що не вмістився */
      if (!flush_line(me)) return Q_HANDLED();
      if (me->blk >= me->blocks) { dump_end(me); return Q_TRAN(&Capture_idle); }
      dump_request(me, me->blk, me->off);
      return Q_HANDLED();
    default:
      return Q_SUPER(&Capture_busy);
  }
}
#endif

static QState Capture_calibrating(Capture *me, QEvt const *e)
{
  switch (e->sig) {
    case Q_ENTRY_SIG:
      op_begin(me, "calib");
      me->sum[0] = me->sum[1] = me->sum[2] = 0;
      me->n = me->i = 0;
      QTimeEvt_armX(&me->tick, MS(5), 0U);          /* П-35: наступне читання — після відповіді */
#ifdef LR5_QPTEST
      if (g_qpt.calib_to_ms) {                      /* §9.3.6: таймаут операції */
        me->to_us = plat_us() + g_qpt.calib_to_ms * 1000u;
        QTimeEvt_armX(&me->qto, MS(g_qpt.calib_to_ms), 0U);
      }
      if (g_qpt.onestep) qpt_spin_us(1000000u);     /* §9.3.3: уся операція (200 × 5 мс) одним кроком */
#endif
      return Q_HANDLED();
#ifdef LR5_QPTEST
    case Q_EXIT_SIG:
      (void)QTimeEvt_disarm(&me->qto);
      return Q_HANDLED();
    case QPT_TICK_SIG:                              /* таймаут: від дедлайну до фактичної зупинки */
      ao_log(&me->super, "CALIB timeout n=%d late_us=%ld\r\n", me->n, (long)(plat_us() - me->to_us));
      op_end(me, "calib");
      return Q_TRAN(&Capture_idle);
#endif
    case CAPTURE_TICK_SIG: {
      BusReqEvt *r = Q_NEW(BusReqEvt, BUS_REQ_SIG);
      r->reply = &me->super;
      r->op = BUS_IMU_READ;
      QACTIVE_POST(AO_Bus, &r->super, &me->super);
      return Q_HANDLED();
    }
    case BUS_DONE_SIG: {
      BusDoneEvt const *d = Q_EVT_CAST(BusDoneEvt);
      if (d->st == ST_OK) {
        me->sum[0] += d->data.gx_mdps; me->sum[1] += d->data.gy_mdps; me->sum[2] += d->data.gz_mdps;
        me->n++;
      }
      if (++me->i < CALIB_N) { QTimeEvt_armX(&me->tick, MS(5), 0U); return Q_HANDLED(); }
      int32_t bias[3];
      for (int k = 0; k < 3; k++) bias[k] = me->n ? me->sum[k] / me->n : 0;
      if (me->n) {                                  /* фільтр — власність Sensor */
        BiasEvt *b = Q_NEW(BiasEvt, BIAS_SIG);
        for (int k = 0; k < 3; k++) b->bias[k] = bias[k];
        QACTIVE_POST(AO_Sensor, &b->super, &me->super);
      }
      ao_log(&me->super, "CALIB n=%d bias_mdps=%ld,%ld,%ld\r\n", me->n, (long)bias[0],
             (long)bias[1], (long)bias[2]);
      op_end(me, "calib");
      ao_log(&me->super, "OK calib\r\n");
      return Q_TRAN(&Capture_idle);
    }
    default:
      return Q_SUPER(&Capture_busy);
  }
}
