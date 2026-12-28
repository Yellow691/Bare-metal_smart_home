#include "mqtt_app.h"
#include "esp_mqtt.h"
#include "esp.h"
#include <stdio.h>

#include "main.h"
#include <string.h>
#include <stdlib.h>
#include "delay.h"
#include "usart.h"
#include "led.h"

//上次发送MQTT心跳的时刻
static uint32_t s_last_heart_tick=0;

//初始化ESP并连接巴法云
uint8_t Mqtt_App_Init(void)
{
	if(esp_mqtt_init()!=0)
	{
		return 1;
	}
	//记录心跳计时起点
	s_last_heart_tick=HAL_GetTick();
	
	return 0;
}

//把一帧温湿度数据发布到巴法云温湿度主题
uint8_t Mqtt_App_PublishTH(const lora_th_data_t *d)
{
	char pay[32];
	
	if(d==NULL)
	{
		return 1;
	}
	
	//巴法云温湿度主题数据格式
	sprintf(pay,"#%.1f#%.1f",
					d->msg.temp_x10/10.0f,
					d->msg.humi_x10/10.0f);
	
	//发布到巴法云
	mqtt_publish_data(MQTT_PUBLISH_TOPIC,pay,0);
	
	printf("[MQTT] 发布 %s -> %s\r\n", pay, MQTT_PUBLISH_TOPIC);
	return 0;
	
}

//发送单个传感器数据到巴法云主题
static uint8_t Mqtt_App_PublishValue(const char * topic,uint16_t value)
{
	char pay[16];
	
	sprintf(pay,"%u",value);
	
	mqtt_publish_data((char *)topic,pay,0);
	
	printf("[MQTT] 发布 %s -> %s\r\n", pay, topic);
	return 0;
}

//光照强度数据上传到巴法云主题
uint8_t Mqtt_App_PublishLux(uint16_t Lux)
{
	return Mqtt_App_PublishValue(BAFA_TOPIC_LUX,Lux);
}

//CO2数据上传到巴法云主题
uint8_t Mqtt_App_PublishCo(uint16_t co2)
{
	return Mqtt_App_PublishValue(BAFA_TOPIC_CO2,co2);
}

//解析下发的指令
int8_t Mqtt_App_Step(void)
{
	//默认本轮无下发指令
    int8_t ret = MQTT_CMD_NONE;

	//CONNECT声明60秒超时，每50秒发一次，防止服务器断开
    if (HAL_GetTick() - s_last_heart_tick >= 50000)
    {
        mqtt_send_heart();
        s_last_heart_tick = HAL_GetTick();
    }

		//ESP串口收到完整数据且处于透传模式，才解析缓冲区
    if (g_esp_rx_end && g_esp_transparent_transmission_sta)
    {
			uint16_t offset = 0;		//当前正在解析的报文在缓冲区里的起始下标
        char topic[32] = {0};	//存放当前报文的topic

				//可能有多条报文粘在一起，循环解析
        while (offset + 1 < g_esp_rx_cnt)
        {
            uint8_t pkt_type = g_esp_rx_buf[offset];				//报文类型
            uint8_t remain_len = g_esp_rx_buf[offset + 1];	//剩余长度

					//长度为0或数据不完整，放弃
            if (remain_len == 0 || offset + 2 + remain_len > g_esp_rx_cnt)
            {
                break;
            }
					//0x30 = PUBLISH，即服务器下发给设备的消息
            if (pkt_type == 0x30)   /* PUBLISH */
            {
							//topic长度，高字节在前(大端)
                uint16_t topic_len = (g_esp_rx_buf[offset + 2] << 8) | g_esp_rx_buf[offset + 3];
                /* 本条报文结束下标 = 起始 + 固定头2B + 剩余长度 */
								uint16_t pkt_end   = offset + 2 + remain_len;
							/* payload起始下标 = 固定头2B + 主题长度字段2B + 主题长度 */
                uint16_t payload_offset = offset + 2 + 2 + topic_len;

							/* 拷贝topic，最多31字节，局部缓冲区已清零保证'\0'结尾 */
                uint16_t copy_len = topic_len > 31 ? 31 : topic_len;
                memset(topic, 0, sizeof(topic));
                memcpy(topic, (void *)&g_esp_rx_buf[offset + 4], copy_len);

							/* 有payload且topic是LED主题才处理 */
                if (pkt_end > payload_offset && strcmp(topic, BAFA_TOPIC_LED) == 0)
                {
                    char payload[16] = {0};			/* 局部payload缓冲区，保证\0结尾 */
                    uint16_t payload_len = pkt_end - payload_offset;	/* payload实际长度 */
                    if (payload_len > sizeof(payload) - 1)		/* 最多拷贝15字节，留1字节给'\0' */
                    {
                        payload_len = sizeof(payload) - 1;
                    }
                    memcpy(payload, (void *)&g_esp_rx_buf[payload_offset], payload_len);

                    if (strcmp(payload, "on") == 0)
                    {
                        ret = LORA_CMD_ON;
                    }
                    else if (strcmp(payload, "off") == 0)
                    {
                        ret = LORA_CMD_OFF;
                    }
                }
            }
						
						/* 跳过本条报文，指向缓冲区里下一条报文 */
            offset += 2 + remain_len;
        }

        esp_clear_rx_buf();
    }

    return ret;
}
