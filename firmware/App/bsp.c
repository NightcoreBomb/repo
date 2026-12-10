/**
 * bsp.c — ЛР5: прошарок між QP/C, FreeRTOS і платою (методичка §4.1 п. 9: FreeRTOS видно лише
 * тут, у main.c і Platform/). Переривання лише створюють і надсилають події FromISR-викликами.
 *
 *   vApplicationTickHook  (SysTick, 1 кГц): HAL-час, часові події QP, debounce кнопки → BUTTON
 *   USART2_IRQHandler     (RX): рядок команди збирається в приватному буфері ISR → LINE
 *   EXTI4_15_IRQHandler   (кнопка): лише мітка часу першого фронту (Platform/plat_stm32.c)
 */
#include <string.h>
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "main.h"
#include "ao.h"
#include "bsp.h"
#include "meas.h"
#include "button.h"
#include "plat.h"
#include "os.h"

#define LINE_POOL_RESERVE 6U   /* П-40: блоків пулу 3, які рядок з ISR не може забрати */

#ifdef LR5_MUTEX
static StaticSemaphore_t s_bus_mtx_sto;
static SemaphoreHandle_t s_bus_mtx;
#endif

Q_DEFINE_THIS_MODULE("bsp")

extern volatile uint32_t ulCriticalNesting;        /* порт FreeRTOS (П-29, Wokwi) */
static volatile bool s_started;

/* ================= QP: колбеки ================= */
void QF_onStartup(void)
{
  /* Пріоритети NVIC (ті самі, що в ЛР4, методичка §5.9): USART2, EXTI, SysTick і PendSV — 3,
     найнижчий на M0+ (configKERNEL_INTERRUPT_PRIORITY 0xC0). BASEPRI на M0+ немає: усі
     переривання, що викликають FromISR, мають пріоритет ядра. Увімкнення — у main.c (MX_*). */
}

void QF_onCleanup(void) { }

/* П-34: Q_onError викликається глибоко в обробнику (QF_newX_ → QMPool_get → …), а
   форматування причини (plat_vfmt) бере ~170 Б — на стеку задачі цього запасу немає. Тому
   спершу переходимо на MSP (верх RAM: після старту планувальника він вільний, бо ISR завершено),
   і вже там друкуємо. Повернення немає — перезапуск. */
__attribute__((used, noreturn)) void q_fatal(char const *module, int id)
{
  plat_log_raw("FATAL Q_onError module=%s id=%d task=%s\r\n", module, id,
               xTaskGetSchedulerState() == taskSCHEDULER_NOT_STARTED ? "-" : pcTaskGetName(NULL));
  plat_reset();                                     /* методичка §7.5: записати причину й перезапустити */
}

__attribute__((naked)) Q_NORETURN Q_onError(char const * const module, int_t const id)
{
  __asm volatile(
    "cpsid i            \n"   /* taskDISABLE_INTERRUPTS() */
    "ldr   r2, =_estack \n"
    "msr   msp, r2      \n"
    "movs  r2, #0       \n"
    "msr   control, r2  \n"   /* потік → MSP (в обробнику переривання ігнорується) */
    "isb                \n"
    "ldr   r2, =q_fatal \n"
    "bx    r2           \n"   /* r0 = module, r1 = id */
    ".ltorg             \n");
  (void)module; (void)id;
}

/* ================= рядок консолі (RX ISR) ================= */
static char rx_line[sizeof(((LineEvt *)0)->s)];
static uint8_t rx_len;
/* П-29 (Wokwi не маскує переривання PRIMASK-ом): якщо RX ISR перервав критичну секцію задачі,
   жодних викликів QP — рядок чекає тут, подію створить і надішле наступний тік */
static char rx_pend[sizeof rx_line];
static uint32_t rx_pend_cyc;
static volatile uint8_t rx_pend_len;

