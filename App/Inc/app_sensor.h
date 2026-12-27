#ifndef __APP_SENSOR_H
#define __APP_SENSOR_H

#include "sys.h"
#include <stdint.h>

// 统一传感器初始化：遍历初始化表逐个 Init 并打印 [INIT] name OK/FAIL
// 硬件未到的模块（optional=1）FAIL 属预期，不影响系统启动
void Sensor_AllInit(void);

// 周期上报任务：读 MPU6050/RTC/MAX → 打印一行调试 → 打包 SensorData_T
// 经 UART_DMA_Send 发给 ESP32（1s 周期，由 task_sched 调度）
void Sensor_ReportTask(void);

// 已发送帧计数（调试用）
uint32_t Sensor_GetTxSeq(void);

#endif
