#ifndef __HARD_INTERRUPT_H__
#define __HARD_INTERRUPT_H__
#include "sys.h"

extern uint8_t mpu6050_work_mode; // MPU6050工作模式
extern uint8_t mpu6050_int_count; // MPU6050中断计数
#define MODE_FAST 1
#define MODE_NORMAL 2
#define MODE_SLOW 3
#endif