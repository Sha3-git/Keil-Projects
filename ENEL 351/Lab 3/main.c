#include "main.h"
#define ADC_THRESHOLD_25V 1024   // 0.25 * Vref
#define ADC_THRESHOLD_50V 2048   // 0.5 * Vref
#define ADC_THRESHOLD_75V 3072   // 0.75 * Vref

void ADC1_Init(void) {
    // Enable clock for ADC1 and GPIOA
    RCC->APB2ENR |= RCC_APB2ENR_ADC1EN | RCC_APB2ENR_AFIOEN | RCC_APB2ENR_IOPAEN;
	
	
    
    // Configure PA0 as analog input (reset state)
    GPIOA->CRL &= ~(0xF << 0); 
    
    // Enable ADC1 and set prescaler
    RCC->CFGR |= RCC_CFGR_ADCPRE_DIV6; // Set ADC clock to PCLK2/6
    ADC1->CR2 |= ADC_CR2_ADON; // Enable ADC1
    
    // Turn on ADC system
    ADC1->CR2 |= 0x00000001; 
    
	//Set default sampling rate on channel 0
	ADC1->SMPR2 &= ~(0b111 << 0);
	ADC1->SMPR2 |=  (0b110 << 0);
	
	//Reset Calibration 
	ADC1->CR2 |= ADC_CR2_RSTCAL;  
    while (ADC1->CR2 & ADC_CR2_RSTCAL); // Wait for reset to complete
	
	// Start calibration
    ADC1->CR2 |= ADC_CR2_CAL;  
    while (ADC1->CR2 & ADC_CR2_CAL); // Wait for calibration to complete
	
	//set a default channel
	ADC1->SQR3 = 0x00000000;  // Set SQ1 = Channel 0 (PA0)
}
 
void ioInit(){
	GPIOA->CRL &= ~(GPIO_CRL_CNF7 | GPIO_CRL_MODE7); 
    GPIOA->CRL |= GPIO_CRL_MODE7_1;  // Set PA7 as General-Purpose Output (push-pull)

    // Clear CNF and MODE bits for PA8 (bits 0-3)
    GPIOA->CRH &= ~(GPIO_CRH_CNF8 | GPIO_CRH_MODE8); 
    GPIOA->CRH |= GPIO_CRH_MODE8_1;  // Set PA8 as General-Purpose Output (push-pull)

    // Clear CNF and MODE bits for PA9 (bits 12-15)
    GPIOA->CRH &= ~(GPIO_CRH_CNF9 | GPIO_CRH_MODE9); 
    GPIOA->CRH |= GPIO_CRH_MODE9_1;  // Set PA9 as General-Purpose Output (push-pull)

    // Clear CNF and MODE bits for PA10 (bits 16-19)
    GPIOA->CRH &= ~(GPIO_CRH_CNF10 | GPIO_CRH_MODE10); 
    GPIOA->CRH |= GPIO_CRH_MODE10_1; // Set PA10 as General-Purpose Output (push-pull)
}

uint16_t ADC1_Read() {
    ADC1->SQR3 = 0x00000000;  // Select Channel 0 (PA0)
    ADC1->CR2 |= 0x00000001;  // Start conversion

    while (!(ADC1->SR & ADC_SR_EOC));  // Wait for End of Conversion (EOC)

    return ADC1->DR;  // Read ADC result
}

int main(void) {
    ADC1_Init();
	ioInit();
	
    while (1) {
		GPIOA->ODR &= ~(GPIO_ODR_ODR7 | GPIO_ODR_ODR8 | GPIO_ODR_ODR9 | GPIO_ODR_ODR10);
        uint16_t adcValue = ADC1_Read();  // Read ADC value from PA0
		//GPIOA->ODR |= (1 << 7); 
		//GPIOA->ODR |= (1 << 8);
		//GPIOA->ODR |= (1 << 9);
		//GPIOA->ODR |= (1 << 10);
		GPIOA->ODR |= (1 << 7);
		
		if (adcValue < ADC_THRESHOLD_25V) {
			// Turn on LED for 0 to 0.25 Vref (PA7)
			//GPIOA->ODR |= (1 << 7); 
		} else if (adcValue < ADC_THRESHOLD_50V) {
			// Turn on LED for 0.25 Vref to 0.5 Vref (PA8)
			GPIOA->ODR |= (1 << 8);
		} else if (adcValue < ADC_THRESHOLD_75V) {
			// Turn on LED for 0.5 Vref to 0.75 Vref (PA9)
			GPIOA->ODR |= (1 << 9);
		} else {
			// Turn on LED for 0.75 Vref to Vref (PA10)
			GPIOA->ODR |= (1 << 10);
		}
		
		//delay to stabilize readings
        for (volatile int i = 0; i < 100000; i++);
		
	} 
	
}