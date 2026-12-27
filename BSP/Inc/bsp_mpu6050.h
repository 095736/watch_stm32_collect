#ifndef __BSP_MPU6050_H
#define __BSP_MPU6050_H

#include "stm32l0xx_hal.h"
#include "i2c_lock.h"


#define MPU6050_DEV_ADDR    0x68

// 外部引用 全局统一I2C句柄 + 全局互斥锁
extern I2C_HandleTypeDef  hi2c1;
extern i2c_mutex_t        i2c1_mutex;

// 数据结构体
typedef struct
{
    float ax, ay, az;
    float gx, gy, gz;
} MPU6050_Data_t;

// 函数
HAL_StatusTypeDef MPU6050_WriteReg(uint8_t reg, uint8_t dat);
HAL_StatusTypeDef MPU6050_ReadReg(uint8_t reg, uint8_t *buf, uint16_t len);
HAL_StatusTypeDef MPU6050_Init(void);
HAL_StatusTypeDef MPU6050_GetSample(MPU6050_Data_t *mpu);

#endif