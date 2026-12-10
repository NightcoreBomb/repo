/**
 * os_freertos.c — ЛР5: вимірювання і хуки FreeRTOS V11.1.0 під QP/C (тільки BSP-рівень).
 *
 * Задачі й черги AO створює порт QP (QActive_start → xTaskCreateStatic/xQueueCreateStatic),
 * синхронізації в прикладному коді немає. Тут лишилось те, що потрібно для метрик (ті самі, що
 * в ЛР4, методичка ЛР5 §8): run-time stats і high water mark за задачами AO, вартість тіку,
 * кількість перемикань, найбільша заповненість черг AO (traceQUEUE_RECEIVE, §8.4),
 * службові піни хронології (traceTASK_SWITCHED_IN), хуки переповнення стека й assert.
 */
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "board.h"
#include "os.h"
#include "plat.h"

#define OS_MAX_TASKS 9u
static struct {
  TaskHandle_t h;
  void const *q;                 /* черга AO (для заповненості) */
  int8_t probe;
  uint16_t stack_bytes;
  uint8_t q_len, q_max;
} reg[OS_MAX_TASKS];

void os_task_register(void *task, void const *queue, unsigned q_len, unsigned stack_bytes, int probe)
{
  for (unsigned i = 0; i < OS_MAX_TASKS; i++)
    if (!reg[i].h) {
      reg[i].h = (TaskHandle_t)task;
      reg[i].q = queue;
      reg[i].q_len = (uint8_t)q_len;
      reg[i].stack_bytes = (uint16_t)stack_bytes;
      reg[i].probe = (int8_t)probe;
      return;
    }
}

bool os_running(void) { return xTaskGetSchedulerState() != taskSCHEDULER_NOT_STARTED; }
uint32_t os_tick_hz(void) { return configTICK_RATE_HZ; }

/* §8.4: подій у черзі в момент, коли задача AO забирає наступну (макс. = найбільша заповненість) */
void os_trace_queue_rx(void const *q, unsigned waiting)
{
  for (unsigned i = 0; i < OS_MAX_TASKS; i++)
    if (reg[i].q == q) { if (waiting > reg[i].q_max) reg[i].q_max = (uint8_t)waiting; return; }
}

/* i-та зареєстрована задача: 0 — більше немає (по одній, щоб не тримати масиви на стеку Console) */
int os_queue_info(unsigned i, const char **name, unsigned *len, unsigned *max_used)
{
  for (unsigned k = 0; k < OS_MAX_TASKS; k++) {
    if (!reg[k].h || i--) continue;
    *name = pcTaskGetName(reg[k].h);
    *len = reg[k].q_len;
    *max_used = reg[k].q_max;
    return 1;
  }
  return 0;
}

/* ---------------- хуки ---------------- */
void vApplicationStackOverflowHook(TaskHandle_t t, char *name)
{
  (void)t;
  taskDISABLE_INTERRUPTS();
  plat_log_raw("FATAL stack overflow task=%s\r\n", name);
  for (;;) { }
}

void os_assert_failed(const char *file, int line)
{
  taskDISABLE_INTERRUPTS();
  plat_log_raw("FATAL assert %s:%d task=%s\r\n", file, line,
               xTaskGetSchedulerState() == taskSCHEDULER_NOT_STARTED ? "-" : pcTaskGetName(NULL));
  for (;;) { }
}

/* Статична пам'ять задачі простою (configSUPPORT_STATIC_ALLOCATION = 1, heap немає) */
void vApplicationGetIdleTaskMemory(StaticTask_t **tcb, StackType_t **stk, configSTACK_DEPTH_TYPE *words)
{
  static StaticTask_t idle_tcb;
  static StackType_t idle_stk[configMINIMAL_STACK_SIZE];
  *tcb = &idle_tcb;
  *stk = idle_stk;
  *words = configMINIMAL_STACK_SIZE;
}

