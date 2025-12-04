#include "stm32f10x.h"
#include "delay.h"
#include <stdint.h>
#include <stdbool.h>
#include "port_config.h"
#include <stdlib.h>

bool CHECK_AND_CLEAR() {
    if (!DEBOUNCE_BUTTON(GPIOB, 4) || !DEBOUNCE_BUTTON(GPIOB, 6) || 
        !DEBOUNCE_BUTTON(GPIOB, 8) || !DEBOUNCE_BUTTON(GPIOB, 9)) {
        GPIOA->ODR &= ~((1 << 0) | (1 << 1) | (1 << 4));
        GPIOB->ODR &= ~(1 << 0);
		
    uint32_t seed = SysTick->VAL; 
    srand(seed);			
        return true; 
    }
    return false; 
}

void GAME_WON_SEQ(){
	 for (uint32_t i = 0; i < 8; i++) {
		if(CHECK_AND_CLEAR()){
			break;
		};
		GPIOB->ODR ^= (1 << 0);    // Toggle PB0
		if(CHECK_AND_CLEAR()){
			break;
		};
		GPIOA->ODR ^= (1 << 4);    // Toggle PA4
		if(CHECK_AND_CLEAR()){
			break;
		};
		GPIOA->ODR ^= (1 << 1);    // Toggle PA1
		if(CHECK_AND_CLEAR()){
			break;
		};
		GPIOA->ODR ^= (1 << 0);    // Toggle PA0
		if(CHECK_AND_CLEAR()){
			break;
		};
        FAST_DELAY();
		if(CHECK_AND_CLEAR()){
			break;
		};
    }
}
void GAME_LOST_SEQ(){
	 for (uint32_t i = 0; i < 2; i++) {
		 if(CHECK_AND_CLEAR()){
			break;
		};
		GPIOB->ODR |= (1 << 0);    // Toggle PB0
		if(CHECK_AND_CLEAR()){
			break;
		};
		
		GPIOA->ODR |= (1 << 1);    // Toggle PA1
		if(CHECK_AND_CLEAR()){
			break;
		};
		PATTERN_DELAY();
		if(CHECK_AND_CLEAR()){
			break;
		};
		GPIOA->ODR &= (0 << 1);
		if(CHECK_AND_CLEAR()){
			break;
		};
		GPIOB->ODR &= (0 << 0);
		if(CHECK_AND_CLEAR()){
			break;
		};
		GPIOA->ODR |= (1 << 4);    // Toggle PA4
		if(CHECK_AND_CLEAR()){
			break;
		};
		GPIOA->ODR |= (1 << 0);    // Toggle PA0
		if(CHECK_AND_CLEAR()){
			break;
		};
		SLOW_DELAY();
		if(CHECK_AND_CLEAR()){
			break;
		};
		GPIOA->ODR &= (0 << 4);
		if(CHECK_AND_CLEAR()){
			break;
		};
		GPIOA->ODR &= (0 << 0);
		if(CHECK_AND_CLEAR()){
			break;
		};
    }
}

void GAME_SCORE_SEQ(uint16_t* score) {
  
    if (score[0]) GPIOA->ODR |= (1 << 0); 
    if (score[1]) GPIOA->ODR |= (1 << 1); 
    if (score[2]) GPIOA->ODR |= (1 << 4); 
    if (score[3]) GPIOB->ODR |= (1 << 0); 

 
    SLOW_DELAY();


    GPIOA->ODR &= ~((1 << 0) | (1 << 1) | (1 << 4));
    GPIOB->ODR &= ~(1 << 0);
	
	SLOW_DELAY();
}

void BEGIN_SEQ(){
	while (1) {		
		GPIOB->ODR |= (1 << 0); 
		if (CHECK_AND_CLEAR())
            break;
		FAST_DELAY();
		GPIOB->ODR &= ~(1 << 0);   
		if (CHECK_AND_CLEAR())
            break;		
		
		GPIOA->ODR |= (1 << 4);  
		if (CHECK_AND_CLEAR())
            break;
		
		FAST_DELAY();
		GPIOA->ODR &= ~(1 << 4);  
		
		GPIOA->ODR |= (1 << 1);
		if (CHECK_AND_CLEAR())
            break;
		
		FAST_DELAY();
		GPIOA->ODR &= ~(1 << 1);   
		
		GPIOA->ODR |= (1 << 0);
		if (CHECK_AND_CLEAR())
            break;		
		
		FAST_DELAY();
		GPIOA->ODR &= ~(1 << 0);

		GPIOA->ODR |= (1 << 1); 
		if (CHECK_AND_CLEAR())
            break;		
		FAST_DELAY();
		GPIOA->ODR &= ~(1 << 1);
		
		GPIOA->ODR |= (1 << 4); 
		if (CHECK_AND_CLEAR())
            break;		
		FAST_DELAY();
		GPIOA->ODR &= ~(1 << 4);  
		if (CHECK_AND_CLEAR())
            break;
	}

}

