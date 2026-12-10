/**
 * controller.c — AO Controller: режим продукту (FR-06, FR-07..FR-09). Замінює задачу btn ЛР4,
 * змінну a->mode і м'ютекс журналу навколо app_set_mode().
 *
 * Ієрархічна машина станів (docs/statecharts/controller.puml):
 *   active                — MODE_REQ live → live (успадковують усі підстани)
 *     live                — BUTTON, MODE_REQ next/rec [sd] → recording; MODE_REQ play [sd] → playing
 *     storage             — суперстан запису й відтворення (лише з SD):
 *                           MODE_REQ rec → recording, MODE_REQ play → playing
 *       recording         — BUTTON, MODE_REQ next → playing
 *       playing           — BUTTON, MODE_REQ next → live
 * Перехід у підстан публікує MODE (entry): Sensor, Logger, Display, Telem, Console реагують
 * самі — Controller не чекає SD і не тримає жодного ресурсу, тож реакція на кнопку коротка.
 */
#include "ao.h"
#include "meas.h"
#include "plat.h"

Q_DEFINE_THIS_MODULE("controller")

typedef struct {
  QActive super;
  bool sd_ok;
  bool started;            /* перший вхід у live — старт, MODE не публікується */
  bool btn;                /* поточний крок — реакція на кнопку (MARK і LAT) */
  uint32_t t0;             /* початок реакції, такти */
  uint32_t lat_db, lat_edge;
#ifdef LR5_QPTEST
  QTimeEvt qpt;            /* стенд §9.3.3: періодична робота в RTC-кроці */
  uint32_t starve_until;   /* стенд §9.2: голодування */
#endif
} Controller;

static Controller l_ctrl;
QActive * const AO_Controller = &l_ctrl.super;

static QState Controller_initial(Controller *me, void const *par);
static QState Controller_active(Controller *me, QEvt const *e);
static QState Controller_live(Controller *me, QEvt const *e);
static QState Controller_storage(Controller *me, QEvt const *e);
static QState Controller_recording(Controller *me, QEvt const *e);
static QState Controller_playing(Controller *me, QEvt const *e);

void Controller_ctor(bool sd_ok)
{
  Controller *me = &l_ctrl;
  QActive_ctor(&me->super, Q_STATE_CAST(&Controller_initial));
#ifdef LR5_QPTEST
  QTimeEvt_ctorX(&me->qpt, &me->super, QPT_TICK_SIG, 0U);
#endif
  me->sd_ok = sd_ok;
}

static QState Controller_initial(Controller *me, void const *par)
{
  Q_UNUSED_PAR(par);
  (void)me;
  return Q_TRAN(&Controller_live);       /* MODE LIVE не публікується: усі AO стартують у LIVE */
}

/* Спільна entry-дія підстанів: оголосити режим і завершити реакцію на кнопку */
static void enter_mode(Controller *me, app_mode_t m, const char *evt_name)
{
  /* П-44: MODE — три прямі події замість публікації. Підписників завжди троє й вони відомі на етапі
     компіляції, а qf_ps.c (публікація/підписка) коштував ≈ 0.6 КБ Flash, якої не вистачило на П-43 */
  QActive * const to[] = { AO_Sensor, AO_Logger, AO_Console };
  for (unsigned i = 0; i < Q_DIM(to); i++) {
    U32Evt *e = Q_NEW(U32Evt, MODE_SIG);
    e->v = (uint32_t)m;
    QACTIVE_POST(to[i], &e->super, &me->super);
  }
  ao_log(&me->super, "EVT t_us=%lu name=%s\r\n", (unsigned long)plat_us(), evt_name);
  ao_log(&me->super, "MODE %s\r\n", app_mode_str(m));
  if (me->btn) {                          /* реакція на кнопку завершена */
    plat_mark(false);
    me->btn = false;
    ao_log(&me->super, "EVT t_us=%lu name=btn lat_db_us=%lu lat_edge_us=%lu\r\n",
           (unsigned long)plat_us(), (unsigned long)me->lat_db, (unsigned long)me->lat_edge);
    meas_done(T_BTN, me->t0);
  }
}

/* Умова переходу [sd]: без SD режим не змінюється (FR-12) */
static bool storage_allowed(Controller *me, app_mode_t cur)
{
  if (me->sd_ok) return true;
  ao_log(&me->super, "ERR SD not ready, mode stays %s\r\n", app_mode_str(cur));
  if (me->btn) { plat_mark(false); me->btn = false; meas_done(T_BTN, me->t0); }
  return false;
}

/* Початок реакції на кнопку: мітки затримки з події (час фронту й кінця debounce — з ISR) */
static void btn_begin(Controller *me, QEvt const *e)
{
  BtnEvt const *b = Q_EVT_CAST(BtnEvt);
  me->t0 = plat_cycles();
  plat_mark(true);
  me->btn = true;
  me->lat_db = meas_cyc_us(me->t0 - b->press_cyc);
  me->lat_edge = meas_cyc_us(me->t0 - b->edge_cyc);
  perf_add_us(&g_meas.lat[L_BTN_DB], me->lat_db);
  perf_add_us(&g_meas.lat[L_BTN_EDGE], me->lat_edge);
}

