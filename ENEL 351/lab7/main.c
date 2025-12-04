#include "stm32f10x.h"
#define SLAVE_ADDRESS_LCD 0x6E

void i2c_init()
{
    // Enable I2C1 and GPIOB clocks
    RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;  // Enable I2C1 clock
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;  // Enable GPIOB clock
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;  // Enable AFIO clock

	// Configure PB6 (SCL) and PB7 (SDA) as alternate function open-drain
	// Clear previous settings for PB6 and PB7
	GPIOB->CRL &= ~((GPIO_CRL_MODE6 | GPIO_CRL_CNF6) | (GPIO_CRL_MODE7 | GPIO_CRL_CNF7));

	// Set PB6 and PB7 to Alternate Function Open-Drain (0xB = 1011)
	GPIOB->CRL |= GPIO_CRL_MODE6_0 | GPIO_CRL_MODE6_1 | GPIO_CRL_CNF6_1; 
	GPIOB->CRL |= GPIO_CRL_MODE7_0 | GPIO_CRL_MODE7_1 | GPIO_CRL_CNF7_1;

    I2C1->CR2 = 36;  // PCLK1 = 36 MHz
    I2C1->CCR = 180; // Standard Mode, 100 kHz
    I2C1->TRISE = 37; // Rise time

    I2C1->CR1 |= I2C_CR1_PE; // Enable I2C1
}

void i2c_waitForReady()
{
	while((I2C1->SR2&(1<<1)) != 0); /* check bus busy */
		//USART1_SendString("Waiting for ready finished \n\r ");
}

void i2c_sendStart()
{
	I2C1->CR1 |= (1<<8); /* start */
	while((I2C1->SR1&(1<<0)) == 0); /* wait for SB */

	int stat = I2C1->SR2;
}

void i2c_sendStop()
{
	I2C1->CR1 |= (1<<9); /* stop */
	while((I2C1->SR2&(1<<0)) != 0); /* wait for becoming slave */
}

uint8_t i2c_sendAddr(uint8_t addr)
{

	I2C1->DR = addr;

	int stat;
	do{
		stat = I2C1->SR1;
		if((stat&(1<<9)) != 0) /* arbitration lost */
			return 1;
		
		if((stat&(1<<1)) != 0) /* address sent */
		{
			stat = I2C1->SR2; /* read SR2 to clear ADDR flag */
			return 0;
		}
	}while(1);
}

uint8_t i2c_sendAddrForRead(uint8_t addr)
{
	return i2c_sendAddr((addr<<1) + 1); /* addr+Read(1) */
}

uint8_t i2c_sendAddrForWrite(uint8_t addr)
{
	return i2c_sendAddr((addr<<1)); /* addr+Write(0) */
}

uint8_t i2c_sendData(uint8_t data)
{
	I2C1->DR = data;
	int stat1;
	do{
		stat1 = I2C1->SR1;
		if((stat1&(1<<7)) != 0) /* TxE = 1 */
			return 0;
	}	while(1);
}

uint8_t i2c_readData(uint8_t ack)
{
	if(ack!= 0)
		I2C1->CR1 |= 1<<10;
	else
		I2C1->CR1 &= ~(1<<10);
	while((I2C1->SR1&(1<<6)) == 0); /* waiting for RxNE */
	return I2C1->DR;
}


void portConfig(void)
{
RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;
RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;

GPIOB->CRL |= GPIO_CRL_CNF6_1 | GPIO_CRL_MODE6;
GPIOB->CRL |= GPIO_CRL_CNF7_1 | GPIO_CRL_MODE7;
}

void I2C1_enable()
{
I2C1->CR2 = 36;
I2C1->CCR = 180;//look at notebook for equation
I2C1->TRISE = 37;//look at notebook for equation

I2C1->CR1 |= I2C_CR1_PE;
}
int main(void)
{
SystemInit(); // 72 MHz system clock. Part (a)

portConfig();
I2C1_enable();

i2c_waitForReady();
i2c_sendStart();

i2c_sendAddrForWrite(0x6F);

i2c_sendData(0x04);
i2c_sendData(0x00);
i2c_sendStop();

while(1)
{

}

return 0;
}

