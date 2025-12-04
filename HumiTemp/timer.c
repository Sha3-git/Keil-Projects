#include "timer.h"
#define TIMEOUT_MS 5000 
void SysTick_Init(void) {
    SysTick->LOAD = (SystemCoreClock / 1000) - 1;  // 1ms interval
    SysTick->VAL = 0;//reset
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;//enable systick
}

void tim2_init(void)
{
	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
	RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
	TIM2->CR1 = 0;	//ensure timer is off
	TIM2->PSC = 72 -1;
	TIM2->ARR	=  0xffff - 1;
	TIM2->CR1 |= TIM_CR1_CEN;
	while(!(TIM2->SR & TIM_SR_UIF));//wait for the counter to generate its first update event
	
}

void delay_us(uint32_t us)
{
	TIM2->CNT = 0;
	while (TIM2->CNT <= us)
	{}
	
}
void delay_ms(uint32_t ms) {
    while (ms--) {
        while (!(SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk)); 
    }
}
