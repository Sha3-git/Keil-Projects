#include "dht22stbl.h"
void DHT22_Stable_Start(void) {
    //pa8 output
    GPIOA->CRH &= ~(GPIO_CRH_MODE8 | GPIO_CRH_CNF8);  
    GPIOA->CRH |= GPIO_CRH_MODE8_0;
    //pa8 pulled low
    GPIOA->BSRR = GPIO_BSRR_BR1;  
    delay_ms(5); 
    //pa8 floating input
    GPIOA->CRH &= ~(GPIO_CRH_MODE8 | GPIO_CRH_CNF8);
    GPIOA->CRH |= GPIO_CRH_CNF8_0;
}

uint8_t DHT22_Stable_Check_Response(void) {
    //pa8 floating input for sensor reading
    GPIOA->CRH &= ~(GPIO_CRH_MODE8 | GPIO_CRH_CNF8);
    GPIOA->CRH |= GPIO_CRH_CNF8_0;

    uint8_t Response = 0;
    delay_us(40);  

 
    if (!(GPIOA->IDR & GPIO_IDR_IDR8)) { //if the pin is low
        // Wait for 80us
        delay_us(80);  

        if (GPIOA->IDR & GPIO_IDR_IDR8) {
            Response = 1; //if pa8 high response received
        } else {
            Response = -1;
        }
    }

    while (GPIOA->IDR & GPIO_IDR_IDR8);//wait for pin to go low again

    return Response;
}

uint8_t DHT22_Stable_Read(void) {
    uint8_t i = 0, j;

    for (j = 0; j < 8; j++) {
        //wait for the pa8 to go high (data outputing from sensor)
        while (!(GPIOA->IDR & GPIO_IDR_IDR8));
        delay_us(40);

        //convert readings to 0 and 1s
        if (!(GPIOA->IDR & GPIO_IDR_IDR8)) {
            i &= ~(1 << (7 - j)); //0 if low
        } else {
            i |= (1 << (7 - j));// i if high
        }

        while (GPIOA->IDR & GPIO_IDR_IDR8);
    }

    return i;
}