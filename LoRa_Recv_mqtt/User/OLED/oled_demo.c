#include "oled_demo.h"
#include "oled.h"
#include "bmp.h"
void oled_demo(void)
{
  OLED_Init();
  OLED_Clear();
	
  // OLED_ShowNum(30, 30, 1024, 4, 16); // 显示数字1024
	
//	for(int i=0;i<3;i++)
//	{
//		OLED_ShowCHinese(12+16*i,0,i,16);
//	}
	
//		
		
		

	
	//OLED_DrawBMP(0, 0, 64, 64, g_image_dot_1_mono_64x64);
	//OLED_DrawBMP(90, 30, 32, 32, g_image_dot_confused_face_color_24bit_32x32);
  //OLED_DrawBMP(90, 30, 16, 16, g_image_dot_tem_16x16);
}
