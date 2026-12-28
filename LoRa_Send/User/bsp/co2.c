#include "co2.h"
#include <string.h>

uint8_t co2_buffer[CO2_RX_BUF_SIZE]; // CO2接收缓冲
volatile uint8_t co2_rx_len;         // CO2接收长度

volatile uint32_t co2_cb_cnt = 0;      // 进 CO2_UART_Callback 的次数
volatile uint32_t usart2_irq_cnt = 0;  // 进 USART2_IRQHandler 的次数

volatile uint32_t usart2_ne_cnt = 0;
volatile uint32_t usart2_ore_cnt = 0;

void CO2_Init(void)
{
    //留空 CO2接口初始化其实是USART2初始化，CubeMX程序已经初始化完成
//	UART_HandleTypeDef huart2;
//  huart2.Instance = USART2;
//  huart2.Init.BaudRate = 9600;
//  huart2.Init.WordLength = UART_WORDLENGTH_8B;
//  huart2.Init.StopBits = UART_STOPBITS_1;
//  huart2.Init.Parity = UART_PARITY_NONE;
//  huart2.Init.Mode = UART_MODE_TX_RX;
//  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
//  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
//  if (HAL_UART_Init(&huart2) != HAL_OK)
//  {
//    Error_Handler();
//  }

//		
//	
//	  GPIO_InitTypeDef GPIO_InitStruct = {0};
//	__HAL_RCC_USART2_CLK_ENABLE();
//    __HAL_RCC_GPIOA_CLK_ENABLE();
//    /**USART2 GPIO Configuration
//    PA2     ------> USART2_TX
//    PA3     ------> USART2_RX
//    */
//    GPIO_InitStruct.Pin = GPIO_PIN_2;
//    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
//    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
//    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

//    GPIO_InitStruct.Pin = GPIO_PIN_3;
//    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
//    GPIO_InitStruct.Pull = GPIO_NOPULL;
//    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

//    /* USART2 interrupt Init */
//    HAL_NVIC_SetPriority(USART2_IRQn, 0, 0);
//    HAL_NVIC_EnableIRQ(USART2_IRQn);
}

// 启动接收中断
void CO2_UART_Receive_Start(void)
{
		__HAL_UART_CLEAR_OREFLAG(&huart2);
    __HAL_UART_CLEAR_IDLEFLAG(&huart2);
	
    co2_rx_len = 0; //接受长度为0
    memset(co2_buffer, 0, sizeof(co2_buffer));  //清空缓冲区
    //启动接受空闲中断
    HAL_UARTEx_ReceiveToIdle_IT(&huart2, co2_buffer, sizeof(co2_buffer));

}



// 接收中断回调函数,在HAL_UARTEx_RxEventCallback中调用
void CO2_UART_Callback(uint16_t Size)
{
    //只要执行到这里co2_buffer 则已经有数据
    co2_cb_cnt++;
    co2_rx_len = Size;  //将实际接受的数据长度赋值给 co2_rx_len   串口接收中断

		
		HAL_UARTEx_ReceiveToIdle_IT(&huart2, co2_buffer, sizeof(co2_buffer)); // 开启接收数据
//    printf("co2_rx_len = %d, uart1_buf = %s\n", co2_rx_len, co2_buffer);
}

/**
 * @brief 获取CO2浓度值
 *
 * @param co2_value CO2浓度值
 * @param timeout 超时时间(ms)
 * @return uint8_t 0: 成功;  1:超时;  2:模块地址错误;  3:校验和错误
 */
uint8_t CO2_get_data(uint16_t *co2_value, uint32_t timeout)
{
      //HAL_GetTick返回系统Systick定时器计数值（计数值每隔1ms加1）
    uint32_t start_time = HAL_GetTick(); //50
    while (1)
    {
        if (co2_rx_len == CO2_RX_BUF_SIZE-1)
        {
            break;
        }
				//等待时间
        if (HAL_GetTick() - start_time > timeout)
        {
						
            return 1;
        }
    }
//		printf("%d",__LINE__);
		
    
		

    co2_rx_len = 0; // 重新接收

    // 1. 校验模块地址（第1字节为0x2C）
    if (co2_buffer[0] != 0x2C)
    {
        return 2;
    }

    // 2. 计算和校验
    uint8_t check_sum = 0;
    for (uint8_t i = 0; i < CO2_RX_BUF_SIZE - 2; i++)
    {
        check_sum += co2_buffer[i]; //累加前5字节
//                printf("[%d]:%#X\r\n", i, co2_buffer[i]);
            
    }
 
    if (check_sum != co2_buffer[CO2_RX_BUF_SIZE - 2]) // 校验和不匹配
    {
        return 3;
    }

    // 3. 解析CO2浓度值
    *co2_value = (co2_buffer[1] << 8) | co2_buffer[2];

    return 0;
}
