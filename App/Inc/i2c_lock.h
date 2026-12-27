/**
 * @file    i2c_lock.h
 * @brief   I2C 总线互斥锁（裸机通用版，Keil MDK 兼容）
 * @author  Your Name
 * @note    防止多上下文抢占同一I2C总线导致通信错误
 */

#ifndef __I2C_LOCK_H
#define __I2C_LOCK_H

#include "stm32l0xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief I2C互斥锁结构体
 */
typedef struct
{
    volatile uint8_t flag;    // 0: 空闲  1: 已占用
} i2c_mutex_t;

/**
 * @brief  初始化互斥锁
 * @param  mutex: 互斥锁句柄
 * @retval None
 */
void I2C_Mutex_Init(i2c_mutex_t *mutex);

/**
 * @brief  上锁（阻塞模式，直到获取到锁）
 * @param  mutex: 互斥锁句柄
 * @retval None
 */
void I2C_Mutex_Lock(i2c_mutex_t *mutex);

/**
 * @brief  尝试上锁（非阻塞模式）
 * @param  mutex: 互斥锁句柄
 * @retval 1: 上锁成功  0: 上锁失败（锁被占用）
 */
uint8_t I2C_Mutex_TryLock(i2c_mutex_t *mutex);

/**
 * @brief  解锁
 * @param  mutex: 互斥锁句柄
 * @retval None
 */
void I2C_Mutex_Unlock(i2c_mutex_t *mutex);

#ifdef __cplusplus
}
#endif

#endif /* __I2C_LOCK_H */