static void line_post(const char *s, uint8_t len, uint32_t t_eol, BaseType_t *woken)
{
  LineEvt *e;
#ifdef LR5_QPTEST
  uint_fast16_t const margin = g_qpt.nomargin ? QF_NO_MARGIN : 1U;   /* §9.3.4: без запасу → Q_onError qf_port */
#else
  uint_fast16_t const margin = LINE_POOL_RESERVE;
#endif
  /* П-40: рядки й події AO (BusReq/BusDone/Snap/DumpData) ділять пул 3. З запасом 1 потік команд
     (uart_flood) забирав пул і Q_NEW у Bus падав (Q_onError qf_dyn 630). Запас LINE_POOL_RESERVE
     блоків лишається AO; надлишкові рядки ISR відкидає з лічильником (LOST lines_isr) */
  Q_NEW_X_FROM_ISR(e, LineEvt, margin == QF_NO_MARGIN ? QF_NO_MARGIN : LINE_POOL_RESERVE, LINE_SIG);
  if (!e) { g_meas.rx_dropped += len + 1u; g_meas.lost_lines_isr++; return; }
  memcpy(e->s, s, len + 1u);
  e->t_eol_cyc = t_eol;
  if (!QACTIVE_POST_X_FROM_ISR(AO_Console, &e->super, margin == QF_NO_MARGIN ? QF_NO_MARGIN : 1U, woken, (void *)0)) {
    g_meas.rx_dropped += len + 1u;                  /* черга Console заповнена: рядок втрачено */
    g_meas.lost_lines_isr++;
  }
}

static void line_done(BaseType_t *woken)
{
  rx_line[rx_len] = '\0';
  if (!s_started) { g_meas.rx_dropped += rx_len; return; }
  if (ulCriticalNesting) {
    if (rx_pend_len) { g_meas.rx_dropped += rx_len + 1u; g_meas.lost_lines_isr++; return; }
    memcpy(rx_pend, rx_line, rx_len + 1u);
    rx_pend_cyc = plat_cycles();
    rx_pend_len = rx_len;
    return;
  }
  line_post(rx_line, rx_len, plat_cycles(), woken);
}

void USART2_IRQHandler(void)
{
  BaseType_t woken = pdFALSE;
  int ore = 0, c;
  while ((c = board_uart_rx_byte(&ore)) >= 0) {
    g_meas.rx_bytes++;
    if (c == '\r' || c == '\n') {
      if (rx_len == 0) continue;
      line_done(&woken);
      rx_len = 0;
    } else if (rx_len + 1u < sizeof rx_line) {
      rx_line[rx_len++] = (char)c;
    } else {
      g_meas.rx_dropped++;
    }
  }
  g_meas.rx_ore += (uint32_t)ore;
  portYIELD_FROM_ISR(woken);
}

/* ================= тік ================= */
static button_t s_btn;

void vApplicationTickHook(void)
{
  BaseType_t woken = pdFALSE;
  HAL_IncTick();
  if (!s_started) return;
  if (button_update(&s_btn, plat_btn_level(), plat_millis()) == BTN_EV_PRESS) {
    BtnEvt *b = Q_NEW_FROM_ISR(BtnEvt, BUTTON_SIG);
    b->press_cyc = plat_cycles();                   /* debounce підтвердив натискання */
    b->edge_cyc = plat_btn_first_edge_cyc();        /* перший спад (EXTI) — фізичне натискання */
    QACTIVE_POST_FROM_ISR(AO_Controller, &b->super, &woken, (void *)0);
  }
  if (rx_pend_len) {                                /* рядок, прийнятий у критичній секції */
    line_post(rx_pend, rx_pend_len, rx_pend_cyc, &woken);
    rx_pend_len = 0;
  }
  QTIMEEVT_TICK_FROM_ISR(0U, &woken, (void *)0);    /* часові події всіх AO */
  portYIELD_FROM_ISR(woken);
}

void bsp_start(void)
{
  button_init(&s_btn, plat_btn_level(), plat_millis(), BUTTON_DEBOUNCE_MS);
#ifdef LR5_MUTEX
  s_bus_mtx = xSemaphoreCreateMutexStatic(&s_bus_mtx_sto);   /* до старту AO: без гонки створення */
#endif
  s_started = true;
}

