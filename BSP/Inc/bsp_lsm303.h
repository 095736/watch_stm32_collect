#ifndef __BSP_LSM303_H__
#define __BSP_LSM303_H__

#include "stm32l0xx_hal.h"

// LSM303（磁力计+加速度计）——硬件未到，接口先占位
// 模块到位后在此补：Init / 读磁力 / 读加速度
HAL_StatusTypeDef LSM303_Init(void);

#endif
