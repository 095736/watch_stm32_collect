#include "hard_interrupt.h"
#include "sys.h"
// 硬件中断标志
uint8_t cw2015_data_ready=0;
uint8_t max30105_data_ready=0;
uint8_t lsm303_int2_data_ready=0;
uint8_t lsm303_int1_data_ready=0;
uint8_t mpu6050_data_ready=0;
// MPU6050中断计数
uint8_t mpu6050_int_count=0; 
//MPU6050状态变量
uint8_t mpu6050_work_mode;



void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    //CW2015
    if (GPIO_Pin == GPIO_PIN_1) {
        cw2015_data_ready = 1;

    } 
		//MAX30105
    else if (GPIO_Pin == GPIO_PIN_5) {
        max30105_data_ready = 1;
    } 
		//LSM303_INT2
    else if (GPIO_Pin == GPIO_PIN_6) {
        lsm303_int2_data_ready = 1;
    } 
		//LSM303_INT1
    else if (GPIO_Pin == GPIO_PIN_7) {
        lsm303_int1_data_ready = 1;
    } 
		//MPU6050
    else if (GPIO_Pin == GPIO_PIN_8) {
        mpu6050_data_ready = 1; 

        mpu6050_int_count++; // 增加MPU6050中断计数
    } 
} 
   


