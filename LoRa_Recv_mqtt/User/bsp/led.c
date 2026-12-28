#include "led.h"
#include "delay.h"

/**
 * @brief  LED 初始化
 *         GPIO 已由 CubeMX 的 MX_GPIO_Init() 完成配置，此处仅做封装
 */
void LED_Init(void)
{
    LED1_Off();
    LED2_Off();
}

/* ===================== LED1 (PA8) ===================== */

void LED1_On(void)
{
    HAL_GPIO_WritePin(LED1_GPIO_PORT, LED1_GPIO_PIN, LED_ON);
}

void LED1_Off(void)
{
    HAL_GPIO_WritePin(LED1_GPIO_PORT, LED1_GPIO_PIN, LED_OFF);
}

void LED1_Toggle(void)
{
    HAL_GPIO_TogglePin(LED1_GPIO_PORT, LED1_GPIO_PIN);
}

/**
 * @brief  LED1 闪烁
 * @param  on_ms   亮灯持续时间 (ms)
 * @param  off_ms  灭灯持续时间 (ms)
 * @param  times   闪烁次数 (0 表示无限循环)
 */
void LED1_Blink(uint32_t on_ms, uint32_t off_ms, uint8_t times)
{
    uint8_t i;
    if (times == 0)
    {
        while (1)
        {
            LED1_On();
            HAL_Delay(on_ms);
            LED1_Off();
            HAL_Delay(off_ms);
        }
    }
    for (i = 0; i < times; i++)
    {
        LED1_On();
        HAL_Delay(on_ms);
        LED1_Off();
        HAL_Delay(off_ms);
    }
}

/* ===================== LED2 (PB15) ===================== */

void LED2_On(void)
{
    HAL_GPIO_WritePin(LED2_GPIO_PORT, LED2_GPIO_PIN, LED_ON);
}

void LED2_Off(void)
{
    HAL_GPIO_WritePin(LED2_GPIO_PORT, LED2_GPIO_PIN, LED_OFF);
}

void LED2_Toggle(void)
{
    HAL_GPIO_TogglePin(LED2_GPIO_PORT, LED2_GPIO_PIN);
}

/**
 * @brief  LED2 闪烁
 * @param  on_ms   亮灯持续时间 (ms)
 * @param  off_ms  灭灯持续时间 (ms)
 * @param  times   闪烁次数 (0 表示无限循环)
 */
void LED2_Blink(uint32_t on_ms, uint32_t off_ms, uint8_t times)
{
    uint8_t i;
    if (times == 0)
    {
        while (1)
        {
            LED2_On();
            HAL_Delay(on_ms);
            LED2_Off();
            HAL_Delay(off_ms);
        }
    }
    for (i = 0; i < times; i++)
    {
        LED2_On();
        HAL_Delay(on_ms);
        LED2_Off();
        HAL_Delay(off_ms);
    }
}

/* ===================== 双 LED 组合 ===================== */

void LED_AllOn(void)
{
    LED1_On();
    LED2_On();
}

void LED_AllOff(void)
{
    LED1_Off();
    LED2_Off();
}
