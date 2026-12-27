#ifndef __SOFTWARE_INTERRUPT_H__
#define __SOFTWARE_INTERRUPT_H__
#include "sys.h"


extern uint8_t aht21_data_ready; // AHT21数据就绪标志

extern uint8_t uart_data_ready; // UART数据就绪标志
void state_change(void);
void three_level_power_switch(void);
#endif