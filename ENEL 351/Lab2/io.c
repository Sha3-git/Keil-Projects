#include "io.h"


void GPIOA_CONFIG() {
    GPIOA->CRL &= ~(0xF << 0);   // Clear bits for PA0 (bits 0-3)
    GPIOA->CRL |= (0x3 << 0);    // Set PA0 to general-purpose output (0x3)

    GPIOA->CRL &= ~(0xF << 4);   
    GPIOA->CRL |= (0x3 << 4);    

    GPIOA->CRL &= ~(0xF << 16); 
    GPIOA->CRL |= (0x3 << 16); 
	
	GPIOB->CRL &= ~(0xF << 0);   
    GPIOB->CRL |= (0x3 << 0);
	
    //GPIOA->CRL &= ~(0xF << 20);  
    //GPIOA->CRL |= (0x3 << 20);   
}

void GPIOB_CONFIG() {    

    GPIOB->CRH &= ~(0xF << 0);   
    GPIOB->CRH |= (0x8 << 0);    

    GPIOB->CRH &= ~(0xF << 8);   
    GPIOB->CRH |= (0x8 << 8);    

    GPIOB->CRL &= ~(0xF << 16);  
    GPIOB->CRL |= (0x8 << 16);   

    GPIOB->CRL &= ~(0xF << 24);  
    GPIOB->CRL |= (0x8 << 24);   
}
void RCC_ENABLE(){
	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_IOPBEN;
}
void PATTERN_DELAY(){
	 for (volatile uint32_t delay = 0; delay < 777776; delay++); 
}
bool DEBOUNCE_BUTTON(GPIO_TypeDef *GPIOx, uint16_t pin) {
    bool stableState = (GPIOx->IDR & (1 << pin)) != 0; //Check if off (0 is on state) 
    for (int i = 0; i < 7; i++) {  // Sample multiple times
        for (volatile int j = 0; j < 1000; j++);  // Small delay 
        bool currentState = (GPIOx->IDR & (1 << pin)) != 0; //Check if off
        if (currentState != stableState) {
            stableState = currentState;
            i = 0;
        }
    }
    }
