#ifndef __uart__h
#define __uart__h
#include "stm32f10x.h"                  // Device header
void USART1_Init(void);
void USART1_SendString(char *str);
void USART1_SendHex(uint8_t num);


#endif
