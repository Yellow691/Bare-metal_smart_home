#include "light.h"
#include "adc.h" // 包含STM32Cubemx生成的ADC驱动代码

// 定义阈值（适配电压计算场景，3.3V量程下，1e-4f对应约0.33mV，足够精确）
#define EPSILON    (1e-4f) // 极小阈值，可根据场景调整

// 变量声明
typedef struct
{
   uint32_t ohm; // 光敏电阻值
   uint16_t lux; // 勒克斯
} PhotoRes_TypeDef;

// GL5528光敏电阻的阻值与流明对应的关系
const PhotoRes_TypeDef GL5528[] =
    {
        {100000, 0}, // 接近全黑
        {70000, 1},  // 极暗环境
        {50000, 1},  // 深夜无灯
        {40000, 1},  // 昏暗角落
        {30000, 2},  // 弱光环境
        {20000, 4},  // 夜间灯光旁
        {15000, 5},  // 傍晚室内
        {10000, 10}, // 昏暗室内
        {7000, 17},  // 普通室内
        {5000, 29},  // 室内台灯旁
        {4000, 45},  // 明亮室内
        {3000, 68},  // 晴天窗边
        {2000, 124}, // 晴天户外阴影
        {1000, 350}, // 烈日 / 强光直射
};



// 获取光敏电压
static float get_light_voltage(void)
{
    float voltage = 0;
  
//    HAL_ADC_Start(&hadc1); // 启动ADC

//    // 等待转换完成，阻塞等待
//    while(HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY) != HAL_OK);
//        
//        
//        
//    uint16_t adc_value = HAL_ADC_GetValue(&hadc1); // 获取ADC值
		uint16_t adc_value = adc1_value[1];							//获取ADC值
    voltage = (float)adc_value * 3.3 / 4096;       // 将ADC值转换为电压值
    return voltage;


}

//10次平均法
float get_light_average(void)
{
	int i = 0;
	float value = 0;
	
	for(i=0; i<10; i++)
	{
		value+=get_light_voltage();
	}
	
	return value/10.0;
	
}

//中位值(去极值平均)
float get_light_median(void)
{
	int i = 0;
	float value=0,min, max;
	float arr[10] = {0};
	
	for(i=0; i<10; i++)
	{
		arr[i]=get_light_voltage();
		value +=arr[i];
	}
	
	min = arr[0];
	max = arr[0];
	
	for(i=1; i<10; i++)
	{
		if(min >= arr[i])
		{
			min = arr[i];
		}
		
		if(max <= arr[i])
		{
			max = arr[i];
		}
		
	}	
  
	
	value = value-min-max;
	
	
	return value/8.0;
	
}

// 遍历数组，获取光照度单位lux
// Lux是照度的单位，用来衡量物体表面所接收到的光通量。简单来说，它表示“有多亮的光照在某个表面上”
uint16_t GetLux(void)
{
    int i;
    uint16_t lux = 0;
    //float voltage = get_light_voltage();
	
	 //float voltage = get_light_average();
	float voltage = get_light_median();
#if 0  // 防止除零错误                 
    if (((3.3 - voltage) >= 0.0f && (3.3 - voltage) < EPSILON) ||
         ((3.3 - voltage) < 0.0f && -(3.3 - voltage) < EPSILON)) 
        return 0;   // 如果电压接近3.3V，则阻值非常大，光照度非常小，接近全黑
#endif
     // 电压转换为电阻值 (3.3-v)/R9=v/r, r = （R9）10k * v / (3.3 - v) 
    uint32_t resistance = (uint32_t)(10.0f * 1000 * voltage ) / (3.3 - voltage);

    // 查表法，根据电阻值得出光照度
    for (i = 0; i < sizeof(GL5528) / sizeof(GL5528[0]); i++)
    {
        lux = GL5528[i].lux;
        if (resistance >= GL5528[i].ohm)
        {
            break;
        }
    }
    return lux;
}

//获取光照强度对应的PWM占空比
uint16_t GetluxLED(void)
{
	float value = get_light_median();
	
	uint16_t PWM_LED=value/3.3f*1000.0f;	//先把阻值转为电压量程再转为占空比量程
	
	if(PWM_LED>999)PWM_LED=999;
	
	return PWM_LED;
}


