#ifndef __DRIVER_SR04_H__
#define __DRIVER_SR04_H__

#include "main.h"
#include <stdio.h>

#define Trig_ON   HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, GPIO_PIN_SET)
#define Trig_OFF  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, GPIO_PIN_RESET)

void Delay_us(uint32_t us);

void SR04_Trigger(void);

#endif

