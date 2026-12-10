/**
 * qptest.h — стенд сценаріїв методички ЛР5 §9.2–9.3 (лише збірка `make QPTEST=1|2`).
 *
 * Звичайна прошивка (make) цього коду не містить. У стенді Console приймає команди
 * `qp <що> <значення>`, які вмикають навмисно неправильні або граничні режими:
 *   qp busblock <мс>  §9.3.2  Bus блокується в обробнику BUS_REQ (затримка задачі ОС) — порушення §4.1 п. 2
 *   qp logblock <мс>  §9.3.2  Logger після запису блоку SD «чекає готовності» циклом затримок задачі по 1 мс
 *   qp work <мс>      §9.3.3  Controller кожні 100 мс виконує роботу <мс> в одному RTC-кроці
 *   qp onestep 1      §9.3.3  calib одним RTC-кроком (~1 с) замість 200 кроків по 5 мс
 *   qp calibto <мс>   §9.3.6  таймаут calib коротший за операцію; запізнілий BUS_DONE в idle
 *   qp nomargin 1     §9.3.4  RX ISR постить рядок без запасу (QF_NO_MARGIN) → Q_onError qf_port
 *   qp hog <n>        §9.3.5  утримати n блоків пулу 3 (BusReq/BusDone/Line…) → лишається 10 − n
 *   qp imufail 1|0    §9.3.7  відмова сенсора: Bus відповідає на читання IMU помилкою (NACK)
 *   qp mid <мкс>      §9.2    інверсія: Logger (пріоритет 5) займає CPU <мкс> кожен тік
 *   qp starve <мс>    §9.2    голодування: Controller (7) <мс> безперервно надсилає собі подію
 * QPTEST=2 — ще й §9.3.1: Sensor і Display звертаються до I²C напряму під м'ютексом FreeRTOS
 * (Display тримає його весь рядок OLED, як утримувач у ЛР4), без AO-власника Bus.
 *
 * g_qpt пише лише Console, читають AO — свідомий виняток з §4.1 п. 4 для стенда, як
 * вимірювальні лічильники g_meas.
 */
#ifndef APP_QPTEST_H
#define APP_QPTEST_H

#include <stdint.h>

typedef struct {
  uint16_t bus_block_ms, log_block_ms, ctrl_work_ms, calib_to_ms, mid_us;
  uint8_t onestep, nomargin, imu_fail;
} QpTest;
extern volatile QpTest g_qpt;

enum { CFG_QP_WORK = 16, CFG_QP_STARVE, CFG_QP_MID };

void qpt_command(QActive *console, const char *arg);   /* qptest.c */
void qpt_spin_us(uint32_t us);                          /* qptest.c: робота CPU без блокування */
void qpt_block_ms(uint32_t ms);                         /* bsp.c: затримка задачі ОС — НАВМИСНО */
#ifdef LR5_MUTEX
void bsp_bus_lock(void);                                /* bsp.c: м'ютекс FreeRTOS */
void bsp_bus_unlock(void);
void bus_direct(BusReqEvt *r);                          /* bus.c: обмін у задачі клієнта */
#endif

#endif
