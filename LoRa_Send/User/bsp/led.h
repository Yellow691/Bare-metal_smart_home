#ifndef __LED_H
#define __LED_H

#include "main.h"

/* LED 引脚定义 */
#define LED1_GPIO_PORT  GPIOA
#define LED1_GPIO_PIN   GPIO_PIN_8

#define LED2_GPIO_PORT  LED3_GPIO_Port
#define LED2_GPIO_PIN   LED3_Pin

/* LED 电平定义（低电平点亮） */
#define LED_ON          GPIO_PIN_RESET
#define LED_OFF         GPIO_PIN_SET

/* 初始化（GPIO已由CubeMX配置，此处可留空或做额外设置） */
void LED_Init(void);

/* LED1 控制 */
void LED1_On(void);  //开
void LED1_Off(void); //关
void LED1_Toggle(void);
void LED1_Blink(uint32_t on_ms, uint32_t off_ms, uint8_t times);

/* LED2 控制 */
void LED2_On(void);
void LED2_Off(void);
void LED2_Toggle(void);
void LED2_Blink(uint32_t on_ms, uint32_t off_ms, uint8_t times);

/* 双 LED 同时控制 */
void LED_AllOn(void);
void LED_AllOff(void);

#endif
