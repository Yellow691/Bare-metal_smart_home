#ifndef __CO2_H
#define __CO2_H

#include "main.h"
#include "usart.h"
#include "app_main.h"

#define CO2_RX_BUF_SIZE 7 // 调试接收缓冲区大小

extern uint8_t co2_buffer[CO2_RX_BUF_SIZE]; // CO2接收缓冲
extern volatile uint8_t co2_rx_len;         // CO2接收长度

extern volatile uint32_t co2_cb_cnt;      // 进 CO2_UART_Callback 的次数
extern volatile uint32_t usart2_irq_cnt;  // 进 USART2_IRQHandler 的次数

extern volatile uint32_t usart2_ne_cnt;
extern volatile uint32_t usart2_ore_cnt;


void CO2_Init(void);

void CO2_UART_Callback(uint16_t Size);
void CO2_UART_Receive_Start(void);
uint8_t CO2_get_data(uint16_t *co2_value, uint32_t timeout);

#endif
