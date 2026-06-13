#include "driver_SR04.h"
#include "stm32f1xx_hal_tim.h"
#include <stdio.h>
#include <string.h>


extern TIM_HandleTypeDef htim3;
extern TIM_HandleTypeDef htim4;

extern UART_HandleTypeDef huart1;

extern UART_HandleTypeDef huart3;

volatile uint32_t distance_cm = 0;

extern uint8_t Rx_data;
extern volatile uint8_t tx_led_flag;

const char *str1 = "LED is ON!\r\n";
const char *str2 = "LED is OFF!\r\n";

/*	微秒级别延时		*/
void Delay_us(uint32_t us)
{
//		uint32_t told = SysTick->VAL;
//		uint32_t tnow;
//		uint32_t load = SysTick->LOAD;
//		uint32_t ticks = us * (load + 1) / 1000;
//		uint32_t cnt = 0;
//	
//		while (1)
//		{
//				tnow = SysTick->VAL;
//				if (told >= tnow)
//				{
//						cnt += told - tnow;
//				}
//				else
//				{
//						cnt += load + told - tnow + 1;
//				}
//				told = tnow;
//				
//				if (cnt >= ticks)
//					break;		
//		}

		// 先启动 TIM3
    HAL_TIM_Base_Start(&htim3);
    
    // 清零计数器
    __HAL_TIM_SET_COUNTER(&htim3, 0);
    
    // 循环等到计数到 us
    while(__HAL_TIM_GET_COUNTER(&htim3) < us);
    
    // 停止定时器（可选，省电）
    HAL_TIM_Base_Stop(&htim3);
}

void SR04_Trigger(void)
{
		Trig_ON;
		Delay_us(10);
		Trig_OFF;
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
		static int cnt = 0;
		
		if (GPIO_Pin == GPIO_PIN_8)
		{
				if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_8))
				{
						HAL_TIM_Base_Start(&htim4);
						__HAL_TIM_SetCounter(&htim4, 0);
				}
				else if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_8) == 0)
				{
						HAL_TIM_Base_Stop(&htim4);
						cnt = __HAL_TIM_GetCounter(&htim4);
						distance_cm = cnt * 340 / 2 * 0.000001 * 100;
						printf("distance_cm is %d\r\n", distance_cm);
						cnt = 0;
				}
		}
}

 void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
 {
		if (huart == &huart3)
		{
				if (Rx_data == 0xa1)
				{
						HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, GPIO_PIN_RESET);
						HAL_UART_Transmit_IT(&huart3, (uint8_t *)str1, strlen(str1));
				}
				else if (Rx_data == 0xa2)
				{
						HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, GPIO_PIN_SET);
						HAL_UART_Transmit_IT(&huart3, (uint8_t *)str2, strlen(str2));
				}
				
				HAL_UART_Receive_IT(&huart3, &Rx_data, 1);
		}
 }
 
 void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
 {
		if (huart == &huart3)
		{
				if (tx_led_flag == 1)
				{
						HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, GPIO_PIN_RESET);
				}
				else				
				{
						HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, GPIO_PIN_SET);
				}
		}
 }
