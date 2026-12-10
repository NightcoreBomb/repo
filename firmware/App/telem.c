/**
 * telem.c — AO Telem: рядок телеметрії t,pitch,roll,pan,tilt,mode (FR-11). Замінює задачу telem
 * ЛР4 (періодичне очікування задачі → часова подія; читання a->pitch_cd з чужої задачі → знімок від Sensor).
 *
 * Машина станів (docs/statecharts/telem.puml):
 *   off      — `telem off`: часова подія зупинена
 *   on       — TELEM_TICK → QUERY до Sensor; SNAPSHOT → рядок → Console
 */
#include "ao.h"
#include "meas.h"
#include "plat.h"

Q_DEFINE_THIS_MODULE("telem")

typedef struct {
  QActive super;
  QTimeEvt tick;
  uint16_t ms;
  uint32_t next;
} Telem;

static Telem l_telem;
QActive * const AO_Telem = &l_telem.super;

static QState Telem_initial(Telem *me, void const *par);
static QState Telem_top(Telem *me, QEvt const *e);
static QState Telem_off(Telem *me, QEvt const *e);
static QState Telem_on(Telem *me, QEvt const *e);

void Telem_ctor(void)
{
  Telem *me = &l_telem;
  QActive_ctor(&me->super, Q_STATE_CAST(&Telem_initial));
  QTimeEvt_ctorX(&me->tick, &me->super, TELEM_TICK_SIG, 0U);
  me->ms = TELEM_PERIOD_MS;
}

static QState Telem_initial(Telem *me, void const *par)
{
  Q_UNUSED_PAR(par);
  (void)me;
  return Q_TRAN(&Telem_on);
}

static QState Telem_top(Telem *me, QEvt const *e)
{
  switch (e->sig) {
    case CFG_SIG:
      if (Q_EVT_CAST(CfgEvt)->key != CFG_TELEM) return Q_HANDLED();
      me->ms = (uint16_t)Q_EVT_CAST(CfgEvt)->a;
      return me->ms ? Q_TRAN(&Telem_on) : Q_TRAN(&Telem_off);   /* on → on: новий період */
    default:
      return Q_SUPER(&QHsm_top);
  }
}

static QState Telem_off(Telem *me, QEvt const *e)
{
  return Q_SUPER(&Telem_top);                       /* TELEM_TICK, SNAPSHOT — запізнілі */
  (void)me; (void)e;
}

static QState Telem_on(Telem *me, QEvt const *e)
{
  switch (e->sig) {
    case Q_ENTRY_SIG:
      me->next = plat_millis();
      ao_arm_next(&me->tick, &me->next, me->ms);
      return Q_HANDLED();
    case Q_EXIT_SIG:
      (void)QTimeEvt_disarm(&me->tick);
      return Q_HANDLED();
    case TELEM_TICK_SIG: {
      ao_arm_next(&me->tick, &me->next, me->ms);
      QueryEvt *q = Q_NEW(QueryEvt, QUERY_SIG);
      q->reply = &me->super;
      q->kind = Q_TELEM;
      QACTIVE_POST(AO_Sensor, &q->super, &me->super);
      return Q_HANDLED();
    }
    case SNAPSHOT_SIG: {
      SnapEvt const *s = Q_EVT_CAST(SnapEvt);
      uint32_t t0 = plat_cycles();
      ao_log(&me->super, "%lu,%ld,%ld,%u,%u,%s\r\n", (unsigned long)plat_millis(), (long)s->pitch_cd,
             (long)s->roll_cd, s->pan_us, s->tilt_us, app_mode_str(s->mode));
      meas_done(T_TELEM, t0);
      return Q_HANDLED();
    }
    default:
      return Q_SUPER(&Telem_top);
  }
}
