#ifndef __DBUF_FIFO_H
#define __DBUF_FIFO_H

#include "stm32l0xx_hal.h"

// ###########################################################################
// 自定义一帧数据结构体，所有传感器数据全部放这里，自己增删即可
// ###########################################################################
typedef struct
{
    // 可自由添加：MPU6050、SHT、PCF8563、编码器、MAX30102 等
    float   f_data1;
    float   f_data2;

    int16_t i_data1;
    int16_t i_data2;

    uint8_t u_data1;
    uint8_t u_data2;

} Sensor_Frame_t;

// 缓冲区状态
typedef enum
{
    BUF_EMPTY    = 0U,
    BUF_WRITING  = 1U,
    BUF_FULL     = 2U
} Buf_Status_t;

// 双缓冲 FIFO 配置
#define DBUF_FRAME_MAX     32U    // 单个缓冲最大帧数

// 双缓冲FIFO 主结构体
typedef struct
{
    // 两块独立缓冲区
    Sensor_Frame_t BufA[DBUF_FRAME_MAX];
    Sensor_Frame_t BufB[DBUF_FRAME_MAX];

    uint16_t       Wr_Index;    // 当前写入位置
    uint8_t        Wr_Sel;      // 0=写A  1=写B

    Buf_Status_t   Sta_A;
    Buf_Status_t   Sta_B;

} DBuf_FIFO_t;

// #################### 对外标准接口 ####################
// 初始化双缓冲FIFO
void DBuf_FIFO_Init(DBuf_FIFO_t *h_dbuf);

// 【采集侧接口】压入一帧传感器数据
// 放在定时器/传感器采集任务中调用
uint8_t DBuf_FIFO_Push(DBuf_FIFO_t *h_dbuf, Sensor_Frame_t *in_frame);

// 【业务侧接口】获取已满、可直接处理的缓冲区指针
// 主循环调用
Sensor_Frame_t* DBuf_FIFO_GetFullBuf(DBuf_FIFO_t *h_dbuf);

// 【业务侧接口】处理完成，释放缓冲区
void DBuf_FIFO_ReleaseBuf(DBuf_FIFO_t *h_dbuf, Sensor_Frame_t *p_buf);

#endif