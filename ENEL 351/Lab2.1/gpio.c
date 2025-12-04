#include "stm32f10x.h"
#include "gpio.h"

void LD2_init(void)
{	
	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
	GPIOA->CRL &= ~GPIO_CRL_CNF5 & ~GPIO_CRL_MODE5;
	GPIOA->CRL |= GPIO_CRL_MODE5;
}

void PC13_init(void){
	RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;
	GPIOC->CRH &= ~(GPIO_CRH_CNF13 | GPIO_CRH_MODE13);
	GPIOC->CRH |= GPIO_CRH_CNF13_1;  
	GPIOC->ODR |= GPIO_ODR_ODR13;
}
void LD2_OFF(void)
{
	GPIOA->BSRR |= GPIO_BSRR_BR5;	
}

void LD2_ON(void)
{
	GPIOA->BSRR |= GPIO_BSRR_BS5;
}

void LD2_TOGGLE(void)
{
	GPIOA->ODR ^= GPIO_ODR_ODR5;
}

uint8_t userPressed(void) {
    
    if ((GPIOC->IDR & 0x2000) == 0) {  
        delay_ms(50);  
        if ((GPIOC->IDR & 0x2000) == 0) {  
            return 1;  // Button is pressed
        }
    }
    return 0;  // Button is not pressed
}

