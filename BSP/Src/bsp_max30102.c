#include "bsp_max30102.h"

// 写寄存器 - 和MPU6050完全一样的写法
HAL_StatusTypeDef MAX30102_WriteReg(uint8_t reg, uint8_t dat)
{
    HAL_StatusTypeDef ret;

    I2C_Mutex_Lock(&i2c1_mutex);

    ret = HAL_I2C_Mem_Write(&hi2c1,
                            (MAX30102_DEV_ADDR << 1),  // 地址左移1位
                            reg,
                            I2C_MEMADD_SIZE_8BIT,
                            &dat,
                            1,
                            50);

    I2C_Mutex_Unlock(&i2c1_mutex);
    return ret;
}

// 读寄存器 - 和MPU6050完全一样的写法
HAL_StatusTypeDef MAX30102_ReadReg(uint8_t reg, uint8_t *buf, uint16_t len)
{
    HAL_StatusTypeDef ret;
    if(buf == NULL) return HAL_ERROR;

    I2C_Mutex_Lock(&i2c1_mutex);

    ret = HAL_I2C_Mem_Read(&hi2c1,
                           (MAX30102_DEV_ADDR << 1),  // 地址左移1位
                           reg,
                           I2C_MEMADD_SIZE_8BIT,
                           buf,
                           len,
                           50);

    I2C_Mutex_Unlock(&i2c1_mutex);
    return ret;
}

// 初始化（恢复到原始版本 —— 之前能正常采集到信号的代码）
//
// ⚠️ 这里曾被我按"记忆中的 datasheet 地址"重写过一次，结果把
//    0x07 当成 MODE_CONFIG、0x09/0x0A 当成 LED_PA，实际 MAX30102 的
//    映射完全不同，导致 LED 电流寄存器根本没被写到 → 红灯不亮、
//    dc_i 读出 1.4亿~16亿的垃圾值、dc_r 只剩几百。
//    未拿到 datasheet 原文确认前，不要再凭记忆改这里的地址。
HAL_StatusTypeDef MAX30102_Init(void)
{
    // 1. 复位
    if(MAX30102_WriteReg(0x09, 0x40) != HAL_OK)  // 复位
        return HAL_ERROR;

    HAL_Delay(20);

    // 2. 清空FIFO指针
    MAX30102_WriteReg(0x02, 0x00);  // FIFO_WR_PTR
    MAX30102_WriteReg(0x04, 0x00);  // FIFO_RD_PTR
    MAX30102_WriteReg(0x03, 0x00);  // OVF_COUNTER

    // 3. 配置模式：心率模式
    MAX30102_WriteReg(0x09, 0x02);
    // 4. 配置SPO2
    MAX30102_WriteReg(0x0A, 0x1F);
    // 5. 配置LED电流
    MAX30102_WriteReg(0x0C, 0x2F);

    HAL_Delay(10);

    return HAL_OK;
}

// 采集原始数据 - 和MPU6050完全一样的结构
HAL_StatusTypeDef MAX30102_GetSample(MAX30102_Data_t *max)
{
    uint8_t buf[6] = {0};
    
    if(max == NULL) return HAL_ERROR;
    
    // 从FIFO读取6个字节（红光3字节 + 红外3字节）
    if(MAX30102_ReadReg(0x05, buf, 6) != HAL_OK)
        return HAL_ERROR;
    
    // 解析红光数据（3字节 -> 24位）
    max->red = ((uint32_t)buf[0] << 16) | 
               ((uint32_t)buf[1] << 8)  | 
               (uint32_t)buf[2];
    
    // 解析红外数据（3字节 -> 24位）
    max->ir  = ((uint32_t)buf[3] << 16) |
               ((uint32_t)buf[4] << 8)  |
               (uint32_t)buf[5];

    // 备注：MAX30102 的 FIFO 数据是 18bit 左对齐在 24bit 里，
    // 严格做法要右移 6 位才是真实 ADC 值。当前 ESP32 端只用
    // DC/AC 比值算 SpO2，绝对量纲不影响结果，故暂不移位——
    // 但 PPG_MIN_DC 这类绝对阈值必须按"未移位"的量纲标定。
    // 一旦改为 >>6，ESP32 侧阈值要同步缩小 64 倍。
    return HAL_OK;
}