#include "debug.h"
#include "usart.h" // STM32CubeMx生成


uint8_t g_buff[10] = {0};
uint8_t g_rx_flag = 0;


uint8_t co2_buff[6] = {0};

void debug_test1(void)
{
    uint8_t buff[10];
    while (1)
    {
        // 指定串口1接收10字节数据，HAL_MAX_DELAY阻塞永久等待，
        // 直到接收到数据。如果接收到数据，则返回HAL_OK    。
        // 如果你们不希望阻塞，可以指定一个超时时间，如1000 (1000ms)。
        if (HAL_UART_Receive(&huart1, buff, 10, HAL_MAX_DELAY) == HAL_OK)
        {
            // 把收到的数据原封不动的发出去, HAL_MAX_DELAY阻塞永久等待
            // 你也可以单独调用该函数主动发送你需要的数据
            HAL_UART_Transmit(&huart1, buff, 10, HAL_MAX_DELAY);
        }
    }
}


void debug_test2(void)
{
    //开启接收数据中断，当接受到10字节，则产生中断
    HAL_UART_Receive_IT(&huart1, g_buff, 1);	
	

}

// 这个函数被HAL_UART_RxCpltCallback()调用
void debug_UART_test2_Callback(void)
{
    // 把收到的数据原封不动的发出去
   // HAL_UART_Transmit(&huart1, g_buff, 10, HAL_MAX_DELAY);
		g_rx_flag = 1;
	
    // 重新用中断的方式接收10个字节的数据，继续接收
    HAL_UART_Receive_IT(&huart1, g_buff, 1);

}

// 这个函数被HAL_UARTEx_RxEventCallback()调用
void debug_UART_test3_Callback(uint16_t Size)
{
    // 把收到的数据原封不动的发出去
    HAL_UART_Transmit(&huart1, g_buff, Size, HAL_MAX_DELAY);
    
    // 重新用中断的方式接收到10个字符或者碰到空闲帧, 则接收结束
    HAL_UARTEx_ReceiveToIdle_IT(&huart1, g_buff, 10);
}

// 测试串口1中断接收变长数据
void debug_test3(void)
{
    // 当接收到10个字符或者碰到空闲帧, 则接收结束
    HAL_UARTEx_ReceiveToIdle_IT(&huart1, g_buff, 10);
}


void Co2_test(void)
{
    //开启接收数据中断，当接受到6字节，则产生中断
    HAL_UART_Receive_IT(&huart2, co2_buff, 6);	
	

}

// 这个函数被HAL_UART_RxCpltCallback()调用
void co2_UART_test2_Callback(void)
{
    // 把收到的数据原封不动的发出去
   // HAL_UART_Transmit(&huart1, g_buff, 10, HAL_MAX_DELAY);
		g_rx_flag = 1;
	
 
    HAL_UART_Receive_IT(&huart2, co2_buff, 6);	

}

