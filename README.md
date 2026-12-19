# RM_Mission1_LEDToggle

基于STM32F103C8T6 和 FreeRTOS 的 LED 控制工程，使用 STM32CubeIDE 开发。

## 功能

- 使用 FreeRTOS 创建 LED 翻转任务
- 每 500ms 翻转一次 LED0

## 硬件

- MCU:STM32F103C8T6
- LED0:PA1
- LED1:PA2
- 调试借口: SWD (PA13/PA14)

## 软件环境

- STM32CubeIDE
- STM32CubeF1 HAL
- FreeRTOS

## 目录结构

- `Core/`：应用程序及 HAL 配置
- `Drivers/`：CMSIS 和 STM32F1 HAL 驱动
- `FreeRTOS/`：FreeRTOS 内核及移植文件
- `User/`：LED 等用户代码
- `*.ioc`：STM32CubeMX 配置文件

## 编译与运行

1. 使用 STM32CubeIDE 导入该工程目录
2. 编译工程
3. 通过 ST-Link 烧录到开发板并运行

## 仓库地址

https://github.com/Ace-Yip/RM_Mission1