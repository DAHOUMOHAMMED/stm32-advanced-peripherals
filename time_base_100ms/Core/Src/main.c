/*
 * main.c
 *
 *  Created on: Nov 23, 2026
 *      Author: Med Dahou
 */

#include "stm32f4xx_hal.h"
#include "main.h"
#include "string.h"

void TIMER6_Init(void);
void GPIO_Init(void);

void SystemClockConfig(void);
void Error_handler(void);

TIM_HandleTypeDef htimer6;

int main()
{
	HAL_Init();
	SystemClockConfig();

	GPIO_Init();
	TIMER6_Init();

	//let start timer
	HAL_TIM_Base_Start(&htimer6);

	while(1)
	{
	    while(!(TIM6->SR & TIM_SR_UIF));   // ATTEND ici (point-virgule, boucle vide)
	    TIM6->SR = 0;                      // efface le flag
	    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
	}


	return 0;
}

void SystemClockConfig(void)
{

}

void Error_handler(void)
{
	while(1);
}

void TIMER6_Init(void)
{
	htimer6.Instance = TIM6;
	htimer6.Init.Prescaler = 24;
	htimer6.Init.Period = 64000-1;

	if(HAL_TIM_Base_Init(&htimer6) != HAL_OK)
	{
		Error_handler();
	}
}

void GPIO_Init(void)
{
	GPIO_InitTypeDef ledgpio;

	__HAL_RCC_GPIOA_CLK_ENABLE();
	ledgpio.Mode = GPIO_MODE_OUTPUT_PP;
	ledgpio.Pin = GPIO_PIN_5;
	ledgpio.Pull = GPIO_NOPULL;
	HAL_GPIO_Init(GPIOA, &ledgpio);

}
