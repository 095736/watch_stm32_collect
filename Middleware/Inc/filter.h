#ifndef __FILTER_H
#define __FILTER_H

#include "stm32l0xx_hal.h"

//########################### MPU6050 互补滤波 ###########################
typedef struct
{
    float angle;
    float gyro_weight;
    float dt;
}Filter_MPU6050_TypeDef;

void Filter_MPU6050_Init(Filter_MPU6050_TypeDef *f, float dt);
float Filter_MPU6050_Update(Filter_MPU6050_TypeDef *f, float gyro_rate, float acc_angle);

//########################### SHT温湿度 滑动平均 ###########################
typedef struct
{
    float *buf;
    uint8_t size;
    uint8_t idx;
    float sum;
}Filter_SHT_TypeDef;

void Filter_SHT_Init(Filter_SHT_TypeDef *f, float *buf, uint8_t win_size);
float Filter_SHT_Update(Filter_SHT_TypeDef *f, float val);

//########################### 编码器 滑动平均 ###########################
typedef struct
{
    int16_t *buf;
    uint8_t size;
    uint8_t idx;
    int32_t sum;
}Filter_Encoder_TypeDef;

void Filter_Encoder_Init(Filter_Encoder_TypeDef *f, int16_t *buf, uint8_t win_size);
int16_t Filter_Encoder_Update(Filter_Encoder_TypeDef *f, int16_t val);

#endif