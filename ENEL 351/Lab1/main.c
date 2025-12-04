#include "stm32f10x.h"
#include "timer.h"
#include "gpio.h"



int main(void)
{

	SystemInit(); // 72 MHz system clock
	LD2_init();	// Green LED
	tim2_init(); // Delay function timer
	//MCO_on(); //Magic things explained later

	while(1)
	{
		LD2_TOGGLE();
		delay_ms(1000);
		LD2_TOGGLE();
		delay_ms(1000);

	}
	
}
