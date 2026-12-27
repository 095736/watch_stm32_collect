#include "sys.h"
#include <stdio.h>
#include <stdarg.h>



#include <string.h>

#define FRAME_HEAD1 0xAA
#define FRAME_HEAD2 0x55
#define FRAME_TAIL1 0x0D
#define FRAME_TAIL2 0x0A
#define TX_BUF_LEN 32



static uint8_t tx_buf[TX_BUF_LEN];// 发送缓冲区
static volatile uint8_t dma_busy = 0;// DMA是否繁忙
extern UART_HandleTypeDef UART_HANDLE;// UART句柄，需在其他文件定义并初始化

void Serial_SendByte(uint8_t Byte)
{
	  HAL_UART_Transmit(&huart2, &Byte, 1, 1000);
	while (__HAL_UART_GET_FLAG(&huart2, UART_FLAG_TXE) == RESET);
}

void Serial_SendArray(uint8_t *Array, uint16_t Length)
{
	uint16_t i;
	for (i = 0; i < Length; i ++)
	{
		Serial_SendByte(Array[i]);
	}
}

void Serial_SendString(char *String)
{
	uint8_t i;
	for (i = 0; String[i] != '\0'; i ++)
	{
		Serial_SendByte(String[i]);
	}
}

uint32_t Serial_Pow(uint32_t X, uint32_t Y)
{
	uint32_t Result = 1;
	while (Y --)
	{
		Result *= X;
	}
	return Result;
}

void Serial_SendNumber(uint32_t Number, uint8_t Length)
{
	uint8_t i;
	for (i = 0; i < Length; i ++)
	{
		Serial_SendByte(Number / Serial_Pow(10, Length - i - 1) % 10 + '0');
	}
}

int fputc(int ch, FILE *f)
{
	Serial_SendByte(ch);
	return ch;
}


void Send_Test_Data(void)
{
    uint8_t test_packet[] = {0xAA, 0xBB, 33, 44, 0xCC, 0xDD};
    HAL_UART_Transmit(&huart2, test_packet, sizeof(test_packet), 100);
}




void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
    if(huart == &UART_HANDLE) dma_busy = 0;
}

void UART_DMA_Send(SensorData_T *data)
{
    // 帧格式与 ESP32 端 uart_get_sensor_data() 严格对齐（FRAME_TOTAL_LEN=32）：
    // [0]=AA [1]=55 [2..27]=SensorData_T(26B) [28..29]=保留0 [30]=0D [31]=0A
    while(dma_busy);

    tx_buf[0] = FRAME_HEAD1;
    tx_buf[1] = FRAME_HEAD2;

    memcpy(tx_buf + 2, data, sizeof(SensorData_T));  // 26B → [2..27]

    tx_buf[28] = 0x00;   // 保留（ESP32 memcpy 只取26字节，跳过这两字节）
    tx_buf[29] = 0x00;
    tx_buf[30] = FRAME_TAIL1;  // ESP32 校验 [30]==0x0D
    tx_buf[31] = FRAME_TAIL2;  // ESP32 校验 [31]==0x0A

    dma_busy = 1;
    HAL_UART_Transmit_DMA(&UART_HANDLE, tx_buf, TX_BUF_LEN);  // 固定 32 字节
}


void receive_esp32_data()
{












}
	
	
	


