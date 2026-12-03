/*
 * it.c
 *
 *  Created on: Nov 23, 2026
 *      Author: Med Dahou
 */

#include "main.h"

extern TIM_HandleTypeDef htimer6;

void SysTick_Handler(void)
{
	HAL_IncTick();
	HAL_SYSTICK_IRQHandler();
}

void TIM6_DAC_IRQHandler()
{
	HAL_TIM_IRQHandler(&htimer6);
}





