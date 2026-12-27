#ifndef __TASK_SCHED_H
#define __TASK_SCHED_H

#include <stdint.h>
#include <stdbool.h>

// 最大任务数，内存小就设4/6都行
#define SYS_TASK_MAX_NUM     6

// 任务函数原型
typedef void (*SYS_TASK_FUNC)(void);

// 任务结构体
typedef struct
{
    SYS_TASK_FUNC task_func;
    uint32_t      run_period;  // 执行周期 ms
    uint32_t      last_tick;   // 上次运行时间
    bool          enable;      // 任务是否使能
} SYS_TASK_T;

// 调度器初始化
void Sys_Task_Init(void);

// 创建并注册任务
void Sys_Task_Create(SYS_TASK_FUNC func, uint32_t period_ms);

// 开启/关闭某个任务
void Sys_Task_Set_Enable(SYS_TASK_FUNC func, bool en);

// 调度器主循环，放 while(1)
void Sys_Task_Run(void);

// 1ms 时基累加，放定时器/SysTick 1ms中断
void Sys_Task_Tick_Inc(void);

#endif