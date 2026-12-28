#include "app_main.h"
#include "main.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "light.h"
#include "delay.h"

uint16_t adc1_value[3];


/* 宏：计算数组元素个数，x 为数组名 */
#define ARRAY_SIZE(x) (sizeof(x) / sizeof(x[0]))

/* 串口1（调试串口）接收相关变量 */
uint8_t g_uart1_rx_buf[32] = {0}; /* 串口1接收缓冲区，容量 32 字节，初始化为 0 */
uint32_t g_uart1_rx_cnt = 0;	  /* 串口1接收计数器，记录已接收的字节数 */
uint32_t g_uart1_rx_end = 0;	  /* 串口1接收完成标志，0 表示未完成 */

static void ShowEnv(int16_t temp_x10,int16_t humi_x10,uint16_t Lux,uint16_t co2)
{
	char buf[24];
	
	sprintf(buf,"%6.1fC",temp_x10/10.0f);
	OLED_ShowString(0,0,"温度:",16);
	OLED_ShowString(40,0,buf,16);
	
	sprintf(buf,"%6.1f%%",humi_x10/10.0f);
	OLED_ShowString(0,16,"湿度:",16);
	OLED_ShowString(40,16,buf,16);
	
	sprintf(buf,"%5u lx",Lux);
	OLED_ShowString(0,32,"光照:",16);
	OLED_ShowString(40,32,buf,16);
	
	sprintf(buf,"%5u ppm",co2);
	OLED_ShowString(0,48,"CO2:",16);
	OLED_ShowString(40,48,buf,16);
}


// 替代main函数中的while循环
void app_main(void)
{
	lora_th_data_t dth;
	int8_t cmd;
	int16_t temp_x10=0;
	int16_t humi_x10=0;
	uint16_t Lux=0,co2=0;
	uint8_t mqtt_ok=0;
	
	oled_demo();
		/* 启动串口1空闲中断接收（调试用，接收上位机数据） */
	HAL_UARTEx_ReceiveToIdle_IT(&huart1, g_uart1_rx_buf, sizeof(g_uart1_rx_buf));
	
	//esp_mqtt_test1();
	
	while(Lora_TH_Init()!=0)
	{
		printf("lora fail\r\n");
		delay_ms(1000);
	}
	printf("lora OK\r\n");
	
	if(Mqtt_App_Init()==0)
	{
		mqtt_ok=1;
		printf("mqtt OK\r\n");
	}
	else
	{
		printf("mqtt fail\r\n");
	}
	
	

	ShowEnv(temp_x10,humi_x10,Lux,co2);
  while (1) // 你可以在这里处理其它事情的代码
  {
		//处理巴法云下发命令
		if(mqtt_ok)
		{
			cmd=Mqtt_App_Step();
			if(cmd!=MQTT_CMD_NONE)
			{
				Lora_Cmd_Send((uint8_t)cmd);
				printf("cloud cmd=%s -> LoRa\r\n", (cmd == LORA_CMD_ON) ? "on" : "off");
			}
		}
		
		
		if(Lora_Sersor_Recv(&dth,200)==0)
		{
			switch(dth.msg.type)
			{
				case LORA_TYPE_TH:
					temp_x10=dth.msg.temp_x10;
					humi_x10=dth.msg.humi_x10;
					printf("T=%.1f C, H=%.1f %%RH, RSSI=%d dBm, SNR=%d dB\r\n",
					       temp_x10 / 10.0f,
					       humi_x10 / 10.0f,
					       dth.rssi_dbm, dth.snr_db);
					if(mqtt_ok)
						Mqtt_App_PublishTH(&dth);	/* 上传巴法云 */
					break;
				case LORA_TYPE_LUX:
					Lux=(uint16_t)dth.msg.temp_x10;
					printf("Lux=%u lx, RSSI=%d dBm, SNR=%d dB\r\n",
					       Lux, dth.rssi_dbm, dth.snr_db);
					if(mqtt_ok)
						Mqtt_App_PublishLux(Lux);
					
					break;
				case LORA_TYPE_CO2:
					co2=(uint16_t)dth.msg.temp_x10;
					printf("CO2=%u ppm, RSSI=%d dBm, SNR=%d dB\r\n",
					       co2, dth.rssi_dbm, dth.snr_db);
					if(mqtt_ok)
						Mqtt_App_PublishCo(co2);
				
					break;
				default:
					break;
					
			}
			ShowEnv(temp_x10, humi_x10, Lux, co2);
			 
		}
  }
}
