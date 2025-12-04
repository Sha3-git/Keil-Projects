#include "stm32f10x.h"

/*void SPI2_Init(void) {
    // Enable SPI2 and GPIOB clocks
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN | RCC_APB2ENR_IOPAEN;  // Enable GPIOB and GPIOA clocks
    RCC->APB1ENR |= RCC_APB1ENR_SPI2EN;  // Enable SPI2 clock

    // Configure SPI2 SCK (PB13), MOSI (PB15) as Alternate Function Push-Pull
    GPIOB->CRH &= ~(GPIO_CRH_MODE13 | GPIO_CRH_CNF13 | GPIO_CRH_MODE15 | GPIO_CRH_CNF15);
    GPIOB->CRH |= (GPIO_CRH_MODE13_1 | GPIO_CRH_MODE13_0 | GPIO_CRH_CNF13_1);  // SCK: AF Push-Pull
    GPIOB->CRH |= (GPIO_CRH_MODE15_1 | GPIO_CRH_MODE15_0 | GPIO_CRH_CNF15_1);  // MOSI: AF Push-Pull

    // Set SPI2 to Master Mode and configure as Half-Duplex
    SPI2->CR1 |= SPI_CR1_MSTR;  // Set SPI2 to master mode
    SPI2->CR1 &= ~SPI_CR1_RXONLY;  // Set for full-duplex if needed, but we'll adjust it for half-duplex
    SPI2->CR1 |= SPI_CR1_BIDIMODE;  // Enable bidirectional data mode for half-duplex
    SPI2->CR1 |= SPI_CR1_BIDIOE;   // Enable output on MOSI (or MISO) pin for transmission
    SPI2->CR1 &= ~SPI_CR1_CPOL;    // Clock polarity (choose according to the device's requirements)
    SPI2->CR1 &= ~SPI_CR1_CPHA;    // Clock phase (choose according to the device's requirements)
    SPI2->CR1 |= SPI_CR1_SSM;     // Enable software slave management
    SPI2->CR1 |= SPI_CR1_SSI;     // Set internal slave select
    SPI2->CR1 |= SPI_CR1_SPE;     // Enable SPI

    // Configure PA9 (D/C) as General Purpose Output (if needed for display)
    GPIOA->CRH &= ~(GPIO_CRH_MODE9 | GPIO_CRH_CNF9);
    GPIOA->CRH |= (GPIO_CRH_MODE9_1 | GPIO_CRH_MODE9_0);  // Output 50MHz, Push-Pull
}


void spi_write(unsigned char c)
{
    // Wait until the transmission buffer is empty
    while (!(SPI2->SR & SPI_SR_TXE)) { ; }
    SPI2->DR = c;  // Write data to the SPI data register
    // Wait until the transmission is complete
    while (!(SPI2->SR & SPI_SR_BSY)) { ; }
}

void spi_print(char *p)
{
    while (*p != '\0')
    {
        spi_write(*p);  // Write each character
        p++;
    }
}

void spi_init(void)
{
    // Enable clock for GPIOB and SPI2
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;  // Enable GPIOB clock (APB2 peripheral)
    RCC->APB1ENR |= RCC_APB1ENR_SPI2EN;  // Enable SPI2 clock (APB1 peripheral)

    // Configure SPI2 pins (SCK, MOSI, and MISO)
    GPIOB->CRH &= ~((GPIO_CRH_MODE13 | GPIO_CRH_MODE14 | GPIO_CRH_MODE15) | 
                    (GPIO_CRH_CNF13 | GPIO_CRH_CNF14 | GPIO_CRH_CNF15)); // Reset pin configuration
    GPIOB->CRH |= (GPIO_CRH_MODE13_1 | GPIO_CRH_MODE14_1 | GPIO_CRH_MODE15_1); // Set pins to 50 MHz (output speed)
    GPIOB->CRH |= (GPIO_CRH_CNF13_1 | GPIO_CRH_CNF14_1 | GPIO_CRH_CNF15_0); // Alternate function (AF) push-pull for SPI

    // Configure SPI2 settings
    SPI2->CR1 |= (SPI_CR1_MSTR  // Set SPI as Master
                 | SPI_CR1_BR_0  // Baud rate control (F_PCLK/16)
                 | SPI_CR1_MSTR  // Master mode
                 | SPI_CR1_CPOL  // Clock polarity (Idle High)
                 | SPI_CR1_CPHA  // Clock phase (Data is sampled on the second clock edge)
                 | SPI_CR1_SSI   // Internal slave select (must be high)
                 | SPI_CR1_SSM); // Software slave management
    SPI2->CR2 = 0;  // No additional configuration

    // Enable SPI2
    SPI2->CR1 |= SPI_CR1_SPE;
}

uint16_t spi_read_write(unsigned char c)
{
    uint16_t x;

    // Wait until the transmission buffer is empty
    while (!(SPI2->SR & SPI_SR_TXE)) { ; }
    SPI2->DR = c;  // Write data to the SPI data register

    // Wait until the transmission is complete
    while (!(SPI2->SR & SPI_SR_TXE)) { ; }
    
    // Wait for data to be received
    while (!(SPI2->SR & SPI_SR_RXNE)) { ; }

    x = SPI2->DR;  // Read the received data

    // Wait for the SPI to be fully idle
    while (SPI2->SR & SPI_SR_BSY) { ; }

    return x;
}*/
