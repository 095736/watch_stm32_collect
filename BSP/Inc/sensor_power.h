// sensor_collector.h
#ifndef __SENSOR_COLLECTOR_H
#define __SENSOR_COLLECTOR_H

#include "stm32l0xx_hal.h"

// 传感器数据结构
typedef struct {
    // MPU6050
    float accel[3];   // 加速度 XYZ (g)
    float gyro[3];    // 角速度 XYZ (dps)
    float temp;       // 温度 (°C)
    
    // MAX30102
    uint32_t heart_rate;  // 心率 (bpm)
    uint8_t spo2;         // 血氧饱和度 (%)
    uint32_t red;         // 红光值
    uint32_t ir;          // 红外值
    
    // ATH21
    float temperature;    // 温度 (°C)
    float humidity;       // 湿度 (%)
    
    // PCF8563
    uint8_t hour;         // 时
    uint8_t minute;       // 分
    uint8_t second;       // 秒
    
    // CW2015CHBD
    uint8_t battery_level;  // 电量 (%)
    uint16_t voltage;      // 电压 (mV)
    
    // LSM303DLHC
    float mag[3];         // 磁力 XYZ (uT)
    float accel_lsm[3];   // 加速度 XYZ (g)
} SensorData_t;

// 数据采集状态
typedef enum {
    COLLECT_IDLE = 0,      // 空闲
    COLLECT_MPU6050,       // 采集MPU6050
    COLLECT_MAX30102,      // 采集MAX30102
    COLLECT_ATH21,         // 采集ATH21
    COLLECT_PCF8563,       // 采集PCF8563
    COLLECT_CW2015,        // 采集CW2015
    COLLECT_LSM303,        // 采集LSM303
    COLLECT_COMPLETE       // 采集完成
} CollectState_t;

// 函数声明
void SENSOR_COLLECT_Init(void);
uint8_t SENSOR_COLLECT_Start(void);
uint8_t SENSOR_COLLECT_Process(void);
SensorData_t* SENSOR_COLLECT_GetData(void);
uint8_t SENSOR_COLLECT_IsReady(void);

#endif