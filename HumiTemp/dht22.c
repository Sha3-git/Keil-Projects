#include "dht22.h"
void DHT22_Start(void) {
    //pa1 output
    GPIOA->CRL &= ~(GPIO_CRL_MODE1 | GPIO_CRL_CNF1);  
    GPIOA->CRL |= GPIO_CRL_MODE1_0;
    //pa1 pulled low
    GPIOA->BSRR = GPIO_BSRR_BR1;  
    delay_ms(5); //this delay needs to be wayyyyy longer than the documentation suggests (debugged with oscilloscope)

    
    //pa1 floating input
    GPIOA->CRL &= ~(GPIO_CRL_MODE1 | GPIO_CRL_CNF1);
    GPIOA->CRL |= GPIO_CRL_CNF1_0;
}

uint8_t DHT22_Check_Response(void) {
    //pa1 floating input for sensor reading
    GPIOA->CRL &= ~(GPIO_CRL_MODE1 | GPIO_CRL_CNF1);
    GPIOA->CRL |= GPIO_CRL_CNF1_0; 
    uint8_t Response = 0;
    delay_us(40);  

    if (!(GPIOA->IDR & GPIO_IDR_IDR1)) {//if the pa1 is low i.e no response
        delay_us(80);  
        if (GPIOA->IDR & GPIO_IDR_IDR1) {
            Response = 1;  // pa1 high --> response received
        } else {
            Response = -1;
        }
    }
    //wait for pa1 to go low again
    while (GPIOA->IDR & GPIO_IDR_IDR1);
    return Response;
}

uint8_t DHT22_Read(void) {
    uint8_t i = 0, j;

    for (j = 0; j < 8; j++) {
        while (!(GPIOA->IDR & GPIO_IDR_IDR1)); 
        delay_us(40);
		//convert readings
        if (!(GPIOA->IDR & GPIO_IDR_IDR1)) {
            i &= ~(1 << (7 - j));//0 if low
        } else {
            i |= (1 << (7 - j));//1 if high
        }
        while (GPIOA->IDR & GPIO_IDR_IDR1);
    }
    return i;
}
void Display_Temp (float Temp, bool dark)
{
	char str[20] = {0};
	if(!dark){
		lcd_put_cur(0, 0);
		sprintf (str, "TEMP: %.2f ", Temp);
		lcd_send_string(str);
		lcd_send_string("C    ");
	}else{
		lcd_put_cur_dark(0, 0);
		sprintf (str, "TEMP: %.2f ", Temp);
		lcd_send_string_dark(str);
		lcd_send_string_dark("C    ");
	}
}
void Display_humid (float humid, bool dark)
{
	char str[20] = {0};
	if(!dark){
		lcd_put_cur(1, 0);
		sprintf (str, "HUMI: %.2f ", humid);
		lcd_send_string(str);
		lcd_send_string("%    ");
	}else{
		lcd_put_cur_dark(1, 0);
		sprintf (str, "HUMI: %.2f ", humid);
		lcd_send_string_dark(str);
		lcd_send_string_dark("%    ");
	}
}