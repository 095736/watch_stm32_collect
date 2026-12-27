#include "bsp_sht.h"

/**
 * @brief  SHT I2C写寄存器（带互斥锁）
 */
HAL_StatusTypeDef SHT_WriteReg(uint8_t reg, uint8_t *pBuf, uint16_t len)
{
    HAL_StatusTypeDef ret = HAL_ERROR;
    if(pBuf == NULL || len == 0)
    {
        return HAL_ERROR;
    }

    I2C_Mutex_Lock(&i2c1_mutex);

    ret = HAL_I2C_Mem_Write(&hi2c1,
                            (uint16_t)(SHT_DEV_ADDR << 1),
                            reg,
                            I2C_MEMADD_SIZE_8BIT,
                            pBuf,
                            len,
                            50);

    I2C_Mutex_Unlock(&i2c1_mutex);
    return ret;
}

/**
 * @brief  SHT I2C读寄存器（带互斥锁）
 */
HAL_StatusTypeDef SHT_ReadReg(uint8_t reg, uint8_t *pBuf, uint16_t len)
{
    HAL_StatusTypeDef ret = HAL_ERROR;
    if(pBuf == NULL || len == 0)
    {
        return HAL_ERROR;
    }

    I2C_Mutex_Lock(&i2c1_mutex);

    ret = HAL_I2C_Mem_Read(&hi2c1,
                            (uint16_t)(SHT_DEV_ADDR << 1),
                            reg,
                            I2C_MEMADD_SIZE_8BIT,
                            pBuf,
                            len,
                            50);

    I2C_Mutex_Unlock(&i2c1_mutex);
    return ret;
}

/**
 * @brief  SHT设备初始化
 */
HAL_StatusTypeDef SHT_Init(void)
{
    uint8_t cmd = 0x00;
    // 软件复位
    if(SHT_WriteReg(0x30, &cmd, 1) != HAL_OK)
    {
        return HAL_ERROR;
    }
    HAL_Delay(15);

    return HAL_OK;
}

/**
 * @brief  读取温湿度 转换物理值
 */
HAL_StatusTypeDef SHT_GetData(SHT_DataTypeDef *pSht)
{
    uint8_t buf[6] = {0};
    uint16_t rawTemp, rawHumi;

    if(pSht == NULL)
    {
        return HAL_ERROR;
    }

    // 单次测量命令 0x24 0x00
    uint8_t cmdBuf[2] = {0x24, 0x00};
    SHT_WriteReg(0x00, cmdBuf, 2);
    HAL_Delay(20);

    // 读取6字节数据
    if(SHT_ReadReg(0x00, buf, 6) != HAL_OK)
    {
        return HAL_ERROR;
    }

    rawTemp = (uint16_t)((buf[0] << 8) | buf[1]);
    rawHumi = (uint16_t)((buf[3] << 8) | buf[4]);

    // SHT30 标准换算公式
    pSht->temp = -45.0f + 175.0f * (rawTemp / 65535.0f);
    pSht->humi = 100.0f * (rawHumi / 65535.0f);

    return HAL_OK;
}