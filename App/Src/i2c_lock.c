
#include "i2c_lock.h"


void I2C_Mutex_Init(i2c_mutex_t *mutex)
{
    if (mutex == NULL)
    {
        return;
    }
    mutex->flag = 0;
}


void I2C_Mutex_Lock(i2c_mutex_t *mutex)
{
    if (mutex == NULL)
    {
        return;
    }

    while (1)
    {
       
        __disable_irq();

        if (mutex->flag == 0)
        {
            mutex->flag = 1;
            __enable_irq(); 
            break;
        }

        __enable_irq(); 
      
        __NOP();
        __NOP();
    }
}


uint8_t I2C_Mutex_TryLock(i2c_mutex_t *mutex)
{
    uint8_t result = 0;

    if (mutex == NULL)
    {
        return 0;
    }

    __disable_irq();

    if (mutex->flag == 0)
    {
        mutex->flag = 1;
        result = 1;
    }

    __enable_irq();
    return result;
}


void I2C_Mutex_Unlock(i2c_mutex_t *mutex)
{
    if (mutex == NULL)
    {
        return;
    }

    __disable_irq();
    mutex->flag = 0;
    __enable_irq();
}