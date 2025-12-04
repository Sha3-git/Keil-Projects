#include "main.h"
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

void Blink_LED(uint32_t count) {
    for (uint32_t i = 0; i < count; i++) {
        GPIOA->ODR ^= (1 << 5);  // Toggle PA5
        for (volatile uint32_t delay = 0; delay < 1000000; delay++); // Simple delay
    }
}

int main() {
    RCC_EnableGPIO();
    GPIOA_CONFIG();
    GPIOB_CONFIG();
    Blink_LED(20);
   
    while (1) {
		// button state from PC13
		 if ((GPIOC->IDR & (1 << 13)) == 0) {  
            GPIOA->ODR |= (1 << 5);           // Turn on LED on PA5
        } else {
            GPIOA->ODR &= ~(1 << 5);          // Turn off LED on PA5
        }
		
        //  button states from PB8, PB6, PB4, and PB9
        if (GPIOB->IDR & (1 << 8)) // Button connected to PB8
            GPIOB->ODR &= ~(1 << 0); // Turn off LED at PB0
        else
            GPIOB->ODR |= (1 << 0);  // Turn on LED at PB0

        if (GPIOB->IDR & (1 << 6)) 
			GPIOA->ODR &= ~(1 << 4);
        else
			GPIOA->ODR |= (1 << 4); 

        if (GPIOB->IDR & (1 << 4))
            GPIOA->ODR &= ~(1 << 1); 
        else
            GPIOA->ODR |= (1 << 1);  

        if (GPIOB->IDR & (1 << 9)) 
            GPIOA->ODR &= ~(1 << 0);  
        else
            GPIOA->ODR |= (1 << 0);
		
		
    }
}
