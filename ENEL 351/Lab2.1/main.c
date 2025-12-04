#include "stm32f10x.h"
#include "timer.h"
#include "gpio.h"



int main(void)
{

	SystemInit(); // 72 MHz system clock
	LD2_init();	// Green LED
	PC13_init();
	tim2_init(); // Delay function timer
	MCO_on(); //Magic things explained later

	while(1)
	{
		uint16_t toggleDelay = 1000;
		while(userPressed()){
			toggleDelay = 500;
			LD2_TOGGLE();
			delay_ms(toggleDelay);
			LD2_TOGGLE();
			delay_ms(toggleDelay);
		}
		LD2_TOGGLE();
		delay_ms(toggleDelay);
		LD2_TOGGLE();
		delay_ms(toggleDelay);

	}
	
}
