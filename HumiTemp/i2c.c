#include "i2c.h"

void i2c_init()
{
    I2C1->CR1 |= I2C_CR1_SWRST; //reset
    I2C1->CR1 &= ~I2C_CR1_SWRST; //exit reset

    I2C1->CR2 = 8;  
    I2C1->CCR = 40;
    I2C1->TRISE = 9;

    I2C1->CR1 |= I2C_CR1_PE; //enable 
}

void i2c1_writeMemoryMulti(uint8_t saddr, uint8_t *data, uint8_t length)
{
	while (I2C1->SR2 & I2C_SR2_BUSY);      //wait until bus not busy
	I2C1->CR1 |= I2C_CR1_START;            //generate start
	while (!(I2C1->SR1 & I2C_SR1_SB)){;}   //wait till start is generated
	I2C1->DR = saddr;                 	   //send slave address
	while (!(I2C1->SR1 & I2C_SR1_ADDR)){;} //wait until address flag is set
	(void) I2C1->SR2; 					   //clear SR2
	while (!(I2C1->SR1 & I2C_SR1_TXE));    //wait till data register empty
	I2C1->DR = 0x00;                       //send memory address
	while (!(I2C1->SR1 & I2C_SR1_TXE));    //wait till data register empty
	for (uint8_t i=0;i<length;i++)
	{
		I2C1->DR=data[i]; //filll buffer with command or data
		while (!(I2C1->SR1 & I2C_SR1_BTF));
	}
	I2C1->CR1 |= I2C_CR1_STOP;
}