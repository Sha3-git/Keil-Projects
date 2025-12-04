#include "timer.h"
void SysTick_Init(void) {
    SysTick->LOAD = (SystemCoreClock / 1000) - 1;  // 1ms interval
    SysTick->VAL = 0;  // Reset counter
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;  // Enable SysTick
}

void GPIO_Config(void) {
    // Enable the GPIOA clock (APB2 peripheral)
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;

    // Configure PA5 as Output (push-pull)
    GPIOA->CRL &= ~GPIO_CRL_CNF5 & ~GPIO_CRL_MODE5;
	GPIOA->CRL |= GPIO_CRL_MODE5; //Output mode, push-pull
	//GPIOA->ODR ^= GPIO_ODR_ODR5;

   
	// Set PA6 as Input with Pull-up
	//GPIOA->CRL &= ~(GPIO_CRL_MODE6);      // Clear MODE6 bits for input mode
	//GPIOA->CRL |= GPIO_CRL_CNF6_0;        // Enable pull-down resistor for PA6
	

    // Set PA5 to high by default
    GPIOA->ODR |= GPIO_ODR_ODR5;
	
	
	 // Configure PA4 as Output (push-pull)
    GPIOA->CRL &= ~GPIO_CRL_CNF4 & ~GPIO_CRL_MODE4;
	GPIOA->CRL |= GPIO_CRL_MODE4; //Output mode, push-pull
	    // Set PA4 to high by default
    GPIOA->ODR |= GPIO_ODR_ODR4;
}

void tim2_init(void)
{
	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN; // terrible place to put it i know but this timer is for the dht22 delays
	RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
	TIM2->CR1 = 0;	//ensure timer is off
	TIM2->PSC = 72 -1;
	TIM2->ARR	= 0xffff - 1;
	TIM2->CR1 |= TIM_CR1_CEN;
	while(!(TIM2->SR & TIM_SR_UIF)); //Wait for the counter to generate its first update event
	
}

void delay_us(uint32_t us)
{
	TIM2->CNT = 0;
	while (TIM2->CNT <= us)
	{}
	
}
void delay_ms(uint32_t ms) {
    while (ms--) {
        while (!(SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk));  // Wait for COUNTFLAG to set
    }
}

