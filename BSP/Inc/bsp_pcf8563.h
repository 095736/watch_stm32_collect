#ifndef __PCF8563_H
#define __PCF8563_H

#include "stm32l0xx_hal.h"
#include "i2c_lock.h"

#define PCF8563_DEV_ADDR    0xA2

extern I2C_HandleTypeDef hi2c1;
extern i2c_mutex_t       i2c1_mutex;

// 时间结构体
typedef struct
{
    uint8_t year;
    uint8_t month;
    uint8_t day;
    uint8_t week;
    uint8_t hour;
    uint8_t min;
    uint8_t sec;
}PCF8563_TimeTypeDef;

HAL_StatusTypeDef PCF8563_WriteReg(uint8_t reg,uint8_t dat);
HAL_StatusTypeDef PCF8563_ReadReg(uint8_t reg,uint8_t *buf,uint16_t len);
HAL_StatusTypeDef PCF8563_Init(void);
HAL_StatusTypeDef PCF8563_SetTime(PCF8563_TimeTypeDef *time);
HAL_StatusTypeDef PCF8563_ReadTime(PCF8563_TimeTypeDef *time);

#endif