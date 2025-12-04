#include "dht22stbl.h"
void DHT22_Stable_Start(void) {
    // Set PA8 as output, 1 MHz speed, push-pull
    GPIOA->CRH &= ~(GPIO_CRH_MODE8 | GPIO_CRH_CNF8);  
    GPIOA->CRH |= GPIO_CRH_MODE8_0;
    
    // Pull PA8 low
    GPIOA->BSRR = GPIO_BSRR_BR1;  
    delay_ms(5); 

    
    // Set PA8 as input (floating input)
    GPIOA->CRH &= ~(GPIO_CRH_MODE8 | GPIO_CRH_CNF8);  // Reset mode and CNF
    GPIOA->CRH |= GPIO_CRH_CNF8_0; // Input floating
}

uint8_t DHT22_Stable_Check_Response(void) {
    // Set DHT22_PIN as input (floating input)
    GPIOA->CRH &= ~(GPIO_CRH_MODE8 | GPIO_CRH_CNF8);  // Reset mode and CNF
    GPIOA->CRH |= GPIO_CRH_CNF8_0;  // Input floating

    uint8_t Response = 0;

    // Wait for 40us
    delay_us(40);  

    // Check if the pin is low
    if (!(GPIOA->IDR & GPIO_IDR_IDR8)) {  // if the pin is low
        // Wait for 80us
        delay_us(80);  

        // Check if the pin is high
        if (GPIOA->IDR & GPIO_IDR_IDR8) {
            Response = 1;  // Response is OK if the pin is high
        } else {
            Response = -1;  // No response
        }
    }

    // Wait for the pin to go low again
    while (GPIOA->IDR & GPIO_IDR_IDR8);  // Wait for pin to go low

    return Response;
}

uint8_t DHT22_Stable_Read(void) {
    uint8_t i = 0, j;

    for (j = 0; j < 8; j++) {
        // Wait for the pin to go high
        while (!(GPIOA->IDR & GPIO_IDR_IDR8));  // Wait for PA8 to be high (DHT22 data pin)

        // Delay for 40us
        delay_us(40);

        // Check if the pin is low
        if (!(GPIOA->IDR & GPIO_IDR_IDR8)) {
            i &= ~(1 << (7 - j));  // Write 0 if the pin is low
        } else {
            i |= (1 << (7 - j));   // Write 1 if the pin is high
        }

        // Wait for the pin to go low
        while (GPIOA->IDR & GPIO_IDR_IDR8);  // Wait for PA1 to be low
    }

    return i;
}