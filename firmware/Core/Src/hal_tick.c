/**
 * hal_tick.c — ЛР5 (П-33, Flash): мінімальна заміна stm32c0xx_hal.c і stm32c0xx_hal_cortex.c.
 *
 * З HAL у прошивці лишилися тільки мілісекундний лічильник (HAL_GetTick/HAL_Delay — таймаути
 * драйверів і перевірка пристроїв до старту ОС) та налаштування SysTick. Решту (RCC, GPIO, NVIC)
 * уже робили регістрами й CMSIS. Семантика — та сама, що в HAL 1.4.1: uwTick збільшується на
 * uwTickFreq мс за тік; HAL_Delay додає один тік, щоб чекати щонайменше задану кількість мс.
 * Після старту FreeRTOS SysTick перевизначає порт, а uwTick веде хук тіку (App/bsp.c).
 */
#include "main.h"

__IO uint32_t uwTick;
uint32_t uwTickPrio = TICK_INT_PRIORITY;
HAL_TickFreqTypeDef uwTickFreq = HAL_TICK_FREQ_DEFAULT;

void HAL_IncTick(void) { uwTick += (uint32_t)uwTickFreq; }
uint32_t HAL_GetTick(void) { return uwTick; }

void HAL_Delay(uint32_t ms)
{
  uint32_t t0 = HAL_GetTick();
  if (ms < HAL_MAX_DELAY) ms += (uint32_t)uwTickFreq;
  while (HAL_GetTick() - t0 < ms) { }
}

/* SysTick на 1 кГц від поточної SystemCoreClock, пріоритет 3 (як SysTick/PendSV/USART2, П-29) */
void hal_tick_init(void)
{
  (void)SysTick_Config(SystemCoreClock / (1000u / (uint32_t)uwTickFreq));
  NVIC_SetPriority(SysTick_IRQn, TICK_INT_PRIORITY);
}
