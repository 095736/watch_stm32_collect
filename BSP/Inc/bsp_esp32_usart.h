#ifndef __BSP_ESP32_USART_H
#define __BSP_ESP32_USART_H


void Send_Test_Data(void);


#include <stdint.h>
#include "sys.h"
// Ψһ������
#define UART_HANDLE huart2

// ���������ݽṹ�壨�Ժ�Ӵ�����ֻ������ӿڲ��䣩
typedef struct {
    // MAX30102
    uint8_t heart_rate;
    uint8_t spo2;
    
    // MPU6050
    int16_t accel[3];  // ax, ay, az
    int16_t gyro[3];   // gx, gy, gz
    
    // PCF8563
    uint8_t datetime[6];  // ��,��,��,ʱ,��,��
    
    // SHT
    int16_t temp;
    int16_t humi;
    
    // LSM303
    uint16_t battery;
} SensorData_T;

// ����Ψһ�ӿڣ���һ��ָ��㶨��������
void UART_DMA_Send(SensorData_T *data);
void receive_esp32_data();


#endif
