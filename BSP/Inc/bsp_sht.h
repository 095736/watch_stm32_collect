#ifndef __SHT_DRIVER_H
#define __SHT_DRIVER_H

#include "stm32l0xx_hal.h"
#include "i2c_lock.h"

 //SHT30/SHT20 通用地址
#define SHT_DEV_ADDR        0x44

// 全局I2C & 互斥锁
extern I2C_HandleTypeDef  hi2c1;
extern i2c_mutex_t        i2c1_mutex;

// 温湿度数据结构体
typedef struct
{
    float temp;
    float humi;
}SHT_DataTypeDef;

// 底层寄存器读写
HAL_StatusTypeDef SHT_WriteReg(uint8_t reg, uint8_t *pBuf, uint16_t len);
HAL_StatusTypeDef SHT_ReadReg(uint8_t reg, uint8_t *pBuf, uint16_t len);

// 设备初始化 + 周期采集
HAL_StatusTypeDef SHT_Init(void);
HAL_StatusTypeDef SHT_GetData(SHT_DataTypeDef *pSht);

#endif