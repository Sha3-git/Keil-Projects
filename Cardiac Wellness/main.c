#include "stm32f10x.h"

// SPI2 initialization function
void SPI2_Init(void) {
    // Enable clocks for SPI2, GPIOB, GPIOA, GPIOC
    RCC->APB1ENR |= RCC_APB1ENR_SPI2EN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN | RCC_APB2ENR_IOPAEN | RCC_APB2ENR_IOPCEN;

    // Configure PB13 (SCK) and PB15 (MOSI) as alternate function push-pull
    GPIOB->CRH &= ~(GPIO_CRH_MODE13 | GPIO_CRH_CNF13 | GPIO_CRH_MODE15 | GPIO_CRH_CNF15);
    GPIOB->CRH |= (GPIO_CRH_MODE13_1 | GPIO_CRH_MODE13_0 | GPIO_CRH_CNF13_1) |
                  (GPIO_CRH_MODE15_1 | GPIO_CRH_MODE15_0 | GPIO_CRH_CNF15_1);

    // Configure PA9 (D/C) as output push-pull
    GPIOA->CRH &= ~(GPIO_CRH_MODE9 | GPIO_CRH_CNF9);
    GPIOA->CRH |= GPIO_CRH_MODE9_1 | GPIO_CRH_MODE9_0;  // Output mode, 50MHz

    // Configure PC7 (RST) as output push-pull
    GPIOC->CRL &= ~(GPIO_CRL_MODE7 | GPIO_CRL_CNF7);
    GPIOC->CRL |= GPIO_CRL_MODE7_1 | GPIO_CRL_MODE7_0;  // Output mode, 50MHz

    // Configure SPI2
    SPI2->CR1 = 0;  // Reset SPI2
    SPI2->CR1 |= SPI_CR1_MSTR;  // Set as Master
    SPI2->CR1 |= SPI_CR1_BR_1;  // Set Baud Rate (fPCLK1 / 8 = 36MHz / 8 = 4.5MHz)
    SPI2->CR1 |= SPI_CR1_SSM | SPI_CR1_SSI;  // Software slave management
    SPI2->CR1 |= SPI_CR1_SPE;  // Enable SPI2
}

// Send a byte of data over SPI
void SPI2_Send(uint8_t data) {
    while (!(SPI2->SR & SPI_SR_TXE));  // Wait until TX buffer is empty
    SPI2->DR = data;  // Send data
    while (SPI2->SR & SPI_SR_BSY);  // Wait until SPI is not busy
}

// Reset LCD (PC7 LOW ? HIGH)
void LCD_Reset(void) {
    GPIOC->BSRR = (1 << (7 + 16));  // PC7 = LOW (Reset)
    for (volatile int i = 0; i < 100000; i++);  // Short delay
    GPIOC->BSRR = (1 << 7);  // PC7 = HIGH (Release Reset)
}

// Send Command to LCD (PA9 = LOW)
void LCD_SendCommand(uint8_t cmd) {
    GPIOA->BSRR = (1 << (9 + 16));  // PA9 = LOW (Command mode)
    SPI2_Send(cmd);
}

// Send Data to LCD (PA9 = HIGH)
void LCD_SendData(uint8_t data) {
    GPIOA->BSRR = (1 << 9);  // PA9 = HIGH (Data mode)
    SPI2_Send(data);
}

// Fill the screen with a color
void LCD_FillScreen(uint16_t color) {
    // Send Command to set RAM write (0x2C)
    LCD_SendCommand(0x2C);

    // Set D/C to HIGH for data mode
    for (int i = 0; i < 128 * 128; i++) {  // 128x128 resolution
        // Send color data (2 bytes per pixel: high byte, low byte)
        LCD_SendData((color >> 8) & 0xFF);  // High byte
        LCD_SendData(color & 0xFF);         // Low byte
    }
}

int main(void) {
    // Initialize SPI2 and LCD
    SPI2_Init();
    LCD_Reset();

    // LCD initialization commands
    LCD_SendCommand(0x01);  // Software reset
    for (volatile int i = 0; i < 1000000; i++);  // Delay
    LCD_SendCommand(0x11);  // Sleep Out
    for (volatile int i = 0; i < 1000000; i++);  // Delay
    LCD_SendCommand(0x29);  // Display On

    // Fill screen with red (0xF800 in 16-bit color: 5 bits Red, 6 bits Green, 5 bits Blue)
    LCD_FillScreen(0xF800);

    while (1) {
        // Main loop: the screen will remain red
    }
}
