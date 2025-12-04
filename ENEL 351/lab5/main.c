#include "stm32f10x.h"

void pwminit(void) {
    // Enable GPIOA and AFIO
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_AFIOEN;
    // configure PA6 as Alternate Function Push-Pull (AFIO)
    GPIOA->CRL |= GPIO_CRL_CNF6_1 | GPIO_CRL_MODE6_1 | GPIO_CRL_MODE6_0;
    GPIOA->CRL &= ~GPIO_CRL_CNF6_0;
    // enable Timer 3 clock
    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
    // configure Timer 3 for PWM Mode 1 on Channel 1
    TIM3->CR1 = 0;                  
    TIM3->CR1 |= TIM_CR1_ARPE;       // enable autoReload preload

    TIM3->CCMR1 |= TIM_CCMR1_OC1M_2 | TIM_CCMR1_OC1M_1; // PWM mode 1
    TIM3->CCMR1 |= TIM_CCMR1_OC1PE | TIM_CCMR1_OC1FE;   // Preload Enable, Fast Enable
    TIM3->CCER |= TIM_CCER_CC1E;      // Enable CH1

    // timer prescaler --> 72MHz / 720 = 100 kHz (1 count = 10µs)
    TIM3->PSC = 720 - 1;   
    // Set PWM Period: 10ms = 1000 counts (ARR = 999)
    TIM3->ARR = 999;   
    // 50 dury
    TIM3->CCR1 = 500;  

    // enamble timer 3
    TIM3->EGR |= TIM_EGR_UG;    // update time event
    TIM3->CR1 |= TIM_CR1_CEN;
}
void userButtonInit(void) {
    RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;

    //pc13 as Input with Pull-Up
    GPIOC->CRH &= ~GPIO_CRH_MODE13;  // mode (00)
    GPIOC->CRH |= GPIO_CRH_CNF13_1;  // floating input
    GPIOC->CRH &= ~GPIO_CRH_CNF13_0;
}


void change_duty(uint16_t newDuty) {
    TIM3->CCR1 = newDuty; 
}

void update(void) {
    static uint16_t duty_cycle = 500;  // Start at 50%

    // check if button is pressed (active-low)
    if (!(GPIOC->IDR & GPIO_IDR_IDR13)) {  
        if (duty_cycle < 990) {  
            duty_cycle += 100;  // increase by 10%
        } else {
            duty_cycle = 100;   // wrap around to 10%
        }

        change_duty(duty_cycle);
        
        //debouncing
        for (volatile int i = 0; i < 500000; i++);
    }
}

int main(void) {
    pwminit();     
    userButtonInit(); 

    while (1) {
        update();  // check button and update duty cycle
    }
}
