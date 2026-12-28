#include "app_main.h"
#include "main.h"

#include <stdio.h>

#include "delay.h"


uint16_t adc1_value[3];

//static TaskHandle_t TaskLora_Handle;
//static void User_Lora(void *pvParameters);

// 替代main函数中的while循环
void app_main(void)
{
//	xTaskCreate(User_Lora,"Lora",512,NULL,3,&TaskLora_Handle);
	
	uint32_t tick = HAL_GetTick();
	uint8_t cmd;
	uint8_t step=0;		//0温湿度 1光照 2co2
	
	while(Lora_TH_Init()!=0)
	{
		printf("lora failed\r\n");
    delay_ms(1000);
	}
	
	Lora_Sensor_Init();
	printf("lora OK\r\n");

  while (1) // 你可以在这里处理其它事情的代码
  {
		static uint32_t dbg_tick = 0;

		if (HAL_GetTick() - dbg_tick >= 2000)
		{
			dbg_tick = HAL_GetTick();
			printf("irq=%lu cb=%lu len=%u ne=%lu ore=%lu SR=0x%04X CR1=0x%04X IRQen=%u\r\n",
           usart2_irq_cnt, co2_cb_cnt, co2_rx_len,
           usart2_ne_cnt, usart2_ore_cnt,
           USART2->SR, USART2->CR1,
           (unsigned int)NVIC_GetEnableIRQ(USART2_IRQn));
		}
		
		
		if(HAL_GetTick()-tick>=1000)
		{
			tick = HAL_GetTick();
			
			if(step==0)
			{
				Lora_TH_Send(NULL);
			}else if(step==1)
			{
				Lora_Lux_Send();
			}else if(step==2)
			{
				Lora_Co_Send();
			}
			
			step++;
			if(step>=3)
				step=0;
			
			//等待接收命令
//		if(Lora_Recv_cmd(&cmd,100)==0)
//		{
//			if(cmd==LORA_CMD_ON)
//			{
//				LED2_On();
//			}
//			else if (cmd == LORA_CMD_OFF)
//      {
//        LED2_Off();
//      }
//		}
		
		
  }

}

//void User_Lora(void *pvParameters)
//{

//	uint32_t tick = HAL_GetTick();
//	uint8_t cmd;
//	uint8_t step=0;		//0温湿度 1光照 2co2
//	
//	while(Lora_TH_Init()!=0)
//	{
//		printf("lora failed\r\n");
//    delay_ms(1000);
//	}
//	
//	Lora_Sensor_Init();
//	printf("lora OK\r\n");
//	
//	for(;;)
//	{
//		static uint32_t dbg_tick = 0;

//		if (HAL_GetTick() - dbg_tick >= 2000)
//		{
//			dbg_tick = HAL_GetTick();
//			printf("irq=%lu cb=%lu len=%u ne=%lu ore=%lu SR=0x%04X CR1=0x%04X IRQen=%u\r\n",
//           usart2_irq_cnt, co2_cb_cnt, co2_rx_len,
//           usart2_ne_cnt, usart2_ore_cnt,
//           USART2->SR, USART2->CR1,
//           (unsigned int)NVIC_GetEnableIRQ(USART2_IRQn));
//		}
//		
//		
//		if(HAL_GetTick()-tick>=1000)
//		{
//			tick = HAL_GetTick();
//			
//			if(step==0)
//			{
//				Lora_TH_Send(NULL);
//			}else if(step==1)
//			{
//				Lora_Lux_Send();
//			}else if(step==2)
//			{
//				Lora_Co_Send();
//			}
//			
//			step++;
//			if(step>=3)
//				step=0;
//			
//			//等待接收命令
////		if(Lora_Recv_cmd(&cmd,100)==0)
////		{
////			if(cmd==LORA_CMD_ON)
////			{
////				LED2_On();
////			}
////			else if (cmd == LORA_CMD_OFF)
////      {
////        LED2_Off();
////      }
////		}
//		}
//		
//		vTaskDelay(3);
//	}
//}
