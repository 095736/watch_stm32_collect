#include "bsp_battery.h"
#include "sys.h"

extern ADC_HandleTypeDef hadc;

//读取ADC原始数值 0~4095
uint16_t Get_Adc_Raw(void)
{
    HAL_ADC_Start(&hadc);
    HAL_ADC_PollForConversion(&hadc, HAL_MAX_DELAY);
    uint16_t adc_val = HAL_ADC_GetValue(&hadc);
    HAL_ADC_Stop(&hadc);
    return adc_val;
}

//转换成实际电压(V)，基准3.3V、12位分辨率
float Get_Adc_Voltage(void)
{
    uint16_t data = Get_Adc_Raw();
    return data * 3.3f / 4095.0f;
}

// 硬件到位后可在此加自检（如读值是否在合理范围）
HAL_StatusTypeDef Battery_Init(void)
{
    (void)Get_Adc_Raw();  // 试读一次验证 ADC 通路
    return HAL_OK;
}

float Battery_GetVoltage(void)
{
    return Get_Adc_Voltage();
}

// 简单线性映射：3.3V→100%，3.0V→0%（锂电池平台电压，后续可改查表）
uint8_t Battery_GetPercent(void)
{
    float v = Battery_GetVoltage();
    if (v >= 3.3f) return 100;
    if (v <= 3.0f) return 0;
    return (uint8_t)((v - 3.0f) / 0.3f * 100.0f);
}
