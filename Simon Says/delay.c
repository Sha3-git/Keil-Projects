#include <stdint.h>
#include <stdbool.h>
#include "stm32f10x.h"
void FAST_DELAY(){
	 for (volatile uint32_t delay = 0; delay < 333333; delay++); 
}

void PATTERN_DELAY(){
	 for (volatile uint32_t delay = 0; delay < 777776; delay++); 
}
void SLOW_DELAY(){
	 for (volatile uint32_t delay = 0; delay < 555555; delay++); 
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
    return stableState; //Returns false if button pressed
}