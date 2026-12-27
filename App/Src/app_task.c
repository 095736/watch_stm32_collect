#include "app_task.h"
#include "task_sched.h"
#include "app_sensor.h"
#include <stdio.h>

// 0=纯串口心跳  1=传感器初始化表 + 1s调试行 + 1s UART帧发ESP32
#define TEST_MODE  1

#if TEST_MODE == 0
static void App_Uart_Test(void)
{
    static uint32_t seq = 0;
    seq++;
    printf("[UART] hello #%lu  tick=%lu ms\r\n",
           (unsigned long)seq, (unsigned long)HAL_GetTick());
}
#endif

void App_System_Init(void)
{
    Sys_Task_Init();

#if TEST_MODE == 0
    I2C_Mutex_Init(&i2c1_mutex);
    printf("[UART] test start, 115200-8-N-1\r\n");
    Sys_Task_Create(App_Uart_Test, 1000);
#else
    // 表驱动统一初始化（含硬件未到的占位模块）
    Sensor_AllInit();
    // 20ms（50Hz）：PPG 需要 50Hz 连续采样才能在 ESP32 端算心率/血氧。
    // 二进制帧（MPU/RTC/电量）也随之 50Hz，慢变字段重复无害。
    Sys_Task_Create(Sensor_ReportTask, 20);
#endif
}