/* ================= вимірювання ================= */
void bsp_register_ao(QActive *ao, unsigned q_len, unsigned stack_bytes, int probe)
{
  os_task_register(ao->thread, ao->eQueue, q_len, stack_bytes, probe);
}

void bsp_trace_pins(bool on) { os_trace_pins(on); }

void bsp_tasks_report(void)
{
  static os_task_info_t ti[10];
  uint32_t total, n_tick, mn, avg, mx;
  unsigned n = os_task_report(ti, 10, &total);
  os_tick_cost(&n_tick, &mn, &avg, &mx);
  plat_log("TASKS BEGIN total_us=%lu tick_hz=%lu\r\n", (unsigned long)total, (unsigned long)os_tick_hz());
  for (unsigned i = 0; i < n; i++)
    plat_log("TASK name=%s prio=%u base=%u state=%c run_us=%lu cpu_x10=%lu stack=%lu stack_free_min=%lu\r\n",
             ti[i].name, ti[i].prio, ti[i].base_prio, ti[i].state, (unsigned long)ti[i].run_us,
             (unsigned long)(total >= 1000u ? ti[i].run_us / (total / 1000u) : 0),
             (unsigned long)ti[i].stack_size, (unsigned long)ti[i].stack_free_min);
  plat_log("HEAP total=0 free=0 min_ever_free=0 used_max=0 malloc_fail=0\r\n");   /* heap немає */
  plat_log("OSTICK n=%lu min_ns=%lu avg_ns=%lu max_ns=%lu\r\n", (unsigned long)n_tick,
           (unsigned long)mn, (unsigned long)avg, (unsigned long)mx);
  plat_log("CTXSW n=%lu per_s=%lu\r\n", (unsigned long)os_ctx_switches(),
           (unsigned long)(total >= 1000000u ? os_ctx_switches() / (total / 1000000u) : 0));
  plat_log("MSP stack_used=%lu stack_size=%lu\r\n", (unsigned long)plat_stack_used(),
           (unsigned long)plat_stack_size());
  plat_log("TASKS END\r\n");
}

uint16_t capture_defer_min_free(void);

static uint16_t s_pool_tot[4];
void bsp_pool_sizes(uint16_t p1, uint16_t p2, uint16_t p3, uint16_t p4)
{
  s_pool_tot[0] = p1; s_pool_tot[1] = p2; s_pool_tot[2] = p3; s_pool_tot[3] = p4;
}

void bsp_qstat_report(void)
{
  const char *name;
  unsigned len, used;
  for (unsigned i = 0; os_queue_info(i, &name, &len, &used); i++)
    plat_log("QUEUE %s max_used=%u/%u\r\n", name, used, len);
  plat_log("DEFER Capture min_free=%u/5\r\n", capture_defer_min_free());
  for (uint_fast8_t p = 1U; p <= 4U; p++)
    plat_log("POOL %u min_free=%u/%u\r\n", (unsigned)p, QF_getPoolMin(p), s_pool_tot[p - 1U]);
  plat_log("LOST lines=%lu lines_isr=%lu rx_bytes=%lu bus_fail_fast=%lu\r\n",
           (unsigned long)g_meas.lost_lines, (unsigned long)g_meas.lost_lines_isr,
           (unsigned long)g_meas.rx_dropped, (unsigned long)g_meas.bus_fail_fast);
}

#ifdef LR5_QPTEST
/* §9.3.2: НАВМИСНЕ порушення §4.1 п. 2 — задача AO блокується посеред обробника */
void qpt_block_ms(uint32_t ms) { vTaskDelay(MS(ms) ? MS(ms) : 1u); }
#endif
#ifdef LR5_MUTEX
/* §9.3.1: м'ютекс шини, як у ЛР4 (з успадкуванням пріоритету) */
void bsp_bus_lock(void)
{
  (void)xSemaphoreTake(s_bus_mtx, portMAX_DELAY);
}
void bsp_bus_unlock(void) { (void)xSemaphoreGive(s_bus_mtx); }
#endif
