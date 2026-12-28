#ifndef DEBUG_H
#define DEBUG_H

#include "main.h"
#include "app_main.h"

extern uint8_t g_buff[10];
extern uint8_t g_rx_flag;
extern uint8_t co2_buff[6];

void debug_test1(void);
void debug_test2(void);
void debug_UART_test2_Callback(void);


void debug_test3(void);
void debug_UART_test3_Callback(uint16_t Size);



void Co2_test(void);

// 这个函数被HAL_UART_RxCpltCallback()调用
void co2_UART_test2_Callback(void);


#endif // DEBUG_H
