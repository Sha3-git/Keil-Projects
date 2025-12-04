#ifndef PORT_CONFIG_H
#define PORT_CONFIG_H
#include <stdint.h>
void RCC_EnableGPIO();
void GPIOA_CONFIG();
void GPIOB_CONFIG();
void GPIOC_CONFIG();
void SysTick_Init(uint32_t reload_value);
uint32_t Get_SysTick_Seed();
#endif