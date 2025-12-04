#include "stm32f10x.h"
#include "uart.h"
#include "i2c.h"
#include "lcd.h"
#include "timer.h"
#include <stdio.h>
#include <stdbool.h>
#include "dht22.h"
#include "dht22stbl.h"
int count = 0;
void EXTI6_Config(void) {
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;   // Enable GPIOA clock
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;   // Enable Alternate Function IO (AFIO) clock

   // Set PA6 as Input with Pull-up
	GPIOA->CRL &= ~(GPIO_CRL_MODE6);      // Clear MODE6 bits for input mode
	GPIOA->CRL |= GPIO_CRL_CNF6_0;        // Enable pull-down resistor for PA6

    // Configure EXTI6 for Falling Edge Trigger
    AFIO->EXTICR[1] &= ~(AFIO_EXTICR2_EXTI6);  // Clear EXTI6 selection
    AFIO->EXTICR[1] |= AFIO_EXTICR2_EXTI6_PA;  // Select PA6 for EXTI6

    EXTI->IMR |= EXTI_IMR_MR6;   // Enable EXTI6 Interrupt Mask
    EXTI->FTSR |= EXTI_FTSR_TR6; // Falling edge trigger
    EXTI->RTSR &= ~EXTI_RTSR_TR6; // Disable rising edge trigger

    NVIC_EnableIRQ(EXTI9_5_IRQn);  // Enable EXTI Line 5-9 Interrupt
    NVIC_SetPriority(EXTI9_5_IRQn, 1);  // Set priority
}

// EXTI Interrupt Handler
void EXTI9_5_IRQHandler(void) {
    if (EXTI->PR & EXTI_PR_PR6 ) {  // Check if EXTI6 triggered
        EXTI->PR |= EXTI_PR_PR6;  // Clear interrupt flag
		count = 0;
		GPIOA->ODR ^= GPIO_ODR_ODR5;  // Toggle PA5 (LED)
		lcd_put_cur(0, 0);
		lcd_send_string ("INITIALIZING ");
		lcd_loading_bar();
    }
}


//todo make it so that you can still see the temp and humidity with the back light off
//make it so that the you can only turn back on the system from idle mode when it IS in idle mode and not in active mode
//transfer files from this to a project with cleaned up code and documentation
uint8_t Rh_byte1, Rh_byte2, Temp_byte1, Temp_byte2;
uint8_t Rh_byte1_2, Rh_byte2_2, Temp_byte1_2, Temp_byte2_2;
uint16_t SUM, SUM2, RH, RH2, TEMP, TEMP2;
float Temperature = 0;
float Humidity = 0;
uint8_t Presence = 0;
uint8_t Presence2 = 0;
char buffer[50];
bool idle = false;
int main(){
	SysTick_Init();
	GPIO_Config();
	EXTI6_Config();
	tim2_init();
	i2c_init();
	lcd_init ();
	lcd_put_cur(0, 0);
	lcd_send_string ("INITIALIZING ");
    //lcd_put_cur(1, 0);
    //lcd_send_string("numeric 1");
	lcd_loading_bar();
	//delay_ms(1000);
	

	while (1) {
		if(count < 30){
			count++;
		lcd_on();
		DHT22_Start();
		Presence = DHT22_Check_Response();
		Rh_byte1 = DHT22_Read ();
		Rh_byte2 = DHT22_Read ();
		Temp_byte1 = DHT22_Read ();
		Temp_byte2 = DHT22_Read ();
		SUM = DHT22_Read();
				
		DHT22_Stable_Start();
		Presence2 = DHT22_Stable_Check_Response();
		Rh_byte1_2 = DHT22_Stable_Read ();
		Rh_byte2_2 = DHT22_Stable_Read ();
		Temp_byte1_2 = DHT22_Stable_Read ();
		Temp_byte2_2 = DHT22_Stable_Read ();
		SUM2 = DHT22_Stable_Read();

		TEMP = ((Temp_byte1<<8)|Temp_byte2);
		RH = ((Rh_byte1<<8)|Rh_byte2);
		TEMP2 = ((Temp_byte1_2<<8)|Temp_byte2_2);
		RH2 = ((Rh_byte1_2<<8)|Rh_byte2_2);
			
		Temperature = (float) ((TEMP/10.0) + (TEMP2/10.0))/2.0 ;
		Humidity = (float) ((RH/10.0) + (RH2/10.0))/2;

		delay_ms(2000);
			
		Display_Temp(Temperature);
		Display_humid(Humidity);
		}
		else{
			GPIOA->ODR &= ~GPIO_ODR_ODR5;
			lcd_off();
		}
	}
}