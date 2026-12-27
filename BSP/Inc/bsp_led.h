#ifndef __BSP_LED_H__
#define __BSP_LED_H__
#include "stm32l0xx_hal.h"
void SendBit(uint8_t bit);
void SendByte(uint8_t dat);
void WS_Set(uint8_t R,uint8_t G,uint8_t B);
void WS_Close(void);


#endif