#include "main.h"

void sysTickInit(){
	//Write 0x0 into SysTick->CTRL to disable the timer
	SysTick->CTRL = 0x0;
	
	//Write 0x0 into SysTick->VAL to clear the counter.
	SysTick->VAL = 0x0;
	
	//Write 0x895440 into SysTick->LOAD. This is the number of counts of the selected clock that occur before the
	//interrupt is generated. The value is automatically reloaded into the counter after each SYSTICK event
	//SysTick->LOAD = 0x895440;
	SysTick->LOAD = 0x899679;  // correct for 1s interval
	
	//Write 0x3 into SysTick-> CTRL to select AHB/8 as the clock source, enable the interrupt, and enable the counter.
	//72Mhz/8 = 9Mhz
	SysTick->CTRL = 0x3;
}

void EXTI0_Init(void) {
    // Enable the clock for AFIO and GPIOB
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN | RCC_APB2ENR_IOPBEN;

    // Configure PB0 as input with pull-up
    GPIOB->CRL &= ~(GPIO_CRL_MODE0 | GPIO_CRL_CNF0);
    GPIOB->CRL |= GPIO_CRL_CNF0_1; 
    GPIOB->ODR |= (1 << 0);  // enable pull-up pb0 is high when not pressed

    // Map PB0 to EXTI0 in AFIO->EXTICR[0]
    AFIO->EXTICR[0] &= ~(AFIO_EXTICR1_EXTI0);
    AFIO->EXTICR[0] |= AFIO_EXTICR1_EXTI0_PB;  // cet EXTI0 to port B

    // Unmask EXTI0 in the Interrupt Mask Register (IMR)
    EXTI->IMR |= EXTI_IMR_MR0;  // unmask EXTI0

    // Select Falling Edge Trigger in EXTI->FTSR
    EXTI->FTSR |= EXTI_FTSR_TR0;  // falling edge trigger

    // Enable EXTI0 Interrupt in NVIC
    NVIC->ISER[0] |= (1 << 6);  // unmask EXTI0 in NVIC (bit 6)
}

void GPIO_config(){
	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
	GPIOA->CRL &= ~(GPIO_CRL_CNF7 | GPIO_CRL_MODE7); 
    GPIOA->CRL |= GPIO_CRL_MODE7_1; //pa7
	
	GPIOA->CRH &= ~(GPIO_CRH_CNF8 | GPIO_CRH_MODE8);
	GPIOA->CRH |= GPIO_CRH_MODE8_0;  // pa8 
}
void EXTI0_IRQHandler(void){
	if (EXTI->PR & EXTI_PR_PR0) {  // check if EXTI0 triggered interrupt
        GPIOA->ODR |= (1 << 8);  // set pa8 high
        
        EXTI->PR |= EXTI_PR_PR0; // clear the pending interrupt bit
    }
}

void SysTick_Handler(void){
	GPIOA->ODR ^= (1 << 7); //pa7 toggle on interrupt
}

void delay_ms(uint32_t ms) {
    for (volatile uint32_t i = 0; i < ms * 7200; i++);  // 1ms delay for 72MHz clock
}

int main(){
	sysTickInit();
	EXTI0_Init();
	GPIO_config();
	
	while(1){
		if (GPIOA->ODR & (1 << 8)) {
			delay_ms(200);  // Wait 100ms
			GPIOA->ODR &= ~(1 << 8);  // pa8 OFF
		}
	}
} 