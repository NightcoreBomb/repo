/**
 * bus.c — AO Bus: власник шини I²C (MPU-6050 і SSD1306). Замінює м'ютекс I²C ЛР4.
 *
 * Клієнти (Sensor, Display, Capture) надсилають BUS_REQ з replyTo і отримують BUS_DONE.
 * Bus виконує запити по одному (RTC), тож одночасного доступу немає і м'ютекс не потрібен.
 * Пріоритет 8 — вищий за всіх клієнтів: запит обслуговується одразу після надходження
 * (аналог протоколу стелі пріоритетів, методичка §5.8). Кожен обмін короткий: читання IMU
 * ≈ 1.3 мс, транзакція OLED ≤ 32 Б даних ≈ 1 мс.
 *
 * Машина станів (docs/statecharts/bus.puml):
 *   bus (суперстан: CFG fault-інжекція)
 *     serving  — обслуговує запити; BUS_FAIL_LIMIT збоїв поспіль → fault
 *     fault    — відповідає помилкою одразу (без таймауту драйвера), раз на BUS_RECOVER_MS
 *                пробує одне читання IMU; успіх → serving
 */
#include "ao.h"
#include "meas.h"
#include "plat.h"
#include "status.h"

Q_DEFINE_THIS_MODULE("bus")

typedef struct {
  QActive super;
  QTimeEvt recover;
  mpu6050_t *imu;
  ssd1306_t *oled;
  bool oled_ok;
  uint8_t fails;
} Bus;

static Bus l_bus;
QActive * const AO_Bus = &l_bus.super;

static QState Bus_initial(Bus *me, void const *par);
static QState Bus_top(Bus *me, QEvt const *e);
static QState Bus_serving(Bus *me, QEvt const *e);
static QState Bus_fault(Bus *me, QEvt const *e);

void Bus_ctor(mpu6050_t *imu, ssd1306_t *oled, bool oled_ok)
{
  Bus *me = &l_bus;
  QActive_ctor(&me->super, Q_STATE_CAST(&Bus_initial));
  QTimeEvt_ctorX(&me->recover, &me->super, BUS_RECOVER_SIG, 0U);
  me->imu = imu;
  me->oled = oled;
  me->oled_ok = oled_ok;
}

static QState Bus_initial(Bus *me, void const *par)
{
  Q_UNUSED_PAR(par);
  (void)me;
  return Q_TRAN(&Bus_serving);
}

/* Один обмін з пристроєм. Час — STAT i2c_burst / oled_txn (як у ЛР3–ЛР4). */
static int bus_xfer(Bus *me, BusReqEvt const *r, BusDoneEvt *d)
{
  uint32_t t0 = plat_cycles();
  int s = ST_EPARAM;
  if (r->op == BUS_IMU_READ) {
    mpu6050_raw_t raw;
#ifdef LR5_QPTEST
    if (g_qpt.imu_fail) { meas_done(B_I2C_BURST, t0); return ST_ENACK; }   /* §9.3.7: сенсор «від'єднано» */
#endif
    s = mpu6050_read_raw(me->imu, &raw);
    if (s == ST_OK && d) mpu6050_convert(me->imu, &raw, &d->data);
    meas_done(B_I2C_BURST, t0);
  } else if (me->oled_ok) {
    s = r->op == BUS_OLED_WIN ? ssd1306_window(me->oled, r->d[0], 0)
                              : ssd1306_write_data(me->oled, r->d, r->n);
    meas_done(B_OLED_TXN, t0);
  }
  return s;
}

static void reply(Bus *me, BusReqEvt const *r, int st, BusDoneEvt *d)
{
  Q_UNUSED_PAR(me);
  d->op = r->op;
  d->st = (int8_t)st;
  QACTIVE_POST(r->reply, &d->super, &me->super);
}

static QState Bus_top(Bus *me, QEvt const *e)
{
  switch (e->sig) {
    case CFG_SIG: {
      CfgEvt const *c = Q_EVT_CAST(CfgEvt);
      if (c->key == CFG_FAULT) plat_i2c_fault((int)c->a);  /* інжекція відмови: лише власник шини */
      return Q_HANDLED();
    }
    default:
      return Q_SUPER(&QHsm_top);
  }
}

