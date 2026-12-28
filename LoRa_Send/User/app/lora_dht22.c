#include "lora_dht22.h"
#include <stdio.h>
#include <string.h>


//初始化函数单独放
uint8_t Lora_TH_Init(void)
{
	//初始化LoRa
	if(llcc68_init(&llcc68_ctx)!=LLCC68_STATUS_OK)
	{
		return 1;
	}
	return 0;
}

//终端读取温湿度数据，LORA发送温湿度数据给网关
uint8_t Lora_TH_Send(lora_msg_t *send)
{
	float temp=0.0f,humi=0.0f;
	lora_msg_t msg;
	
	
	if(DHT22_ReadData(&temp,&humi)!=0)
	{
		printf("dht22 fail\r\n");
		return 1;
	}
	
	
	msg.head=LORA_MSG_HEAD;
	msg.temp_x10=(int16_t)(temp*10.0f+(temp>=0?0.5f:-0.5f));
	msg.humi_x10=(int16_t)(humi*10.0f+0.5f);
	msg.tail=LORA_MSG_TAIL;
	msg.type=LORA_TYPE_TH;
	msg.cmd=0;
	
	
	if(llcc68_lora_send(&llcc68_ctx,(const uint8_t *)&msg,sizeof(msg),1000)!=LLCC68_STATUS_OK)
	{
		printf("send dht22 FAIL\r\n");
		return 2;
	}
	
	
	if (send != NULL)
  {
     *send = msg;
  }
	return 0;
	
}

//传感器初始化，启动ADC DMA采样和CO2串口接收
void Lora_Sensor_Init(void)
{
	HAL_ADC_Start_DMA(&hadc1,(uint32_t *)adc1_value,3);
	
	//co2串口空闲中断接收
	CO2_UART_Receive_Start();
}
	
//通用单值传感器发送，type区分类型，value为数值
static uint8_t Lora_Sensor_Send(uint8_t type,uint16_t value)
{
	lora_msg_t msg;
	
	msg.head=LORA_MSG_HEAD;
	msg.type=type;						//类型
	msg.cmd=0;
	msg.temp_x10=(int16_t)value;	//单位传感器数值
	msg.humi_x10=0;
	msg.tail=LORA_MSG_TAIL;
	
	if(llcc68_lora_send(&llcc68_ctx,(const uint8_t *)&msg,sizeof(msg),1000)!=LLCC68_STATUS_OK)
	{
		printf("send type=%d FAIL\r\n",type);
		return 2;
	}
	
	return 0;
	
}

//光照强度通过Lora发送
uint8_t Lora_Lux_Send(void)
{
	uint16_t Lux;
	
	
	Lux=GetLux();
	
	if(Lora_Sensor_Send(LORA_TYPE_LUX,Lux)!=0)
	{
		printf("Lux FAIL\r\n");
		return 1;
	}
	
	
	printf("Lux=%u\r\n",Lux);
	
	return 0;
}

//co2通过Lora发送
uint8_t Lora_Co_Send(void)
{
	uint16_t co2=0;
	
	printf("co2_rx_len=%d\r\n",co2_rx_len);
	if(co2_rx_len!=CO2_RX_BUF_SIZE-1)
	{
		printf("Co2_1 FAIL\r\n");
		return 1;
	}
	
	
	if(CO2_get_data(&co2,1000)!=0)
	{
		printf("Co2_2 FAIL\r\n");
		return 2;
	}
	
	if(Lora_Sensor_Send(LORA_TYPE_CO2,co2)!=0)
	{
		printf("Co2_3 FAIL\r\n");
		return 3;
	}
	
	printf("co2=%u\r\n",co2);
	return 0;
}

uint8_t Lora_Recv_cmd(uint8_t *cmd,uint32_t timeout_ms)
{
	uint8_t rx_buf[LORA_PAYLOAD_LEN];
	uint16_t rx_len=0;
	llcc68_pkt_status_lora_t st;
  lora_msg_t msg;
	
	if(llcc68_lora_receive_mode(&llcc68_ctx,timeout_ms)!=LLCC68_STATUS_OK)return 1;
	if(llcc68_lora_receive_data(&llcc68_ctx,rx_buf,&rx_len,&st,timeout_ms)!=LLCC68_STATUS_OK)return 2;
	
	if(rx_len!=sizeof(lora_msg_t))return 3;
	memcpy(&msg,rx_buf,sizeof(msg));
	
	if(msg.head!=LORA_MSG_HEAD||msg.tail!=LORA_MSG_TAIL)return 4;
	if(msg.type!=LORA_TYPE_CMD)return 5;
	
	*cmd=msg.cmd;
	return 0;
	
	
}


