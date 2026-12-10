/**
 * sensor.c — AO Sensor: IMU 200 Гц → фільтр → серво (FR-01..FR-05), запис траєкторії (FR-07).
 * Замінює задачу imu ЛР4. Власник серво (PWM TIM3) і потенціометра (АЦП): у PLAY положення
 * приходять від Logger подіями PLAY_POS, а не записуються в PWM з іншої задачі.
 *
 * Період — часова подія SENSOR_TICK (замість періодичного очікування задачі ЛР4), джитер — на початку її
 * обробки. Шина — лише через Bus: BUS_REQ{IMU_READ} → BUS_DONE{дані}. Час між ними — STAT
 * bus_wait (у ЛР4 так само називалось очікування м'ютекса I²C).
 *
 * Машина станів (docs/statecharts/sensor.puml):
 *   noimu       — IMU не знайдено при старті (FR-12): серво в центрі, тік лише для джитера/АЦП
 *   imu         — суперстан: тік, налаштування, запити до Bus, знімки стану
 *     tracking  — останнє читання успішне: керування серво
 *     degraded  — читання з помилкою: серво стоять; перше успішне → tracking
 */
#include <stdlib.h>
#include "ao.h"
#include "meas.h"
#include "motion.h"
#include "plat.h"
#include "pot.h"
#include "servo.h"
#include "status.h"
#include "os.h"

Q_DEFINE_THIS_MODULE("sensor")

typedef struct {
  QActive super;
  QTimeEvt tick;
  attitude_t att;
  servo_axis_t pan, tilt;
  int32_t dz_cd, pitch_cd, roll_cd;
  bool ovr;
  int32_t ovr_pitch, ovr_roll;
  int imu_status;
  uint8_t mode;
  bool pending;                 /* BUS_REQ надіслано, BUS_DONE ще немає */
  uint32_t t_tick, t_req, prev_cyc, period_us, next;
  uint16_t pot_div, rec_div;
  uint32_t rec_sent;            /* записів, відданих Logger у поточному REC */
  uint16_t play_s, play_total_s;
} Sensor;

static Sensor l_sensor;
QActive * const AO_Sensor = &l_sensor.super;

static QState Sensor_initial(Sensor *me, void const *par);
static QState Sensor_common(Sensor *me, QEvt const *e);
static QState Sensor_noimu(Sensor *me, QEvt const *e);
static QState Sensor_imu(Sensor *me, QEvt const *e);
static QState Sensor_tracking(Sensor *me, QEvt const *e);
static QState Sensor_degraded(Sensor *me, QEvt const *e);

static bool s_imu_ok;

void Sensor_ctor(bool imu_ok, int imu_status, int32_t dz_cd)
{
  Sensor *me = &l_sensor;
  QActive_ctor(&me->super, Q_STATE_CAST(&Sensor_initial));
  QTimeEvt_ctorX(&me->tick, &me->super, SENSOR_TICK_SIG, 0U);
  att_reset(&me->att);
  me->pan.out_cd = me->tilt.out_cd = 9000;
  me->dz_cd = dz_cd;
  me->imu_status = imu_status;
  me->period_us = IMU_PERIOD_US;
  s_imu_ok = imu_ok;
}

static void arm_tick(Sensor *me)
{
  (void)QTimeEvt_disarm(&me->tick);             /* П-35: одноразова, наступна — з tick_begin */
  me->next = plat_millis();
  ao_arm_next(&me->tick, &me->next, me->period_us / 1000u);
}

static QState Sensor_initial(Sensor *me, void const *par)
{
  Q_UNUSED_PAR(par);
  QActive_subscribe(&me->super, MODE_SIG);
  arm_tick(me);
  return s_imu_ok ? Q_TRAN(&Sensor_tracking) : Q_TRAN(&Sensor_noimu);
}

static void servo_apply(uint16_t pan_us, uint16_t tilt_us)
{
  plat_probe(PROBE_PWM, true);
  plat_servo_set_us(0, pan_us);
  plat_servo_set_us(1, tilt_us);
  plat_probe(PROBE_PWM, false);
}