static QState Bus_serving(Bus *me, QEvt const *e)
{
  switch (e->sig) {
    case Q_ENTRY_SIG:
      me->fails = 0U;
      return Q_HANDLED();
    case BUS_REQ_SIG: {
      BusReqEvt const *r = Q_EVT_CAST(BusReqEvt);
      BusDoneEvt *d = Q_NEW(BusDoneEvt, BUS_DONE_SIG);
#ifdef LR5_MUTEX
      bsp_bus_lock();                                  /* §9.3.1: шину ділять ще й клієнти напряму */
#endif
      int s = bus_xfer(me, r, d);
#ifdef LR5_MUTEX
      bsp_bus_unlock();
#endif
#ifdef LR5_QPTEST
      if (g_qpt.bus_block_ms) qpt_block_ms(g_qpt.bus_block_ms);   /* §9.3.2: блокування в обробнику */
#endif
      reply(me, r, s, d);
      if (s == ST_OK) { me->fails = 0U; return Q_HANDLED(); }
      if (++me->fails >= BUS_FAIL_LIMIT) return Q_TRAN(&Bus_fault);
      return Q_HANDLED();
    }
    default:
      return Q_SUPER(&Bus_top);
  }
}

static QState Bus_fault(Bus *me, QEvt const *e)
{
  switch (e->sig) {
    case Q_ENTRY_SIG:
      QTimeEvt_armX(&me->recover, MS(BUS_RECOVER_MS), MS(BUS_RECOVER_MS));
      ao_log(&me->super, "EVT t_us=%lu name=bus_fault\r\n", (unsigned long)plat_us());
      return Q_HANDLED();
    case Q_EXIT_SIG:
      (void)QTimeEvt_disarm(&me->recover);
      ao_log(&me->super, "EVT t_us=%lu name=bus_ok\r\n", (unsigned long)plat_us());
      return Q_HANDLED();
    case BUS_REQ_SIG: {                       /* відповісти одразу: клієнт не чекає таймауту */
      BusReqEvt const *r = Q_EVT_CAST(BusReqEvt);
      g_meas.bus_fail_fast++;
      reply(me, r, ST_EBUSY, Q_NEW(BusDoneEvt, BUS_DONE_SIG));
      return Q_HANDLED();
    }
    case BUS_RECOVER_SIG: {                   /* одна пробна транзакція (≤ таймаут драйвера) */
      static BusReqEvt const probe = { QEVT_INITIALIZER(BUS_REQ_SIG), 0, BUS_IMU_READ, 0, { 0 } };
      if (bus_xfer(me, &probe, (BusDoneEvt *)0) == ST_OK) return Q_TRAN(&Bus_serving);
      return Q_HANDLED();
    }
    default:
      return Q_SUPER(&Bus_top);
  }
}

#ifdef LR5_MUTEX
/* §9.3.1 (навмисно неправильний варіант): обмін у задачі клієнта під м'ютексом FreeRTOS, як у ЛР4.
   Рядок OLED (вікно + 4 шматки даних) Display тримає м'ютекс від BUS_OLED_WIN до останнього шматка
   (op | 0x80) — як утримувач м'ютекса до кінця операції в ЛР4. Відповідь — та сама подія BUS_DONE
   собі ж, тож решта логіки клієнта не змінюється. */
void bus_direct(BusReqEvt *r)
{
  Bus *me = &l_bus;
  BusDoneEvt *d = Q_NEW(BusDoneEvt, BUS_DONE_SIG);
  static bool oled_held;                               /* Display уже тримає м'ютекс (рядок не дописано) */
  bool oled = r->op != BUS_IMU_READ;
  /* Команда `oled N` посеред рядка починає новий рядок з BUS_OLED_WIN, поки м'ютекс ще в Display:
     повторний xSemaphoreTake того самого власника = самоблокування (перший прогін S3 на м'ютексі:
     Sensor і Display зупинились назавжди, П-42) */
  if (!oled || !oled_held) bsp_bus_lock();
  if (oled) oled_held = true;
  int s = bus_xfer(me, r, d);
  if (r->op != BUS_OLED_WIN && r->op != BUS_OLED_DATA) {   /* IMU або останній шматок рядка */
    if (oled) oled_held = false;
    bsp_bus_unlock();
  }
  d->op = r->op;
  d->st = (int8_t)s;
  QACTIVE_POST(r->reply, &d->super, r->reply);
  QF_gc(&r->super);                                    /* запит не надсилався — повернути в пул */
}
#endif
