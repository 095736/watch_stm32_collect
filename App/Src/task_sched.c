#include "task_sched.h"
#include "stddef.h"
static volatile uint32_t sys_tick_ms = 0;
static SYS_TASK_T sys_task_list[SYS_TASK_MAX_NUM] = {0};

void Sys_Task_Init(void)
{
    sys_tick_ms = 0;
    for(uint8_t i = 0; i < SYS_TASK_MAX_NUM; i++)
    {
        sys_task_list[i].task_func  = NULL;
        sys_task_list[i].run_period = 0;
        sys_task_list[i].last_tick  = 0;
        sys_task_list[i].enable     = false;
    }
}

// 1ms 中断里调用
void Sys_Task_Tick_Inc(void)
{
    sys_tick_ms++;
}

// 创建任务：传入函数 + 周期ms
void Sys_Task_Create(SYS_TASK_FUNC func, uint32_t period_ms)
{
    for(uint8_t i = 0; i < SYS_TASK_MAX_NUM; i++)
    {
        if(sys_task_list[i].task_func == NULL)
        {
            sys_task_list[i].task_func  = func;
            sys_task_list[i].run_period = period_ms;
            sys_task_list[i].last_tick  = sys_tick_ms;
            sys_task_list[i].enable     = true;
            break;
        }
    }
}

// 启停任务
void Sys_Task_Set_Enable(SYS_TASK_FUNC func, bool en)
{
    for(uint8_t i = 0; i < SYS_TASK_MAX_NUM; i++)
    {
        if(sys_task_list[i].task_func == func)
        {
            sys_task_list[i].enable = en;
            break;
        }
    }
}

// 调度主函数，死循环一直跑
void Sys_Task_Run(void)
{
    uint32_t now = sys_tick_ms;

    for(uint8_t i = 0; i < SYS_TASK_MAX_NUM; i++)
    {
        if(sys_task_list[i].task_func == NULL || !sys_task_list[i].enable)
            continue;

        if(now - sys_task_list[i].last_tick >= sys_task_list[i].run_period)
        {
            sys_task_list[i].last_tick = now;
            sys_task_list[i].task_func();
        }
    }
}