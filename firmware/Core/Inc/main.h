/* USER CODE BEGIN Header */
/**
 * main.h — ЛР3, NUCLEO-C031C6 (Wokwi). Структура файлу — як у STM32CubeMX:
 * власний код лише між USER CODE BEGIN/END. Піни й периферія — у Platform/board.h.
 */
/* USER CODE END Header */
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32c0xx_hal.h"

/* USER CODE BEGIN Includes */
#include "board.h"
/* USER CODE END Includes */

void Error_Handler(void);
void hal_tick_init(void);            /* Core/Src/hal_tick.c (ЛР5: замість HAL_Init/HAL_InitTick) */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
