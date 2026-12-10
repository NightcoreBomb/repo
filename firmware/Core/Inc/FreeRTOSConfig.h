/**
 * FreeRTOSConfig.h — конфігурація ядра ЛР5 (FreeRTOS-Kernel V11.1.0, порт GCC/ARM_CM0) під QP/C.
 *
 * Ядро й частота тіку ті самі, що в ЛР4 (методичка ЛР5 §1: порівняння з ЛР4 має показати ефект
 * моделі AO, а не заміни ядра). Змінено лише те, що вимагає порт QP/C до FreeRTOS (§5.5, §7.5),
 * і те, що стало непотрібним без синхронізації в прикладному коді:
 *   configSUPPORT_STATIC_ALLOCATION 1 — задачі й черги AO створює QActive_start() статично;
 *   configSUPPORT_DYNAMIC_ALLOCATION 0 — heap для AO не потрібен (heap_4 прибрано);
 *   configMAX_PRIORITIES 9 ≥ QF_MAX_ACTIVE (8 AO + idle);
 *   configUSE_MUTEXES 0, configUSE_TASK_NOTIFICATIONS 0 — у прикладному коді їх немає;
 *   configSTACK_DEPTH_TYPE uint32_t — сигнатура vApplicationGetIdleTaskMemory у qp_port.h.
 * Решта — як у ЛР4 (docs/rtos-design.md §2), зокрема пріоритет ядра і тік 1 кГц.
 *
 * Варіанти збірки (make):  TICK_HZ=200   — сценарій «вплив частоти тіку» (методичка ЛР5 §9.2)
 *                          STACK_CHECK=0 — переповнення стека без контролю
 */
#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

#include <stdint.h>

/* ---------- планувальник ---------- */
#define configCPU_CLOCK_HZ                      48000000u
#ifndef LR4_TICK_HZ
#define LR4_TICK_HZ                             1000
#endif
#define configTICK_RATE_HZ                      ( ( TickType_t ) LR4_TICK_HZ )
#define configUSE_PREEMPTION                    1
#define configUSE_TIME_SLICING                  0       /* пріоритети AO унікальні */
#define configUSE_PORT_OPTIMISED_TASK_SELECTION 0       /* на ARMv6-M немає CLZ */
#define configUSE_TICKLESS_IDLE                 0
#define configMAX_PRIORITIES                    9       /* 0 idle, 1..8 — AO (App/ao.h) */
#define configMINIMAL_STACK_SIZE                ( ( uint16_t ) 64 )   /* слів: лише для idle */
#define configMAX_TASK_NAME_LEN                 11      /* "Controller" */
#define configTICK_TYPE_WIDTH_IN_BITS           TICK_TYPE_WIDTH_32_BITS
#define configIDLE_SHOULD_YIELD                 1
#define configUSE_TASK_NOTIFICATIONS            0
#if defined(LR5_QPTEST) && LR5_QPTEST == 2
#define configUSE_MUTEXES                       1     /* стенд §9.3.1: м'ютекс шини, як у ЛР4 */
#else
#define configUSE_MUTEXES                       0
#endif
#define configUSE_RECURSIVE_MUTEXES             0
#define configUSE_COUNTING_SEMAPHORES           0
#define configQUEUE_REGISTRY_SIZE               0
#define configUSE_QUEUE_SETS                    0
#define configUSE_NEWLIB_REENTRANT              0
#define configENABLE_BACKWARD_COMPATIBILITY     0
#define configUSE_MINI_LIST_ITEM                0       /* П-27/П-29 (ЛР4) */
#define configSTACK_DEPTH_TYPE                  uint32_t
#define configMESSAGE_BUFFER_LENGTH_TYPE        size_t

/* ---------- пам'ять ---------- */
#define configSUPPORT_STATIC_ALLOCATION         1
#define configSUPPORT_DYNAMIC_ALLOCATION        0
#define configKERNEL_PROVIDED_STATIC_MEMORY     0       /* idle — vApplicationGetIdleTaskMemory */

