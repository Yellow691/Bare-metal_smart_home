#include "ISR.h"
#include "app_main.h"
#include "debug.h"
#include "usart.h"
#include "co2.h"

#include <stdio.h>
struct __FILE { int handle; /* Add whatever you need here */ };
FILE __stdout;
FILE __stdin;

//重定向c库函数printf到串口，重定向后可使用printf函数
int fputc(int ch, FILE *f)
{
    HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
    return ch;
}

// 定义自己的EXTI中断调用的函数
//中断回调函数--来自中断服务函数
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if(GPIO_Pin == GPIO_PIN_12)
    {
        delay_ms(15); //延时，过滤其它下降沿
        
        if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12) == 0)
        {
    
            //灯状态变更
            HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_8);        
        }
        
    }
		
		if (GPIO_Pin == LORA_DIO1_Pin) {
        DIO1_EXTI_Callback();    // 转发给LoRa驱动处理
    }

}

// 定义自己的UART接收完成调用的函数
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if(huart->Instance == USART1)    // 串口1接收定长数据触发中断
    {
        debug_UART_test2_Callback();    
    }
//    if(huart->Instance == USART2)    // 串口1接收定长数据触发中断
//    {
//       co2_UART_test2_Callback();
//    }
			
}


// 定义自己的UART接收空闲调用的函数（相当于接收完成产生中断）
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    if(huart->Instance == USART1) // // 串口1接收变长数据触发中断
    {
        debug_UART_test3_Callback(Size);
    }
    if(huart->Instance == USART2) // // 串口2(连接CO2)接收变长数据触发中断
    {
        CO2_UART_Callback(Size);
    }		
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART2)
    {
        if (huart->ErrorCode & HAL_UART_ERROR_NE)
        {
            usart2_ne_cnt++;
        }
        if (huart->ErrorCode & HAL_UART_ERROR_ORE)
        {
            usart2_ore_cnt++;
        }

        /* ORE等阻塞错误后接收已停，RxState变READY，需要重启；
           NE等非阻塞错误接收还在继续，不要清缓冲区也不要重启 */
        if (huart2.RxState != HAL_UART_STATE_BUSY_RX)
        {
            CO2_UART_Receive_Start();
        }
    }
}