#ifndef __BSP_BATTERY_H__
#define __BSP_BATTERY_H__

#include "stm32l0xx_hal.h"

// 电池电量检测（ADC 分压方案，硬件就绪后可用）
HAL_StatusTypeDef Battery_Init(void);   // 初始化校验（ADC 由 MX_ADC_Init 完成）
float             Battery_GetVoltage(void);  // 电压 V
uint8_t           Battery_GetPercent(void);  // 电量 %（简单线性映射 3.3V~3.0V → 100~0）

#endif
