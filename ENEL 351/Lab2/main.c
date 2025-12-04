#include "main.h"

int main(){
	RCC_ENABLE();
	GPIOA_CONFIG();
	GPIOB_CONFIG();
	while(1){
		
		/*if (!DEBOUNCE_BUTTON(GPIOB, 9)) {
                GPIOA->ODR |= (1 << 0);
                PATTERN_DELAY();
                GPIOA->ODR &= ~(1 << 0);
            } else if (!DEBOUNCE_BUTTON(GPIOB, 8)) {
                GPIOA->ODR |= (1 << 1);
                PATTERN_DELAY();
                GPIOA->ODR &= ~(1 << 1);
            } else if (!DEBOUNCE_BUTTON(GPIOB, 6)) {
                GPIOA->ODR |= (1 << 4);
                PATTERN_DELAY();
                GPIOA->ODR &= ~(1 << 4);
            } else if (!DEBOUNCE_BUTTON(GPIOB, 4)) {
                GPIOB->ODR |= (1 << 0);
                PATTERN_DELAY();
                GPIOB->ODR &= ~(1 << 0);
            } */
		if((GPIOB->IDR & (1 << 4)) != 0){
			GPIOA->ODR |= (1 << 0);
            PATTERN_DELAY();
            GPIOA->ODR &= ~(1 << 0);
		}
		if((GPIOB->IDR & (1 << 9)) != 0){
			GPIOB->ODR |= (1 << 0);
            PATTERN_DELAY();
            GPIOB->ODR &= ~(1 << 0);
		}
		if((GPIOB->IDR & (1 << 8)) != 0){
			GPIOA->ODR |= (1 << 4);
            PATTERN_DELAY();
            GPIOA->ODR &= ~(1 << 4);
		}
		if((GPIOB->IDR & (1 << 6)) != 0){
			GPIOA->ODR |= (1 << 1);
            PATTERN_DELAY();
            GPIOA->ODR &= ~(1 << 1);
		}
	}
}
