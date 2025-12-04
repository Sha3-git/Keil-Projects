#include "dht22.h"
void DHT22_Start(void) {
    // Set PA1 as output, 1 MHz speed, push-pull
    GPIOA->CRL &= ~(GPIO_CRL_MODE1 | GPIO_CRL_CNF1);  
    GPIOA->CRL |= GPIO_CRL_MODE1_0;
    
    // Pull PA1 low
    GPIOA->BSRR = GPIO_BSRR_BR1;  
    delay_ms(5); //this delay needs to be wayyyyy longer than the documentation suggests (debugged with oscilloscope)

    
    // Set PA1 as input (floating input)
    GPIOA->CRL &= ~(GPIO_CRL_MODE1 | GPIO_CRL_CNF1);  // Reset mode and CNF
    GPIOA->CRL |= GPIO_CRL_CNF1_0; // Input floating
}

uint8_t DHT22_Check_Response(void) {
    // Set DHT22_PIN as input (floating input)
    GPIOA->CRL &= ~(GPIO_CRL_MODE1 | GPIO_CRL_CNF1);  // Reset mode and CNF
    GPIOA->CRL |= GPIO_CRL_CNF1_0;  // Input floating

    uint8_t Response = 0;

    // Wait for 40us
    delay_us(40);  

    // Check if the pin is low
    if (!(GPIOA->IDR & GPIO_IDR_IDR1)) {  // if the pin is low
        // Wait for 80us
        delay_us(80);  

        // Check if the pin is high
        if (GPIOA->IDR & GPIO_IDR_IDR1) {
            Response = 1;  // Response is OK if the pin is high
        } else {
            Response = -1;  // No response
        }
    }

    // Wait for the pin to go low again
    while (GPIOA->IDR & GPIO_IDR_IDR1);  // Wait for pin to go low

    return Response;
}

uint8_t DHT22_Read(void) {
    uint8_t i = 0, j;

    for (j = 0; j < 8; j++) {
        // Wait for the pin to go high
        while (!(GPIOA->IDR & GPIO_IDR_IDR1));  // Wait for PA1 to be high (DHT22 data pin)

        // Delay for 40us
        delay_us(40);

        // Check if the pin is low
        if (!(GPIOA->IDR & GPIO_IDR_IDR1)) {
            i &= ~(1 << (7 - j));  // Write 0 if the pin is low
        } else {
            i |= (1 << (7 - j));   // Write 1 if the pin is high
        }

        // Wait for the pin to go low
        while (GPIOA->IDR & GPIO_IDR_IDR1);  // Wait for PA1 to be low
    }

    return i;
}
void Display_Temp (float Temp)
{
	char str[20] = {0};
	lcd_put_cur(0, 0);
	sprintf (str, "TEMP: %.2f ", Temp);
	lcd_send_string(str);
	lcd_send_data('C');
}
void Display_humid (float humid)
{
	char str[20] = {0};
	lcd_put_cur(1, 0);
	sprintf (str, "HUMI: %.2f ", humid);
	lcd_send_string(str);
	lcd_send_data('%');
}