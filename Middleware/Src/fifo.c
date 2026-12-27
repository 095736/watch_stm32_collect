#include "fifo.h"

/**
 * @brief  双缓冲FIFO 初始化
 * @param  h_dbuf: 双缓冲FIFO句柄
 */
void DBuf_FIFO_Init(DBuf_FIFO_t *h_dbuf)
{
    if(h_dbuf == NULL)
    {
        return;
    }

    h_dbuf->Wr_Index = 0U;
    h_dbuf->Wr_Sel   = 0U;

    h_dbuf->Sta_A    = BUF_EMPTY;
    h_dbuf->Sta_B    = BUF_EMPTY;
}

/**
 * @brief  写入一帧数据到双缓冲FIFO
 * @param  h_dbuf: 句柄
 * @param  in_frame: 待写入数据结构体指针
 * @retval 0:成功  1:参数错误
 */
uint8_t DBuf_FIFO_Push(DBuf_FIFO_t *h_dbuf, Sensor_Frame_t *in_frame)
{
    Sensor_Frame_t *p_wr_buf = NULL;

    if(h_dbuf == NULL || in_frame == NULL)
    {
        return 1U;
    }

    // 选择当前写入缓冲区
    if(0U == h_dbuf->Wr_Sel)
    {
        p_wr_buf = h_dbuf->BufA;
        h_dbuf->Sta_A = BUF_WRITING;
    }
    else
    {
        p_wr_buf = h_dbuf->BufB;
        h_dbuf->Sta_B = BUF_WRITING;
    }

    // 存入一帧数据
    p_wr_buf[h_dbuf->Wr_Index] = *in_frame;
    h_dbuf->Wr_Index++;

    // 当前缓冲写满：标记满、切换缓冲
    if(h_dbuf->Wr_Index >= DBUF_FRAME_MAX)
    {
        if(0U == h_dbuf->Wr_Sel)
        {
            h_dbuf->Sta_A = BUF_FULL;
        }
        else
        {
            h_dbuf->Sta_B = BUF_FULL;
        }

        h_dbuf->Wr_Sel ^= 1U;
        h_dbuf->Wr_Index = 0U;
    }

    return 0U;
}

/**
 * @brief  获取已满待处理缓冲区
 * @retval 就绪缓冲地址 / 无数据返回NULL
 */
Sensor_Frame_t* DBuf_FIFO_GetFullBuf(DBuf_FIFO_t *h_dbuf)
{
    if(h_dbuf == NULL)
    {
        return NULL;
    }

    if(h_dbuf->Sta_A == BUF_FULL)
    {
        return h_dbuf->BufA;
    }
    if(h_dbuf->Sta_B == BUF_FULL)
    {
        return h_dbuf->BufB;
    }

    return NULL;
}

/**
 * @brief  释放已处理完成的缓冲区
 * @param  p_buf: 待释放缓冲区指针
 */
void DBuf_FIFO_ReleaseBuf(DBuf_FIFO_t *h_dbuf, Sensor_Frame_t *p_buf)
{
    if(h_dbuf == NULL || p_buf == NULL)
    {
        return;
    }

    if(p_buf == h_dbuf->BufA)
    {
        h_dbuf->Sta_A = BUF_EMPTY;
    }
    else if(p_buf == h_dbuf->BufB)
    {
        h_dbuf->Sta_B = BUF_EMPTY;
    }
}