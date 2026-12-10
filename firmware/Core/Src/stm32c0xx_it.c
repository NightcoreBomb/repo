#include "main.h"
#include "stm32c0xx_it.h"
#include "plat.h"
#include "board.h"
#include "FreeRTOS.h"
#include "task.h"

void NMI_Handler(void)       { while (1) { } }
void HardFault_Handler(void) { plat_log_raw("FATAL hardfault\r\n"); while (1) { } }

/* ЛР4: SVC_Handler — у порті FreeRTOS (portasm.c); SysTick_Handler і PendSV_Handler —
   у Core/Src/os_simfix.c (обхід П-29: Wokwi не маскує їх PRIMASK-ом). */

/* ЛР5: хук тіку (часові події QP, debounce кнопки) і USART2_IRQHandler — у App/bsp.c */

/* PA8 кнопка → EXTI line 8 (обробник — Platform/plat_stm32.c) */
void EXTI4_15_IRQHandler(void) { board_btn_exti(); }

