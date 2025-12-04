#ifndef CLOCK_CONFIG
#define CLOCK_CONFIG
#include "stm32f10x.h"
void tim2_init(void);
void delay_us(uint16_t);
void delay_ms(uint16_t);
#endif

