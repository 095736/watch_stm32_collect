#include "bsp_pcf8563.h"

static uint8_t BCD_To_Dec(uint8_t val)
{
    return (val >> 4) * 10 + (val & 0x0F);
}

static uint8_t Dec_To_BCD(uint8_t val)
{
    return ((val / 10) << 4) | (val % 10);
}

HAL_StatusTypeDef PCF8563_WriteReg(uint8_t reg,uint8_t dat)
{
    HAL_StatusTypeDef ret;
    I2C_Mutex_Lock(&i2c1_mutex);

    ret = HAL_I2C_Mem_Write(&hi2c1,
                            PCF8563_DEV_ADDR,
                            reg,
                            I2C_MEMADD_SIZE_8BIT,
                            &dat,
                            1,
                            50);

    I2C_Mutex_Unlock(&i2c1_mutex);
    return ret;
}

HAL_StatusTypeDef PCF8563_ReadReg(uint8_t reg,uint8_t *buf,uint16_t len)
{
    HAL_StatusTypeDef ret;
    if(buf == NULL) return HAL_ERROR;

    I2C_Mutex_Lock(&i2c1_mutex);
    ret = HAL_I2C_Mem_Read(&hi2c1,
                            PCF8563_DEV_ADDR,
                            reg,
                            I2C_MEMADD_SIZE_8BIT,
                            buf,
                            len,
                            50);
    I2C_Mutex_Unlock(&i2c1_mutex);
    return ret;
}

HAL_StatusTypeDef PCF8563_Init(void)
{
    // 关闭时钟输出、关闭报警、正常模式
    if(PCF8563_WriteReg(0x00, 0x00) != HAL_OK)
        return HAL_ERROR;

    if(PCF8563_WriteReg(0x01, 0x00) != HAL_OK)
        return HAL_ERROR;

    return HAL_OK;
}

HAL_StatusTypeDef PCF8563_SetTime(PCF8563_TimeTypeDef *time)
{
    uint8_t buf[7];
    if(time == NULL) return HAL_ERROR;

    buf[0] = Dec_To_BCD(time->sec)  & 0x7F;
    buf[1] = Dec_To_BCD(time->min);
    buf[2] = Dec_To_BCD(time->hour);
    buf[3] = Dec_To_BCD(time->day);
    buf[4] = Dec_To_BCD(time->week);
    buf[5] = Dec_To_BCD(time->month);
    buf[6] = Dec_To_BCD(time->year);

    I2C_Mutex_Lock(&i2c1_mutex);
    HAL_I2C_Mem_Write(&hi2c1,PCF8563_DEV_ADDR,0x02,I2C_MEMADD_SIZE_8BIT,buf,7,50);
    I2C_Mutex_Unlock(&i2c1_mutex);

    return HAL_OK;
}

HAL_StatusTypeDef PCF8563_ReadTime(PCF8563_TimeTypeDef *time)
{
    uint8_t buf[7];
    if(time == NULL) return HAL_ERROR;

    I2C_Mutex_Lock(&i2c1_mutex);
    HAL_I2C_Mem_Read(&hi2c1,PCF8563_DEV_ADDR,0x02,I2C_MEMADD_SIZE_8BIT,buf,7,50);
    I2C_Mutex_Unlock(&i2c1_mutex);

    time->sec   = BCD_To_Dec(buf[0] & 0x7F);
    time->min   = BCD_To_Dec(buf[1]);
    time->hour  = BCD_To_Dec(buf[2]);
    time->day   = BCD_To_Dec(buf[3]);
    time->week  = BCD_To_Dec(buf[4]);
    time->month = BCD_To_Dec(buf[5] & 0x1F);
    time->year  = BCD_To_Dec(buf[6]);

    return HAL_OK;
}