#ifndef PORT_CONFIG
#define PORT_CONFIG
#include "stm32f10x.h"
#include <stdbool.h>
void GPIOA_CONFIG();
void GPIOB_CONFIG();
void PATTERN_DELAY();
void RCC_ENABLE();
bool DEBOUNCE_BUTTON(GPIO_TypeDef *GPIOx, uint16_t pin);
#endif