/* ---------------- вартість тіку і перемикань ---------------- */
static volatile uint32_t ctx_sw, tick_n, tick_sum_cyc, tick_min_cyc = 0xFFFFFFFFu, tick_max_cyc;
static volatile uint32_t stats_t0_us, idle_t0;

void os_tick_account(uint32_t v0)
{
  uint32_t d = v0 - SysTick->VAL;
  if (d > SysTick->LOAD) return;
  tick_n++;
  tick_sum_cyc += d;
  if (d < tick_min_cyc) tick_min_cyc = d;
  if (d > tick_max_cyc) tick_max_cyc = d;
}

void os_tick_cost(uint32_t *n, uint32_t *mn, uint32_t *avg, uint32_t *mx)
{
  uint32_t k = plat_cyc_per_us();
  *n = tick_n;
  *mn = tick_n ? tick_min_cyc * 1000u / k : 0;
  *avg = tick_n ? (tick_sum_cyc / tick_n) * 1000u / k : 0;
  *mx = tick_max_cyc * 1000u / k;
}

uint32_t os_ctx_switches(void) { return ctx_sw; }
uint32_t os_idle_us(void) { return ulTaskGetIdleRunTimeCounter() - idle_t0; }

/* ---------------- хронологія: пін AO = 1, поки його задача виконується ---------------- */
static volatile uint8_t trace_pins;
void os_trace_pins(bool on)
{
  trace_pins = on;
  if (!on) for (unsigned p = 0; p < 4; p++) plat_probe(p, false);
}

void os_trace_switched_in(void)
{
  ctx_sw++;
  if (!trace_pins) return;
  TaskHandle_t h = xTaskGetCurrentTaskHandle();
  for (unsigned i = 0; i < OS_MAX_TASKS; i++)
    if (reg[i].probe >= 0) plat_probe((unsigned)reg[i].probe, reg[i].h == h);
}

/* ---------------- звіт про задачі (`tasks`) ---------------- */
static uint32_t run_t0[OS_MAX_TASKS + 1];

static TaskHandle_t rep_handle(unsigned i)
{
  return i < OS_MAX_TASKS ? reg[i].h : xTaskGetIdleTaskHandle();
}

void os_stats_reset(void)
{
  for (unsigned i = 0; i <= OS_MAX_TASKS; i++) {
    TaskHandle_t h = rep_handle(i);
    run_t0[i] = h ? ulTaskGetRunTimeCounter(h) : 0;
  }
  idle_t0 = ulTaskGetIdleRunTimeCounter();
  stats_t0_us = plat_us();
  ctx_sw = 0;
  tick_n = tick_sum_cyc = tick_max_cyc = 0;
  tick_min_cyc = 0xFFFFFFFFu;
}

unsigned os_task_report(os_task_info_t *out, unsigned max, uint32_t *total_us)
{
  static const char sc[] = { 'R', 'r', 'B', 'S', 'D', '?' };
  unsigned k = 0;
  for (unsigned i = 0; i <= OS_MAX_TASKS && k < max; i++) {
    TaskHandle_t h = rep_handle(i);
    if (!h) continue;
    eTaskState e = eTaskGetState(h);
    out[k].name = pcTaskGetName(h);
    out[k].prio = (unsigned)uxTaskPriorityGet(h);
    out[k].base_prio = out[k].prio;
    out[k].state = sc[e < 5 ? e : 5];
    out[k].run_us = ulTaskGetRunTimeCounter(h) - run_t0[i];
    out[k].stack_free_min = (uint32_t)uxTaskGetStackHighWaterMark(h) * sizeof(StackType_t);
    out[k].stack_size = i < OS_MAX_TASKS ? reg[i].stack_bytes : configMINIMAL_STACK_SIZE * sizeof(StackType_t);
    k++;
  }
  if (total_us) *total_us = plat_us() - stats_t0_us;
  return k;
}

int os_crit_enter(void)
{
  if (xTaskGetSchedulerState() != taskSCHEDULER_RUNNING) return 0;
  taskENTER_CRITICAL();
  return 1;
}

void os_crit_exit(void) { taskEXIT_CRITICAL(); }
