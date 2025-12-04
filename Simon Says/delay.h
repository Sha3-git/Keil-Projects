#ifndef DELAY_H
#define DELAY_H
#include <stdbool.h>
#include <stdint.h>
#include <stm32f10x.h>

void FAST_DELAY();
void SLOW_DELAY();
void PATTERN_DELAY();
bool DEBOUNCE_BUTTON(GPIO_TypeDef *GPIOx, uint16_t pin);

#endif