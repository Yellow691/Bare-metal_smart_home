#ifndef __LORA_PROTO_H
#define __LORA_PROTO_H

#include <stdint.h>

#define LORA_MSG_HEAD   0xA5
#define LORA_MSG_TAIL   0x5A

//消息类型
#define LORA_TYPE_TH 0x01		//温湿度数据	Send->Recv
#define LORA_TYPE_CMD 0x02	//控制指令	Recv->Send
#define LORA_TYPE_LUX 0x03	//光照强度	Send->Recv
#define LORA_TYPE_CO2 0x04	//CO2			Send->Recv


//控制命令码
#define LORA_CMD_OFF 	0x00
#define LORA_CMD_ON		0x01

typedef __packed struct 
{
	uint8_t head;
	uint8_t type;
	uint8_t cmd;
	int16_t temp_x10;
	int16_t humi_x10;
	uint8_t tail;
}lora_msg_t;

typedef struct
{
    lora_msg_t msg;
    int16_t rssi_dbm;
    int8_t  snr_db;
} lora_th_data_t;



#endif
