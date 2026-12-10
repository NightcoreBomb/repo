/**
 * qp_config.h — конфігурація QP/C 8.1.6 для ЛР5 (шаблон templates/qp_config.h).
 * QF_MAX_ACTIVE = кількість AO (App/ao.h); configMAX_PRIORITIES (9) ≥ QF_MAX_ACTIVE + idle.
 */
#ifndef QP_CONFIG_H_
#define QP_CONFIG_H_

#define QP_API_VERSION      0
#define QF_MAX_ACTIVE       8U       /* Bus, Controller, Sensor, Logger, Console, Telem, Display, Capture */
#define QF_MAX_EPOOL        4U       /* пули 16/24/52/96 Б (main.c) */
#define QF_MAX_TICK_RATE    1U       /* одна частота тіку — тік FreeRTOS */
#define QF_TIMEEVT_CTR_SIZE 4U
#define QF_EQUEUE_CTR_SIZE  1U
#define QF_MPOOL_CTR_SIZE   2U

#endif /* QP_CONFIG_H_ */
