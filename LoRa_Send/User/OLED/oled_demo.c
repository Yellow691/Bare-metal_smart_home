#include "oled_demo.h"
#include "oled.h"
#include "bmp.h"
void oled_demo(void)
{
  OLED_Init();
  OLED_Clear();
	
//	uint16_t lux = 0;       // 光照强度值
//	uint16_t co2=0;
//	float temp=0.0f,humi=0.0f;
  // OLED_ShowNum(30, 30, 1024, 4, 16); // 显示数字1024
	
//	for(int i=0;i<3;i++)
//	{
//		OLED_ShowCHinese(12+16*i,0,i,16);
//	}
	
//	CO2_get_data(&co2,1000);
//	DHT22_ReadData(&temp,&humi);
//	lux = GetLux();
	
//		OLED_ShowString(0, 0, "温度:", 16);
//		OLED_ShowNum(50,0,(uint32_t)temp,3,16);
//		OLED_ShowString(0, 16, "湿度:", 16);
//		OLED_ShowNum(50,16,(uint32_t)humi,3,16);
//		OLED_ShowString(0, 32, "光照强度:", 16);
//		OLED_ShowNum(80,32,(uint32_t)lux,3,16);
//		OLED_ShowString(0, 48, "二氧化碳:", 16);
//		OLED_ShowNum(80,48,(uint32_t)co2,3,16);
		
	
	//OLED_DrawBMP(0, 0, 64, 64, g_image_dot_1_mono_64x64);
	//OLED_DrawBMP(90, 30, 32, 32, g_image_dot_confused_face_color_24bit_32x32);
  //OLED_DrawBMP(90, 30, 16, 16, g_image_dot_tem_16x16);
}
