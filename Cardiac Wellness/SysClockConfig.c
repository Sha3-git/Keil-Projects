#include "stm32f10x.h"

void SysClockConfig(void) // Set core frequency to 72 MHz
{
    __IO uint32_t StartUpCounter = 0, HSEStatus = 0;

    // Enable HSE (High-Speed External) oscillator
    RCC->CR |= RCC_CR_HSEON;

    // Wait for HSE to become ready
    do
    {
        HSEStatus = RCC->CR & RCC_CR_HSERDY;
        StartUpCounter++;
    } while ((HSEStatus == 0) && (StartUpCounter != 3000));

    if (HSEStatus == RCC_CR_HSERDY)
    {
        // Configure Flash: 2 wait states for 72 MHz operation
        FLASH->ACR |= FLASH_ACR_LATENCY_2;

        // Configure the system clock
        RCC->CFGR |= RCC_CFGR_HPRE_DIV1;  // AHB prescaler = 1
        RCC->CFGR |= RCC_CFGR_PPRE2_DIV1; // APB2 prescaler = 1
        RCC->CFGR |= RCC_CFGR_PPRE1_DIV2; // APB1 prescaler = 2 (APB1 max = 36 MHz)

        // Set PLL source and multiplier (HSE / 1 * 9 = 72 MHz)
        RCC->CFGR |= RCC_CFGR_PLLSRC | RCC_CFGR_PLLMULL9;

        // Enable PLL
        RCC->CR |= RCC_CR_PLLON;
        while (!(RCC->CR & RCC_CR_PLLRDY)); // Wait until PLL is ready

        // Select PLL as the system clock source
        RCC->CFGR &= ~RCC_CFGR_SW;
        RCC->CFGR |= RCC_CFGR_SW_PLL;

        // Wait for PLL to be used as the system clock
        while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL);
    }
    else
    {
        // HSE failed to start, handle error
        while (1);
    }
}
