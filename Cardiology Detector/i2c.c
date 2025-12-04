#include "i2c.h"

void i2c_init()
{
    // Enable I2C1 and GPIOB clocks
    RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;  // Enable I2C1 clock
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;  // Enable GPIOB clock
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;  // Enable AFIO clock

    // Configure PB8 (SCL) and PB9 (SDA) as alternate function open-drain
	// Clear previous settings for PB8 and PB9
	GPIOB->CRH &= ~((GPIO_CRH_MODE8 | GPIO_CRH_CNF8) | (GPIO_CRH_MODE9 | GPIO_CRH_CNF9));

	// Set PB8 and PB9 to Alternate Function Open-Drain (0xB = 1011)
	GPIOB->CRH |= ((GPIO_CRH_MODE8_1 | GPIO_CRH_CNF8_1) | (GPIO_CRH_MODE9_1 | GPIO_CRH_CNF9_1));

	AFIO->MAPR |= AFIO_MAPR_I2C1_REMAP;
    // Reset and configure I2C1
    I2C1->CR1 |= I2C_CR1_SWRST;  // Reset I2C
    I2C1->CR1 &= ~I2C_CR1_SWRST; // Exit reset

    I2C1->CR2 = 8;  // PCLK1 = 8 MHz
    I2C1->CCR = 40; // Standard Mode, 100 kHz
    I2C1->TRISE = 9; // Rise time

    I2C1->CR1 |= I2C_CR1_PE; // Enable I2C1
}

void i2c1_scan_bus(void) {
		  int a=0;
         for (uint8_t i=0;i<128;i++)
   {
	   USART1_SendString("Currently scanning device at address: ");
        USART1_SendHex(i);
        USART1_SendString("\n\r");
            I2C1->CR1 |= I2C_CR1_START;
            while(!(I2C1->SR1 & I2C_SR1_SB));
            I2C1->DR=(i); //no need to shift this address because we already do that by defining slave address as 4E aka 0x27 << 1 
							//this was the worst headache of my entire life
            while(!(I2C1->SR1)|!(I2C1->SR2)){};
            I2C1->CR1 |= I2C_CR1_STOP;
            delay_ms(100);//minium wait time is 40 uS, but for sure, leave it 100 uS
            a=(I2C1->SR1&I2C_SR1_ADDR);
            if (a==2)
         {
                USART1_SendString("Found I2C device at address: ");
            USART1_SendHex(I2C1->DR);
            USART1_SendString("\n\r");
         }
     }
}


void i2c1_writeMemoryMulti(uint8_t saddr, uint8_t *data, uint8_t length)
{
	while (I2C1->SR2 & I2C_SR2_BUSY);           //wait until bus not busy
	I2C1->CR1 |= I2C_CR1_START;                 //generate start
	while (!(I2C1->SR1 & I2C_SR1_SB)){;}		//wait until start is generated
	I2C1->DR = saddr;                 	 	// Send slave address
	while (!(I2C1->SR1 & I2C_SR1_ADDR)){;}       //wait until address flag is set
	(void) I2C1->SR2; 						     //Clear SR2
	while (!(I2C1->SR1 & I2C_SR1_TXE));           //Wait until Data register empty
	I2C1->DR = 0x00;                      		// send memory address
	while (!(I2C1->SR1 & I2C_SR1_TXE));           //wait until data register empty
	for (uint8_t i=0;i<length;i++)
	{
		I2C1->DR=data[i]; 													//filling buffer with command or data
		while (!(I2C1->SR1 & I2C_SR1_BTF));
	}
	I2C1->CR1 |= I2C_CR1_STOP;
}