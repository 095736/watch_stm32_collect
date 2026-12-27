#include "sys.h"
uint8_t aht21_data_ready=0; // AHT21数据就绪标志
uint8_t uart_data_ready=0; // UART数据就绪标志
uint8_t mode_count=0; // 模式切换计数
uint8_t zero_count=0;




void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM21) //温湿度传感器中断
    {


      
        aht21_data_ready = 1; // 设置AHT21数据就绪标志  
  
    }
    if (htim->Instance == TIM22) //UART中断
    {


     uart_data_ready = 1; // 设置UART数据就绪标志  

     
 

    }
    if (htim->Instance == TIM2)//模式切换中断
    {

        uint8_t cnt=mpu6050_int_count;
        if(cnt>=5) {
            mpu6050_work_mode = MODE_FAST;
            cnt=0;
        }
        else if(cnt==0)
        {

            if(zero_count>=60)
            {

                mpu6050_work_mode = MODE_SLOW;
            }
            else
            {

                mpu6050_work_mode = MODE_NORMAL;
              

            }

        }
        else
        {
            mpu6050_work_mode = MODE_NORMAL;
            zero_count=0;
        }

    } 
    mpu6050_int_count=0;
}



void state_change(void)
{
    // 处理AHT21数据（采集数据）
   if(aht21_data_ready) {


    aht21_data_ready = 0;


   }


    // 处理UART数据,发送到ESP32-S3(发送数据)
   if(uart_data_ready) {


    
    uart_data_ready = 0;
  
   }

    
}

void three_level_power_switch(void)
{
    switch(mpu6050_work_mode)
    {
        case MODE_FAST:
            // 快速模式下的处理
            state_change();



            break;
        case MODE_NORMAL:
            // 正常模式下的处理
            state_change();
            break;
        case MODE_SLOW:



            HAL_TIM_Base_Stop(&htim21); // 停止模式切换定时器
            HAL_TIM_Base_Start(&htim22); // 启动UART定时器
            // 慢速模式下的处理
            state_change();
            break;
        default:
            // 默认处理
            break;

    }
}