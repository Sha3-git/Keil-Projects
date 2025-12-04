#include "stm32f10x.h"

void RCC_EnableGPIO() {
    RCC->APB2ENR |= (1u << 2);  // Enable GPIOA (set bit 2)
    RCC->APB2ENR |= (1u << 3);  // Enable GPIOB (set bit 3)
    RCC->APB2ENR |= (1u << 4);  // Enable GPIOC (set bit 4)
}

void GPIOA_CONFIG() {
    GPIOA->CRL &= ~(0xF << 0);   // Clear bits for PA0 (bits 0-3)
    GPIOA->CRL |= (0x3 << 0);    // Set PA0 to general-purpose output (0x3)

    GPIOA->CRL &= ~(0xF << 4);   
    GPIOA->CRL |= (0x3 << 4);    

    GPIOA->CRL &= ~(0xF << 16); 
    GPIOA->CRL |= (0x3 << 16); 
	
    GPIOA->CRL &= ~(0xF << 20);  
    GPIOA->CRL |= (0x3 << 20);   
}

void GPIOB_CONFIG() {
    GPIOB->CRL &= ~(0xF << 0);   
    GPIOB->CRL |= (0x3 << 0);    

    GPIOB->CRH &= ~(0xF << 0);   
    GPIOB->CRH |= (0x4 << 0);    

    GPIOB->CRH &= ~(0xF << 8);   
    GPIOB->CRH |= (0x4 << 8);    

    GPIOB->CRL &= ~(0xF << 16);  
    GPIOB->CRL |= (0x4 << 16);   

    GPIOB->CRL &= ~(0xF << 24);  
    GPIOB->CRL |= (0x4 << 24);   
}

void GPIOC_CONFIG() {
    GPIOC->CRH &= ~(0xF << 20);  // Clear bits for PC13
    GPIOC->CRH |= (0x4 << 20);   // Set PC13 as floating input
}

void SysTick_Init(uint32_t reload_value) {
    SysTick->LOAD = reload_value - 1;          // Set reload value
    SysTick->VAL = 0;                          
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;     // Enable SysTick
}
uint32_t Get_SysTick_Seed() {
    return SysTick->VAL; // Read the current value of the SysTick counter
}
