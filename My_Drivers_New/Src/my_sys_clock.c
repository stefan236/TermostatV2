
#include "my_sys_clock.h"
#include "my_registers.h"
#include <stdint.h>


volatile uint32_t system_tick = 0;


#define SYSCLK_FREQ  36000000UL
#define APB1_FREQ    18000000UL
#define APB2_FREQ    36000000UL
#define AHB_FREQ     36000000UL

void My_SystemClock_Config(void)
{

    FLASH_ACR &= ~FLASH_ACR_LATENCY_Msk;
    FLASH_ACR |= FLASH_ACR_LATENCY_1 | FLASH_ACR_PRFTBE;


    RCC_CR |= RCC_CR_HSION;
    while (!(RCC_CR & RCC_CR_HSIRDY)) { }


    RCC_CFGR &= ~((0xFU << 18) | (1U << 16));
    RCC_CFGR |= RCC_CFGR_PLLMUL9;


    RCC_CFGR &= ~((0xFU << 4) | (0x7U << 8) | (0x7U << 11));
    RCC_CFGR |= (RCC_CFGR_HPRE_DIV1 | RCC_CFGR_PPRE1_DIV2 | RCC_CFGR_PPRE2_DIV1);


    RCC_CR |= RCC_CR_PLLON;
    while (!(RCC_CR & RCC_CR_PLLRDY)) { }


    RCC_CFGR &= ~(0x3U);
    RCC_CFGR |= RCC_CFGR_SW_PLL;
    while ((RCC_CFGR & (0xCU)) != RCC_CFGR_SWS_PLL) { }


    RCC_AHBENR  |= (RCC_AHBENR_GPIOAEN | RCC_AHBENR_GPIOBEN | RCC_AHBENR_GPIOCEN |
                     RCC_AHBENR_ADC12EN | RCC_AHBENR_ADC34EN);

    RCC_APB2ENR |= RCC_APB2ENR_TIM1EN;
    RCC_APB1ENR |= (RCC_APB1ENR_UART4EN | RCC_APB1ENR_I2C1EN | RCC_APB1ENR_TIM2EN);
    (void)RCC_AHBENR;


    RCC_CFGR2 &= ~(RCC_CFGR2_ADC12PRES_Msk | RCC_CFGR2_ADC34PRES_Msk);
    RCC_CFGR2 |=  (RCC_CFGR2_ADC12PRES_DIV1 | RCC_CFGR2_ADC34PRES_DIV1);


    RCC_CFGR3 &= ~RCC_CFGR3_I2C1SW;


    uint32_t reload = SYSCLK_FREQ / 1000U;
    SYSTICK_RVR = reload - 1U;
    SYSTICK_CVR = 0U;
    SYSTICK_CSR = SYSTICK_CLKSOURCE_AHB | SYSTICK_TICKINT | SYSTICK_ENABLE;
}

void SysTick_Handler(void)
{
    system_tick++;
}

uint32_t GetTick(void)
{
    return system_tick;
}

void DelayMs(uint32_t ms)
{
    uint32_t start = GetTick();
    while ((GetTick() - start) < ms) { }
}

uint32_t Get_APB1_Frequency(void) { return APB1_FREQ; }
uint32_t Get_APB2_Frequency(void) { return APB2_FREQ; }
uint32_t Get_AHB_Frequency(void)  { return AHB_FREQ; }
