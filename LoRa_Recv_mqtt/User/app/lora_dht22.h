#ifndef __LORA_DHT22_H
#define __LORA_DHT22_H

#include <stdint.h>
#include "llcc68_p2p.h"
#include "lora_proto.h"
#include "app_main.h"


/* 初始化LoRa并进入接收模式，0=成功 */
uint8_t Lora_TH_Init(void);

/* 接收一包温湿度数据
 * 返回：0=成功，1=进入RX失败，2=接收超时/失败，3=长度错误，4=帧头帧尾错误 */
uint8_t Lora_Sersor_Recv(lora_th_data_t *out, uint32_t timeout_ms);
uint8_t Lora_Cmd_Send(uint8_t cmd);




#endif


