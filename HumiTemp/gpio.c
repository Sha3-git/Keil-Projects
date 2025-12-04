#include "gpio.h"
//pa5 is --> idle led
//pa4 is --> humidifire module controller
//pa9 is --> alternate i2c1 sda
//pa8 is --> alternate i2c1 scl
void GPIO_Config(void) {
    //enable clocks
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN; //gpioa
    RCC->APB1ENR |= RCC_APB1ENR_I2C1EN; //i2c1
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN; //gpiob
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN; //afio

    //pa5 as output (push-pull)
    GPIOA->CRL &= ~GPIO_CRL_CNF5 & ~GPIO_CRL_MODE5; //clear 
	GPIOA->CRL |= GPIO_CRL_MODE5; //set the mode
    // enable pull up restitor to set pa5 high by default
    GPIOA->ODR |= GPIO_ODR_ODR5;
	
	
	 //pa4 as output 
    GPIOA->CRL &= ~GPIO_CRL_CNF4 & ~GPIO_CRL_MODE4;
	GPIOA->CRL |= GPIO_CRL_MODE4; //Output mode, push-pull
	//pa4 low by default
	GPIOA->ODR &= ~GPIO_ODR_ODR4;
    //GPIOA->ODR |= GPIO_ODR_ODR4;
	

    //configure alternate i2c1 pa9 (sda) pa8(scl)
	// clear
	GPIOB->CRH &= ~((GPIO_CRH_MODE8 | GPIO_CRH_CNF8) | (GPIO_CRH_MODE9 | GPIO_CRH_CNF9));
	//set pa8 and pa9 as alternate function open drain
	GPIOB->CRH |= ((GPIO_CRH_MODE8_1 | GPIO_CRH_CNF8_1) | (GPIO_CRH_MODE9_1 | GPIO_CRH_CNF9_1));
	AFIO->MAPR |= AFIO_MAPR_I2C1_REMAP; //enable the alternate function i2c1 pins 8 and 9
    
}
