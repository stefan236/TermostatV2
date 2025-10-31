
#include "my_tim1.h"
#include "my_registers.h"
#include <stdint.h>


static int16_t previous_count = 0;


void Encoder_TIM1_Init(void)
{

    RCC_AHBENR  |= (RCC_AHBENR_GPIOAEN | RCC_AHBENR_GPIOCEN);
    RCC_APB2ENR |= RCC_APB2ENR_TIM1EN;
    (void)RCC_AHBENR;


    GPIOC_MODER  &= ~(3U << (0U * 2U));
    GPIOC_MODER  |=  (2U << (0U * 2U));
    GPIOC_AFRL   &= ~(0xFU << (0U * 4U));
    GPIOC_AFRL   |=  (2U  << (0U * 4U));
    GPIOC_PUPDR  &= ~(3U << (0U * 2U));
    GPIOC_PUPDR  |=  (1U << (0U * 2U));


    GPIOA_MODER  &= ~(3U << (9U * 2U));
    GPIOA_MODER  |=  (2U << (9U * 2U));
    GPIOA_AFRH   &= ~(0xFU << ((9U - 8U) * 4U));
    GPIOA_AFRH   |=  (6U  << ((9U - 8U) * 4U));
    GPIOA_PUPDR  &= ~(3U << (9U * 2U));
    GPIOA_PUPDR  |=  (1U << (9U * 2U));


    TIM1_CR1  &= ~TIM_CR1_CEN;
    TIM1_PSC   = 0U;
    TIM1_ARR   = 0xFFFFU;


    TIM1_CCMR1  = 0U;
    TIM1_CCMR1 |= (TIM_CCMR1_CC1S_TI1 | TIM_CCMR1_CC2S_TI2 |
                   TIM_CCMR1_IC1F_FDTS_N8 | TIM_CCMR1_IC2F_FDTS_N8);


    TIM1_CCER   = 0U;
    TIM1_CCER  |= (TIM_CCER_CC1E | TIM_CCER_CC2E);


    TIM1_SMCR  &= ~(0x7U);
    TIM1_SMCR  |= TIM_SMCR_SMS_ENCODER3;

    TIM1_CNT    = 0U;
    TIM1_CR1   |= TIM_CR1_CEN;

    previous_count = 0;
}


int16_t Encoder_GetCount(void)
{
    return (int16_t)TIM1_CNT;
}

void Encoder_ResetCount(void)
{
    TIM1_CNT = 0U;
    previous_count = 0;
}

void Encoder_SetCount(int16_t count)
{
    TIM1_CNT = (uint16_t)count;
    previous_count = count;
}

int8_t Encoder_GetDirection(void)
{
    int16_t current = Encoder_GetCount();
    int8_t dir = 0;

    if (current > previous_count)
        dir = 1;
    else if (current < previous_count)
        dir = -1;

    previous_count = current;
    return dir;
}
