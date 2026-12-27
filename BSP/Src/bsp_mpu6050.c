#include "bsp_mpu6050.h"

// 写寄存器 只调用全局硬件I2C，不初始化任何IO
HAL_StatusTypeDef MPU6050_WriteReg(uint8_t reg, uint8_t dat)
{
    HAL_StatusTypeDef ret;

    I2C_Mutex_Lock(&i2c1_mutex);

    ret = HAL_I2C_Mem_Write(&hi2c1,
                            (MPU6050_DEV_ADDR << 1),
                            reg,
                            I2C_MEMADD_SIZE_8BIT,
                            &dat,
                            1,
                            50);

    I2C_Mutex_Unlock(&i2c1_mutex);
    return ret;
}

// 读寄存器
HAL_StatusTypeDef MPU6050_ReadReg(uint8_t reg, uint8_t *buf, uint16_t len)
{
    HAL_StatusTypeDef ret;
    if(buf == NULL) return HAL_ERROR;

    I2C_Mutex_Lock(&i2c1_mutex);

    ret = HAL_I2C_Mem_Read(&hi2c1,
                           (MPU6050_DEV_ADDR << 1),
                           reg,
                           I2C_MEMADD_SIZE_8BIT,
                           buf,
                           len,
                           50);

    I2C_Mutex_Unlock(&i2c1_mutex);
    return ret;
}

// MPU设备层初始化：只写寄存器，不管硬件
HAL_StatusTypeDef MPU6050_Init(void)
{
    // 唤醒
    if(MPU6050_WriteReg(0x6B, 0x00) != HAL_OK)
        return HAL_ERROR;

    HAL_Delay(5);
    // 加速度量程 ±2g
    MPU6050_WriteReg(0x1C, 0x00);
    // 陀螺仪 ±250°/s
    MPU6050_WriteReg(0x1B, 0x00);

    return HAL_OK;
}

// 采集原始数据
HAL_StatusTypeDef MPU6050_GetSample(MPU6050_Data_t *mpu)
{
    uint8_t buf[14] = {0};
    int16_t rawAx,rawAy,rawAz;
    int16_t rawGx,rawGy,rawGz;

    if(mpu == NULL) return HAL_ERROR;

    if(MPU6050_ReadReg(0x3B, buf, 14) != HAL_OK)
        return HAL_ERROR;

    rawAx = (int16_t)(buf[0] << 8 | buf[1]);
    rawAy = (int16_t)(buf[2] << 8 | buf[3]);
    rawAz = (int16_t)(buf[4] << 8 | buf[5]);

    rawGx = (int16_t)(buf[8] << 8 | buf[9]);
    rawGy = (int16_t)(buf[10] << 8 | buf[11]);
    rawGz = (int16_t)(buf[12] << 8 | buf[13]);

    mpu->ax = (float)rawAx / 16384.0f;
    mpu->ay = (float)rawAy / 16384.0f;
    mpu->az = (float)rawAz / 16384.0f;

    mpu->gx = (float)rawGx / 131.0f;
    mpu->gy = (float)rawGy / 131.0f;
    mpu->gz = (float)rawGz / 131.0f;

    return HAL_OK;
}




void MPU6050_ExtiHandler(void)
{
    if(__HAL_GPIO_EXTI_GET_IT(GPIO_PIN_4))
    {

        uint8_t int_status = 0;

        __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_4);
    }
}




