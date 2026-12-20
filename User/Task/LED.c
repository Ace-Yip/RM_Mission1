/*
 * LED.c
 *
 *  Created on: 2026年12月18日
 *      Author: MentalCJ
 */
//引用main.h使用HAL库中的函数
#include "main.h"

//引用自身库
#include "LED.h"

//引用FreeRTOS库
#include "FreeRTOS.h"
#include "task.h"

static void vLED_ToggleTask(void *pvParameters)
{
	//函数中传入的未使用函数需要进行显示声明
	(void)pvParameters;

	for(;;)
	{
		HAL_GPIO_TogglePin(LED0_GPIO_Port, LED0_Pin);
		vTaskDelay(pdMS_TO_TICKS(LED_TOGGLE_PERIOD_MS));
	}
}

void vLED_Start_ToggleTask(void)
{
	  //创建LED0 翻转电平任务
	  if(xTaskCreate(vLED_ToggleTask,"LED0Toggle",128,NULL,1,NULL) != pdPASS)
	  {
		  //如果创建任务失败则进入错误中断，停止执行任务
		  Error_Handler();
	  }

	  //启动FreeRTOS任务
	  vTaskStartScheduler();

	  //当调度器异常时，程序继续下行，进入错误中断函数，停止执行任务
	  Error_Handler();
}