static QState Controller_active(Controller *me, QEvt const *e)
{
  switch (e->sig) {
    case MODE_REQ_SIG:
      if (Q_EVT_CAST(U32Evt)->v == MODE_LIVE) return Q_TRAN(&Controller_live);
      return Q_HANDLED();
#ifdef LR5_QPTEST
    case CFG_SIG: {
      CfgEvt const *c = Q_EVT_CAST(CfgEvt);
      static QEvt const starve = QEVT_INITIALIZER(QPT_STARVE_SIG);
      if (c->key == CFG_QP_WORK) {
        (void)QTimeEvt_disarm(&me->qpt);
        if (c->a) QTimeEvt_armX(&me->qpt, MS(100), MS(100));
      } else if (c->key == CFG_QP_STARVE) {
        me->starve_until = plat_millis() + (uint32_t)c->a;
        QACTIVE_POST(&me->super, &starve, &me->super);
      }
      return Q_HANDLED();
    }
    case QPT_TICK_SIG:                       /* §9.3.3: Controller не блокується, але зайнятий */
      qpt_spin_us(g_qpt.ctrl_work_ms * 1000u);
      return Q_HANDLED();
    case QPT_STARVE_SIG:                     /* §9.2: подія собі ж, доки не мине час */
      if ((int32_t)(plat_millis() - me->starve_until) < 0) QACTIVE_POST(&me->super, e, &me->super);
      return Q_HANDLED();
#endif
    default:
      return Q_SUPER(&QHsm_top);
  }
}

static QState Controller_live(Controller *me, QEvt const *e)
{
  switch (e->sig) {
    case Q_ENTRY_SIG:
      if (me->started) enter_mode(me, MODE_LIVE, "live");
      me->started = true;
      return Q_HANDLED();
    case BUTTON_SIG:
      btn_begin(me, e);
      if (storage_allowed(me, MODE_LIVE)) return Q_TRAN(&Controller_recording);
      return Q_HANDLED();
    case MODE_REQ_SIG: {
      uint32_t v = Q_EVT_CAST(U32Evt)->v;
      if (v == MODE_LIVE) return Q_HANDLED();
      if (!storage_allowed(me, MODE_LIVE)) return Q_HANDLED();
      return v == MODE_PLAY ? Q_TRAN(&Controller_playing) : Q_TRAN(&Controller_recording);
    }
    default:
      return Q_SUPER(&Controller_active);
  }
}

static QState Controller_storage(Controller *me, QEvt const *e)
{
  switch (e->sig) {
    case Q_ENTRY_SIG:
      Q_ASSERT(me->sd_ok);                /* інваріант: без SD у storage не входимо */
      return Q_HANDLED();
    case MODE_REQ_SIG: {                  /* rec/play — однаково з обох підстанів */
      uint32_t v = Q_EVT_CAST(U32Evt)->v;
      if (v == MODE_REC) return Q_TRAN(&Controller_recording);
      if (v == MODE_PLAY) return Q_TRAN(&Controller_playing);
      return Q_SUPER(&Controller_active);
    }
    default:
      return Q_SUPER(&Controller_active);
  }
}

static QState Controller_recording(Controller *me, QEvt const *e)
{
  switch (e->sig) {
    case Q_ENTRY_SIG:
      enter_mode(me, MODE_REC, "rec_start");
      return Q_HANDLED();
    case BUTTON_SIG:
      btn_begin(me, e);
      return Q_TRAN(&Controller_playing);
    case MODE_REQ_SIG:
      if (Q_EVT_CAST(U32Evt)->v == 3u) return Q_TRAN(&Controller_playing);
      if (Q_EVT_CAST(U32Evt)->v == MODE_REC) return Q_HANDLED();   /* уже записуємо */
      return Q_SUPER(&Controller_storage);
    default:
      return Q_SUPER(&Controller_storage);
  }
}

static QState Controller_playing(Controller *me, QEvt const *e)
{
  switch (e->sig) {
    case Q_ENTRY_SIG:
      enter_mode(me, MODE_PLAY, "play_start");
      return Q_HANDLED();
    case BUTTON_SIG:
      btn_begin(me, e);
      return Q_TRAN(&Controller_live);
    case MODE_REQ_SIG:
      if (Q_EVT_CAST(U32Evt)->v == 3u) return Q_TRAN(&Controller_live);
      if (Q_EVT_CAST(U32Evt)->v == MODE_PLAY) return Q_HANDLED();
      return Q_SUPER(&Controller_storage);
    default:
      return Q_SUPER(&Controller_storage);
  }
}
