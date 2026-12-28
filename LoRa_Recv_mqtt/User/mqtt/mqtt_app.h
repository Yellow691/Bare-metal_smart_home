#ifndef __MQTT_APP_H
#define __MQTT_APP_H

#include <stdint.h>
#include "lora_dht22.h"

#define MQTT_CMD_NONE  (-1)

//初始化ESP连接巴法云
uint8_t Mqtt_App_Init(void);

//把一帧温湿度发布到巴法云温湿度主题 0成功
uint8_t Mqtt_App_PublishTH(const lora_th_data_t *d);

//光照强度数据上传到巴法云主题
uint8_t Mqtt_App_PublishLux(uint16_t Lux);


//CO2数据上传到巴法云主题
uint8_t Mqtt_App_PublishCo(uint16_t co2);

//心跳
int8_t Mqtt_App_Step(void);

#endif
