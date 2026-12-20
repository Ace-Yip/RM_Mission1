/*
 * LED.h
 *
 *  Created on: 2026年12月18日
 *      Author: MentalCJ
 */

#ifndef TASK_LED_H_
#define TASK_LED_H_

//对于变量进行宏定义便于理解和管理
#define LED_TOGGLE_PERIOD_MS 500


//任务LED翻转所需要的代码
void vLED_Start_ToggleTask(void);

#endif /* TASK_LED_H_ */
