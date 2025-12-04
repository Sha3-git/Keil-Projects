#include "stm32f10x.h"
void delay_ms(uint32_t ms) {
    uint32_t i, j;
    for (i = 0; i < ms; i++) {
        // Simple delay loop for 1 ms
        for (j = 0; j < 8000; j++) {
            __NOP();
        }
    }
}
void USART1_Init(void) {

    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;  // Enable GPIOA clock
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;  // Enable USART1 clock

    // pa9
    GPIOA->CRH &= ~(GPIO_CRH_CNF9 | GPIO_CRH_MODE9);
    GPIOA->CRH |= GPIO_CRH_CNF9_1 | GPIO_CRH_MODE9_0;  // af push-pull, 10MHz

    // pa10
    GPIOA->CRH &= ~(GPIO_CRH_CNF10 | GPIO_CRH_MODE10);
    GPIOA->CRH |= GPIO_CRH_CNF10_0;  // floating input

    USART1->BRR = 0x1D4C;  // baud rate = 9600 (APB2 at 72MHz)
    USART1->CR1 |= USART_CR1_TE;  // transmitter enable
    USART1->CR1 |= USART_CR1_UE; 
}

void USART1_Transmit(char data) {
    while (!(USART1->SR & USART_SR_TXE));
    USART1->DR = data; 
}

int main(void) {
    USART1_Init(); 

   	while(1)
	{
		for(char x = '!'; x <= '~'; x++)
		{
			USART1_Transmit(x);
			delay_ms(1000);
		}
	}
}