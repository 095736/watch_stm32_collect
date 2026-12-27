#ifndef __BSP_MAX30102_H
#define __BSP_MAX30102_H

#include "stm32l0xx_hal.h"
#include "i2c_lock.h"

#define MAX30102_DEV_ADDR    0x57  // 7位I2C地址

// 外部引用
extern I2C_HandleTypeDef hi2c1;
extern i2c_mutex_t i2c1_mutex;

// 数据结构体 - 完全仿照MPU6050风格
typedef struct
{
    uint32_t red;    // 红光ADC值
    uint32_t ir;     // 红外光ADC值
} MAX30102_Data_t;

// 函数声明 - 完全仿照MPU6050风格
HAL_StatusTypeDef MAX30102_WriteReg(uint8_t reg, uint8_t dat);
HAL_StatusTypeDef MAX30102_ReadReg(uint8_t reg, uint8_t *buf, uint16_t len);
HAL_StatusTypeDef MAX30102_Init(void);
HAL_StatusTypeDef MAX30102_GetSample(MAX30102_Data_t *max);

#endif