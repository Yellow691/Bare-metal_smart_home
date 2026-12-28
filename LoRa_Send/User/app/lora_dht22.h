#ifndef __LORA_DHT22_H
#define __LORA_DHT22_H

#include "app_main.h"
#include <stdint.h>
#include "llcc68_p2p.h"
#include "lora_proto.h"





uint8_t Lora_TH_Init(void);
uint8_t Lora_TH_Send(lora_msg_t *send);
/* 返回 0=收到合法命令；1/2=进RX或接收失败；3~5=长度/帧头帧尾/类型错误 */
uint8_t Lora_Recv_cmd(uint8_t *cmd,uint32_t timeout_ms);

//传感器初始化，启动ADC DMA采样和CO2串口接收
void Lora_Sensor_Init(void);


//光照强度通过Lora发送
uint8_t Lora_Lux_Send(void);


//co2通过Lora发送
uint8_t Lora_Co_Send(void);


#endif

