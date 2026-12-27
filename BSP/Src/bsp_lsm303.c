#include "bsp_lsm303.h"

// 硬件未到：返回 HAL_ERROR，初始化表会打印 FAIL（预期现象）
// 模块焊接后替换为真实的 I2C ID 校验 + 配置寄存器写入
HAL_StatusTypeDef LSM303_Init(void)
{
    return HAL_ERROR;
}
