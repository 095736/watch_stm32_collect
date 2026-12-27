#include "bsp_led.h"


#define DIN_H() HAL_GPIO_WritePin(GPIOB,GPIO_PIN_3,GPIO_PIN_SET)
#define DIN_L() HAL_GPIO_WritePin(GPIOB,GPIO_PIN_3,GPIO_PIN_RESET)

void SendBit(uint8_t bit)
{
    if(bit)
    {
        DIN_H();
        __NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
        DIN_L();
        __NOP();__NOP();__NOP();
    }
    else
    {
        DIN_H();
        __NOP();__NOP();__NOP();
        DIN_L();
        __NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
    }
}

void SendByte(uint8_t dat)
{
    uint8_t i;
    for(i = 0; i < 8; i++)
    {
        SendBit(dat & 0x80);
        dat <<= 1;
    }
}

void WS_Set(uint8_t R,uint8_t G,uint8_t B)
{
    SendByte(G);
    SendByte(R);
    SendByte(B);
    HAL_Delay(1);
}

void WS_Close(void)
{
    WS_Set(0,0,0);
}