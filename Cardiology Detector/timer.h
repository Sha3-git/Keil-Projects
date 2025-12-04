#ifndef __timer__h
#define __timer__h
#include "stm32f10x.h"
void SysTick_Init(void);
void delay_ms(uint32_t ms);
void delay_us(uint32_t us);
void tim2_init(void);
void GPIO_Config(void);

#endif