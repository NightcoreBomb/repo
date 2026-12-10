/**
 * bsp.h — ЛР5: BSP для QP/C на FreeRTOS. Тут (і в main.c) — усе, що бачить FreeRTOS:
 * хук тіку (часові події QP, debounce кнопки), RX ISR консолі, колбеки QP, звіти `tasks`/`qstat`.
 */
#ifndef APP_BSP_H
#define APP_BSP_H

#include <stdbool.h>
#include <stdint.h>
#include "qpc.h"

/* Зареєструвати AO для вимірювань (`tasks`, `qstat`, `trace pins`). probe: PROBE_* або -1 */
void bsp_register_ao(QActive *ao, unsigned q_len, unsigned stack_bytes, int probe);
void bsp_pool_sizes(uint16_t p1, uint16_t p2, uint16_t p3, uint16_t p4);
void bsp_start(void);                    /* ISR консолі й кнопки готові надсилати події */

void bsp_tasks_report(void);             /* `tasks`: run-time stats, стеки, тік, перемикання, MSP */
void bsp_qstat_report(void);             /* `qstat`: черги AO, пули, відкладені, втрачене */
void bsp_trace_pins(bool on);            /* `trace pins|off`: пін AO = 1, поки виконується */

#endif