/* ---------- хуки ---------- */
#define configUSE_IDLE_HOOK                     0
#ifndef LR4_STACK_CHECK
#define LR4_STACK_CHECK                         2
#endif
#define configCHECK_FOR_STACK_OVERFLOW          LR4_STACK_CHECK
#define configUSE_TICK_HOOK                     1       /* часові події QP, HAL-час, кнопка */
#define configUSE_MALLOC_FAILED_HOOK            0
#define configUSE_DAEMON_TASK_STARTUP_HOOK      0
#define configUSE_TRACE_FACILITY                0
#define configUSE_STATS_FORMATTING_FUNCTIONS    0
#define configGENERATE_RUN_TIME_STATS           1
#define configRUN_TIME_COUNTER_TYPE             uint32_t
uint32_t plat_us(void);
#define portCONFIGURE_TIMER_FOR_RUN_TIME_STATS()
#define portGET_RUN_TIME_COUNTER_VALUE()        plat_us()

/* ---------- таймери, співпрограми ---------- */
#define configUSE_TIMERS                        0       /* час відміряють часові події QP */
#define configUSE_CO_ROUTINES                   0

/* ---------- порт ---------- */
#define configENABLE_MPU                        0
#define configENABLE_FPU                        0
#define configENABLE_TRUSTZONE                  0
#define configRUN_FREERTOS_SECURE_ONLY          0
#define configCHECK_HANDLER_INSTALLATION        0       /* потребує configASSERT (П-33) */
/* Cortex-M0+: 2 біти пріоритету, BASEPRI немає — критична секція вимикає всі переривання
   (PRIMASK). Ядро (SysTick, PendSV) і переривання з FromISR-викликами (USART2) — 0xC0. */
#define configKERNEL_INTERRUPT_PRIORITY         0xC0

/* ---------- INCLUDE_ ---------- */
#ifdef LR5_QPTEST
#define INCLUDE_vTaskDelay                      1     /* стенд §9.3.2: блокування в обробнику */
#else
#define INCLUDE_vTaskDelay                      0
#endif
#define INCLUDE_xTaskDelayUntil                 0
#define INCLUDE_vTaskDelete                     1       /* порт QP: вихід із циклу задачі AO */
#define INCLUDE_vTaskSuspend                    1
#define INCLUDE_vTaskPrioritySet                0
#define INCLUDE_uxTaskPriorityGet               1
#define INCLUDE_uxTaskGetStackHighWaterMark     1
#define INCLUDE_xTaskGetSchedulerState          1
#define INCLUDE_xTaskGetCurrentTaskHandle       1
#define INCLUDE_xTaskGetIdleTaskHandle          1
#define INCLUDE_eTaskGetState                   1
#define INCLUDE_xTaskGetHandle                  0
#define INCLUDE_xTimerPendFunctionCall          0
#define INCLUDE_xSemaphoreGetMutexHolder        0
#define INCLUDE_xTaskAbortDelay                 0
#define INCLUDE_xTaskResumeFromISR              0

/* ---------- assert і trace ---------- */
/* ЛР5 П-33: configASSERT ядра вимкнено (−524 Б Flash; з ним прошивка не вміщувалась у 32 КБ).
   Ядро й порт перевірені в ЛР4 (діагностична збірка П-27/П-29); подієвий шар захищають
   контракти QP/C (Q_onError), які лишено ввімкненими. LR5_KASSERT=1 — повернути для налагодження. */
#if defined(LR5_KASSERT) && LR5_KASSERT
void os_assert_failed(const char *file, int line);
#define configASSERT( x )    do { if( ( x ) == 0 ) os_assert_failed( __FILE__, __LINE__ ); } while( 0 )
#endif

/* Перемикання: лічильник і службові піни (`trace pins`) — Platform/os_freertos.c */
void os_trace_switched_in(void);
#define traceTASK_SWITCHED_IN()    os_trace_switched_in()
/* §8.4: заповненість черги AO в момент, коли задача забирає подію */
void os_trace_queue_rx(void const *q, unsigned waiting);
#define traceQUEUE_RECEIVE( pxQueue )    os_trace_queue_rx( ( pxQueue ), ( unsigned ) ( pxQueue )->uxMessagesWaiting )

#endif /* FREERTOS_CONFIG_H */
