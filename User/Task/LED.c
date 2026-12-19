/*
 * LED.c
 *
 *  Created on: 2026年12月18日
 *      Author: MentalCJ
 */
//引用main.h使用HAL库中的函数
#include "main.h"

//引用FreeRTOS库，要不然要报错
#include "FreeRTOS.h"
#include "task.h"

void vLED_ToggleTask(void *pvParameters)
{
	for(;;)
	{
		HAL_GPIO_TogglePin(LED0_GPIO_Port, LED0_Pin);
		vTaskDelay(pdMS_TO_TICKS(500));
	}
}
