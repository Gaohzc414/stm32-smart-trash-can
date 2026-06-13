# STM32 Smart Trash Can

基于 STM32F103 的智能垃圾桶控制系统。项目通过超声波模块检测人体或物体接近距离，使用舵机控制桶盖开合，并通过串口输出运行状态，属于 STM32 裸机外设综合练习项目。

## Features

- HC-SR04 超声波测距
- 舵机 PWM 控制桶盖开合
- 按键/外部触发逻辑
- USART 串口调试输出
- 基于 STM32CubeMX + HAL 库开发

## Hardware

| Module | Interface |
| --- | --- |
| MCU | STM32F103 |
| Distance sensor | HC-SR04 |
| Actuator | Servo motor |
| Debug UART | USART |

## Build And Run

1. Open `main.ioc` with STM32CubeMX to check pin configuration.
2. Open the Keil project under `MDK-ARM`.
3. Build and download firmware.
4. Open the serial assistant to observe distance and control logs.

## Notes

This is a basic bare-metal STM32 project. It is kept as a supporting project for peripheral practice and resume completeness.