/* Початок періоду: джитер, АЦП раз на 50 мс, вікно завантаження CPU раз на 1 с */
static void tick_begin(Sensor *me)
{
  me->t_tick = plat_cycles();
  ao_arm_next(&me->tick, &me->next, me->period_us / 1000u);
  plat_probe(PROBE_IMU, true);
  perf_jit_tick(&g_meas.jit_imu, me->t_tick, plat_cyc_per_us());
  if (++me->pot_div >= POT_EVERY_TICKS) {
    me->pot_div = 0;
    uint32_t t0 = plat_cycles();
    int raw = plat_pot_read_raw();
    if (raw >= 0) me->dz_cd = pot_raw_to_deadzone_cdeg((uint32_t)raw);
    meas_done(T_POT, t0);
  }
  uint32_t now = plat_us(), win = now - g_meas.load_win_t0;
  if (win >= 1000000u) {                        /* завантаження = 100 % − частка idle */
    uint32_t idle = os_idle_us() - g_meas.load_idle0;
    uint32_t busy = idle >= win ? 0 : win - idle, pct = busy / (win / 100u);
    perf_load_set(&g_meas.load, (uint8_t)(pct > 100u ? 100u : pct));
    g_meas.load_win_t0 = now;
    g_meas.load_idle0 = os_idle_us();
  }
}

static void tick_end(Sensor *me)
{
  plat_probe(PROBE_IMU, false);
  meas_done(T_IMU, me->t_tick);
}

static void request_imu(Sensor *me)
{
  if (me->pending) return;                      /* попередній обмін ще не завершено */
  BusReqEvt *r = Q_NEW(BusReqEvt, BUS_REQ_SIG);
  r->reply = &me->super;
  r->op = BUS_IMU_READ;
  me->pending = true;
  me->t_req = plat_cycles();
#ifdef LR5_MUTEX
  bus_direct(r);                                /* §9.3.1: м'ютекс замість AO-власника */
#else
  QACTIVE_POST(AO_Bus, &r->super, &me->super);
#endif
}

/* Відлік прийнято: фільтр, керування (FR-03..05), запис (FR-07) */
static void process(Sensor *me, BusDoneEvt const *d)
{
  uint32_t now = me->t_tick;
  att_update(&me->att, &d->data, g_meas.imu_samples ? meas_cyc_us(now - me->prev_cyc) : 0);
  me->prev_cyc = now;
  if (!g_meas.imu_samples++) g_meas.first_imu_us = plat_us();
  me->pitch_cd = me->ovr ? me->ovr_pitch : att_pitch_cd(&me->att);
  me->roll_cd  = me->ovr ? me->ovr_roll  : att_roll_cd(&me->att);
  if (me->mode != MODE_PLAY) {
    uint32_t t2 = plat_cycles();
    bool ch = ctrl_axis_update(&me->pan, 9000 + me->roll_cd, me->dz_cd, me->period_us);
    ch |= ctrl_axis_update(&me->tilt, 9000 + me->pitch_cd, me->dz_cd, me->period_us);
    if (ch) {
      servo_apply(servo_cdeg_to_us(me->pan.out_cd), servo_cdeg_to_us(me->tilt.out_cd));
      perf_add_us(&g_meas.lat[L_CTRL], meas_cyc_us(plat_cycles() - now));   /* тік → новий CCR */
    }
    meas_done(B_CTRL, t2);
  }
  if (me->mode == MODE_REC) {                  /* кожен 20 мс / період — запис для Logger */
    uint32_t div = (REC_PERIOD_MS * 1000u) / me->period_us;
    if (++me->rec_div >= (div ? div : 1u)) {
      me->rec_div = 0;
      RecEvt *r = Q_NEW_X(RecEvt, 2U, REC_SAMPLE_SIG);
      if (r) {
        r->t_ms = plat_millis();
        r->pan = (int16_t)(me->pan.out_cd / 10);
        r->tilt = (int16_t)(me->tilt.out_cd / 10);
        if (QACTIVE_POST_X(AO_Logger, &r->super, 2U, &me->super)) me->rec_sent++;
        else g_meas.rec_drops++;              /* Logger не встигає — Sensor не чекає */
      } else {
        g_meas.rec_drops++;
      }
    }
  }
}

static void snapshot(Sensor *me, QueryEvt const *q)
{
  SnapEvt *s = Q_NEW(SnapEvt, SNAPSHOT_SIG);
  s->kind = q->kind;
  s->mode = me->mode;
  s->imu_st = (int8_t)me->imu_status;
  s->pitch_cd = me->pitch_cd;
  s->roll_cd = me->roll_cd;
  s->dz_cd = me->dz_cd;
  s->pan_us = plat_servo_get_us(0);
  s->tilt_us = plat_servo_get_us(1);
  s->rec_s = (uint16_t)(me->rec_sent / 50u);
  s->play_s = me->play_s;
  s->play_total_s = me->play_total_s;
  QACTIVE_POST(q->reply, &s->super, &me->super);
}

