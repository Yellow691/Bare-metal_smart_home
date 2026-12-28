#include "lora_dht22.h"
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

//判断是否为已知的环境数据类型
static uint8_t Lora_IsValidTyoe(uint8_t type)
{
	switch(type)
	{
		case LORA_TYPE_TH:
			return 1;
		case LORA_TYPE_LUX:
			return 2;
		case LORA_TYPE_CO2:
			return 3;
		
		default:
			return 0;
	}
}

//LORA接收温湿度、光照、co2数据
uint8_t Lora_Sersor_Recv(lora_th_data_t *out, uint32_t timeout_ms)
{
	uint8_t rx_buf[LORA_PAYLOAD_LEN];
	uint16_t rx_len = 0;
	llcc68_pkt_status_lora_t pkt_status;
	
	
	//接收前重新进入Rx
	if(llcc68_lora_receive_mode(&llcc68_ctx,timeout_ms)!=LLCC68_STATUS_OK)
		return 1;
	/* 等待一包，最多阻塞 timeout_ms，收到或超时都返回 */
	if(llcc68_lora_receive_data(&llcc68_ctx,rx_buf,&rx_len,&pkt_status,timeout_ms)!=LLCC68_STATUS_OK)
	{
		return 2;
	}
	
	if(rx_len!=sizeof(lora_msg_t))
	{
		return 3;
	}
	
	memcpy(&out->msg,rx_buf,sizeof(out->msg));	//拷贝
	if(out->msg.head!=LORA_MSG_HEAD||out->msg.tail!=LORA_MSG_TAIL)
	{
		return 4;		
	}
	
	//不是温湿度帧不要
	if(!Lora_IsValidTyoe(out->msg.type))	return 5;
	
	out->rssi_dbm=pkt_status.rssi_pkt_in_dbm;
	out->snr_db=pkt_status.snr_pkt_in_db;
	
	return 0;
	
}



//LORA发送巴法云命令给终端
uint8_t Lora_Cmd_Send(uint8_t cmd)
{
	lora_msg_t msg;
	uint8_t i;
	
	msg.head=LORA_MSG_HEAD;
	msg.type=LORA_TYPE_CMD;
	msg.cmd=cmd;
	msg.temp_x10=0;
	msg.humi_x10=0;
	msg.tail=LORA_MSG_TAIL;
	
	for(i=0;i<3;i++)
	{
		if(llcc68_lora_send(&llcc68_ctx,(const uint8_t *)&msg,sizeof(msg),500)==LLCC68_STATUS_OK)
		return 0;
		
		delay_ms(100);
	}
	
	return 1;
}


