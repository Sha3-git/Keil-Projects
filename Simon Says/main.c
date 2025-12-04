#include "main.h"

int main() {
    RCC_EnableGPIO();
	SysTick_Init(SystemCoreClock / 1000);
    GPIOA_CONFIG();
    GPIOB_CONFIG();
	BEGIN_SEQ();
   while (1) {
	    SLOW_DELAY();
		GAME();  
    }
}
