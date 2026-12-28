#ifndef APP_MAIN_H    // 防止头文件重复包含
#define APP_MAIN_H

#include "main.h"
#include "tim.h" // 包含STM32CubeMX生成的TIM头文件
#include "usart.h"
#include "adc.h"
#include "delay.h"
#include "dht22.h"
#include "ISR.h"
#include "co2.h"
#include "oled_demo.h"
#include "oled.h"
#include "llcc68_p2p.h"
#include "esp_mqtt.h"
#include "esp.h"
#include "lora_dht22.h"
#include "mqtt_app.h"

extern uint16_t adc1_value[3];



// 函数声明
void delay_ms(uint32_t ms);
void app_main(void);

#endif