/* Події, однакові в усіх станах */
static QState Sensor_common(Sensor *me, QEvt const *e)
{
  switch (e->sig) {
    case MODE_SIG:
      me->mode = (uint8_t)Q_EVT_CAST(U32Evt)->v;
      me->rec_div = 0;
      if (me->mode == MODE_REC) me->rec_sent = 0;
      return Q_HANDLED();
    case PLAY_POS_SIG: {                       /* PLAY (FR-08): положення з журналу */
      PosEvt const *p = Q_EVT_CAST(PosEvt);
      if (me->mode != MODE_PLAY) return Q_HANDLED();   /* запізніле після виходу з PLAY */
      me->pan.out_cd = p->pan * 10;
      me->tilt.out_cd = p->tilt * 10;
      me->play_s = p->play_s;
      me->play_total_s = p->total_s;
      servo_apply(servo_cdeg_to_us(me->pan.out_cd), servo_cdeg_to_us(me->tilt.out_cd));
      return Q_HANDLED();
    }
    case QUERY_SIG:
      snapshot(me, Q_EVT_CAST(QueryEvt));
      return Q_HANDLED();
    case CFG_SIG: {
      CfgEvt const *c = Q_EVT_CAST(CfgEvt);
      if (c->key == CFG_RATE) { me->period_us = (uint32_t)c->a; arm_tick(me); }
      else if (c->key == CFG_ANGLE) { me->ovr = c->a != 0; me->ovr_pitch = c->b; me->ovr_roll = c->c; }
      return Q_HANDLED();
    }
    case BIAS_SIG:                             /* calib (Capture): нові зсуви гіроскопа */
      for (int k = 0; k < 3; k++) me->att.bias_mdps[k] = Q_EVT_CAST(BiasEvt)->bias[k];
      return Q_HANDLED();
    default:
      return Q_SUPER(&QHsm_top);
  }
}

static QState Sensor_noimu(Sensor *me, QEvt const *e)
{
  switch (e->sig) {
    case SENSOR_TICK_SIG:
      tick_begin(me);
      tick_end(me);
      return Q_HANDLED();
    default:
      return Q_SUPER(&Sensor_common);
  }
}

static QState Sensor_imu(Sensor *me, QEvt const *e)
{
  switch (e->sig) {
    case SENSOR_TICK_SIG:
      tick_begin(me);
      request_imu(me);
      return Q_HANDLED();
    default:
      return Q_SUPER(&Sensor_common);
  }
}

static void done_begin(Sensor *me)
{
  me->pending = false;
  meas_done(B_BUS_WAIT, me->t_req);
}

static QState Sensor_tracking(Sensor *me, QEvt const *e)
{
  switch (e->sig) {
    case BUS_DONE_SIG: {
      BusDoneEvt const *d = Q_EVT_CAST(BusDoneEvt);
      done_begin(me);
      me->imu_status = d->st;
      if (d->st != ST_OK) { g_meas.imu_errors++; tick_end(me); return Q_TRAN(&Sensor_degraded); }
      process(me, d);
      tick_end(me);
      return Q_HANDLED();
    }
    default:
      return Q_SUPER(&Sensor_imu);
  }
}

static QState Sensor_degraded(Sensor *me, QEvt const *e)
{
  switch (e->sig) {
    case Q_ENTRY_SIG:
      ao_log(&me->super, "EVT t_us=%lu name=imu_err\r\n", (unsigned long)plat_us());
      return Q_HANDLED();
    case Q_EXIT_SIG:
      ao_log(&me->super, "EVT t_us=%lu name=imu_ok\r\n", (unsigned long)plat_us());
      return Q_HANDLED();
    case BUS_DONE_SIG: {
      BusDoneEvt const *d = Q_EVT_CAST(BusDoneEvt);
      done_begin(me);
      me->imu_status = d->st;
      if (d->st != ST_OK) { g_meas.imu_errors++; tick_end(me); return Q_HANDLED(); }
      process(me, d);
      tick_end(me);
      return Q_TRAN(&Sensor_tracking);
    }
    default:
      return Q_SUPER(&Sensor_imu);
  }
}
