#include "uart.h"


void USART1_Init(void) {
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;  // Enable GPIOA clock
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;  // Enable USART1 clock

    // PA9 (TX)
    GPIOA->CRH &= ~(GPIO_CRH_CNF9 | GPIO_CRH_MODE9);
    GPIOA->CRH |= GPIO_CRH_CNF9_1 | GPIO_CRH_MODE9_0;  // AF push-pull, 10MHz

    // PA10 (RX)
    GPIOA->CRH &= ~(GPIO_CRH_CNF10 | GPIO_CRH_MODE10);
    GPIOA->CRH |= GPIO_CRH_CNF10_0;  // Floating input

    USART1->BRR = 0x1D4C;  // baud rate = 9600 (APB2 at 72MHz)
    USART1->CR1 |= USART_CR1_TE;  // Enable transmitter
    USART1->CR1 |= USART_CR1_UE;  // Enable USART
}

// USART1 Transmit Functions
void USART1_Transmit(char data) {
    while (!(USART1->SR & USART_SR_TXE));
    USART1->DR = data;
}

void USART1_SendString(char *str) {
    while (*str) {
        USART1_Transmit(*str++);
    }
}

void USART1_SendHex(uint8_t num) {
    char hex[3];
    hex[0] = "0123456789ABCDEF"[num >> 4];  // High nibble
    hex[1] = "0123456789ABCDEF"[num & 0x0F];  // Low nibble
    hex[2] = '\0';
    USART1_SendString(hex);
}


