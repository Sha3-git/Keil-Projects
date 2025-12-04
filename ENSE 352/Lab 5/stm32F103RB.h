#ifndef STM32F103RB_H
#define STM32F103RB_H

#include <stdint.h>
typedef struct{
	volatile uint32_t CR;
	volatile uint32_t CFGR;
	volatile uint32_t CIR;
	volatile uint32_t APB2RSTR;
	volatile uint32_t APB1RSTR;
	volatile uint32_t AHBENR;
	volatile uint32_t APB2ENR;
	volatile uint32_t APB1ENR;
	volatile uint32_t BDCR;
	volatile uint32_t CSR;
} RCC_TypeDef;


typedef struct {
	volatile uint32_t CRL;    // Configuration register low
	volatile uint32_t CRH;    // Configuration register high
	volatile uint32_t IDR;    // Input data register
	volatile uint32_t ODR;    // Output data register
	volatile uint32_t BSRR;   // Bit set/reset register
	volatile uint32_t BRR;    // Bit reset register
	volatile uint32_t LCKR;   // Configuration lock register
} GPIO_TypeDef;

#define RCC				((RCC_TypeDef *) 0x40021000)
#define GPIOA 			((GPIO_TypeDef *) 0x40010800)
#define GPIOB          ((GPIO_TypeDef *) 0x40010C00)
#define GPIOC 			((GPIO_TypeDef *) 0x40011000)
#endif 