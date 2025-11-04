
#include "my_tim1.h"
#include "my_registers.h"
#include <stdint.h>

/*TIM1 used in encoder mode: PC0 as TIM1_CH1 and PA9 as TIM1_CH2*/
static int16_t previous_count = 0;


void Encoder_TIM1_Init(void)
{

    RCC_AHBENR  |= (RCC_AHBENR_GPIOAEN | RCC_AHBENR_GPIOCEN); //enable clock for port A and port C
    RCC_APB2ENR |= RCC_APB2ENR_TIM1EN; //enable clock for TIM1
    (void)RCC_AHBENR; //dummy read for safety

    /*Set pin PC0 in alternate function mode, AF2 */
    GPIOC_MODER  &= ~(3U << (0U * 2U));
    GPIOC_MODER  |=  (2U << (0U * 2U));
    GPIOC_AFRL   &= ~(0xFU << (0U * 4U));
    GPIOC_AFRL   |=  (2U  << (0U * 4U));
    GPIOC_PUPDR  &= ~(3U << (0U * 2U));
    GPIOC_PUPDR  |=  (1U << (0U * 2U));

    /*Set pin PA9 in alternate function mode, AF6 */
    GPIOA_MODER  &= ~(3U << (9U * 2U));
    GPIOA_MODER  |=  (2U << (9U * 2U));
    GPIOA_AFRH   &= ~(0xFU << ((9U - 8U) * 4U));
    GPIOA_AFRH   |=  (6U  << ((9U - 8U) * 4U));
    GPIOA_PUPDR  &= ~(3U << (9U * 2U));
    GPIOA_PUPDR  |=  (1U << (9U * 2U));


    TIM1_CR1  &= ~TIM_CR1_CEN; //counter disabled (getting the bit to a known state before initialization)
    TIM1_PSC   = 0U; //prescaler 0 at reset
    TIM1_ARR   = 0xFFFFU; // FFFF is not a set value, it is the reset state


    TIM1_CCMR1  = 0U; //reset value for capture/compare mode register [non-alternate]-input mode
    TIM1_CCMR1 |= (TIM_CCMR1_CC1S_TI1 | TIM_CCMR1_CC2S_TI2 |
                   TIM_CCMR1_IC1F_FDTS_N8 | TIM_CCMR1_IC2F_FDTS_N8);
    /*CCIS set as channel set to input TIM1, 0011 on bit 4 Toggle - OC1REF toggles when TIMx_CNT=TIMx_CCR1.,
      bit 8 :01: CC2 channel is configured as input, IC2 is mapped on TI2  */

    TIM1_CCER   = 0U; //reset value
    TIM1_CCER  |= (TIM_CCER_CC1E | TIM_CCER_CC2E); //capture mode enabled and


    TIM1_SMCR  &= ~(0x7U); //0100: Reset Mode - Rising edge of the selected trigger input (TRGI) reinitializes the counter
                           //and generates an update of the registers.
    TIM1_SMCR  |= TIM_SMCR_SMS_ENCODER3; //0011: Encoder mode 3 - Counter counts up/down on both TI1FP1 and TI2FP2 edges
                                         // depending on the level of the other input

    TIM1_CNT    = 0U;// reset value for register
    TIM1_CR1   |= TIM_CR1_CEN; // counter enabled

    previous_count = 0; //set count to 0
}


int16_t Encoder_GetCount(void)
{
    return (int16_t)TIM1_CNT; //return count from CNT register
}

void Encoder_ResetCount(void)
{                               //reset count
    TIM1_CNT = 0U;
    previous_count = 0;
}

void Encoder_SetCount(int16_t count)
{                               //set count
    TIM1_CNT = (uint16_t)count;
    previous_count = count;
}

int8_t Encoder_GetDirection(void)
{                              //get direction of encoder rotation (count increases for rotation from left to right)
    int16_t current = Encoder_GetCount();
    int8_t dir = 0;

    if (current > previous_count)
        dir = 1;
    else if (current < previous_count)
        dir = -1;

    previous_count = current;
    return dir;
}
