#include "stm32f10x.h"
#include "gpio.h"
#include "i2c.h"
#include "lcd.h"
#include "timer.h"
#include <stdio.h>
#include <stdbool.h>
#include "dht22.h"
#include "dht22stbl.h"
int count = 0;
bool idle = false;
bool menu = false;
int humidity_threshold = 0;
bool pressed = false;
bool startup = true;
void EXTI6_Config(void) {
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN; //gpio a clock enable
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;//afio clock enable

   //pa6 input mode piulled down
	GPIOA->CRL &= ~(GPIO_CRL_MODE6);      
	GPIOA->CRL |= GPIO_CRL_CNF6_0;        

    AFIO->EXTICR[1] &= ~(AFIO_EXTICR2_EXTI6);  
    AFIO->EXTICR[1] |= AFIO_EXTICR2_EXTI6_PA;//use pa6 for enti6 interrupt
    EXTI->IMR |= EXTI_IMR_MR6; //enable interrupt mask
    EXTI->FTSR |= EXTI_FTSR_TR6; //use falling edge trigger
    EXTI->RTSR &= ~EXTI_RTSR_TR6;//no rising edge trigger
    NVIC_EnableIRQ(EXTI9_5_IRQn); //enable line 9-5 interrupt
    NVIC_SetPriority(EXTI9_5_IRQn, 1); //priority setting
}
void EXTI9_5_IRQHandler(void) {

	if (EXTI->PR & EXTI_PR_PR6) {//check if exti triggered
        EXTI->PR |= EXTI_PR_PR6;  //clear interrupt flag
		pressed = true;
	}
	
	    if (pressed && !startup) {
        delay_ms(50);
        if (!(GPIOA->IDR & GPIO_IDR_IDR6)) {//wait for button release
            while (!(GPIOA->IDR & GPIO_IDR_IDR6));
            if (idle) {
                idle = false;
                count = 0;
                GPIOA->ODR ^= GPIO_ODR_ODR5;
                lcd_on();
				delay_ms(100);
            } else if (!idle && !menu) {
                menu = true;
                lcd_put_cur(0, 0);
                lcd_send_string("Humidifier menu");
                lcd_put_cur(1, 0);
                lcd_send_string("Press to Adjust");
                delay_ms(500);
            } else if (menu) {
                humidity_threshold += 10;
                if (humidity_threshold > 40) humidity_threshold = 0;

                char str[20] = {0};
                sprintf(str, "Threshold: %d%%", humidity_threshold);
                lcd_put_cur(1, 0);
                lcd_send_string("                ");
                lcd_put_cur(1, 0);
                lcd_send_string(str);
                delay_ms(200);
				menu = false;
            }
        }
        pressed = false;
    }

		
}

uint8_t Rh_byte1, Rh_byte2, Temp_byte1, Temp_byte2;
uint8_t Rh_byte1_2, Rh_byte2_2, Temp_byte1_2, Temp_byte2_2;
uint16_t SUM, SUM2, RH, RH2, TEMP, TEMP2;
float Temperature = 0;
float Humidity = 0;
uint8_t Presence = 0;
uint8_t Presence2 = 0;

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

	while (1) {
		count++;
		//lcd_on();
		DHT22_Start();
		startup = false;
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
			
		Display_Temp(Temperature, idle);
		Display_humid(Humidity, idle);
		if(Humidity < humidity_threshold){
			GPIOA->ODR |= GPIO_ODR_ODR4;
		}else{
			GPIOA->ODR &= ~GPIO_ODR_ODR4;
		}
		if(count >= 30){
			GPIOA->ODR &= ~GPIO_ODR_ODR5;
			idle = true;
			lcd_off();
		}
	}
}