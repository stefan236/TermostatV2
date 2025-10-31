#include "my_pwm.h"
#include "my_registers.h"
#include "my_sys_clock.h"
#include <stdint.h>
/*the PWM follows the upcoming rule: the TIM2 clock  at 36MHz, after we deduce a ARR value the ARR behaves like a toggle along
  side the duty-cycle. If the ARR for 38KHz is 900 for example and the duty-cycle is 50% the clock will start counting in the
  CNT register, when it has reached the ARR value the line will be pulled high and the clock reset until reaching again ARR
  and pulling the line low. */
/* Initialize TIM2 CH4 on PB11, ~38kHz, 50% duty */
void IR_PWM_Init(void)
{

    RCC_AHBENR  |= RCC_AHBENR_GPIOBEN; //enable clock for PB11-output pin
    RCC_APB1ENR |= RCC_APB1ENR_TIM2EN; //enable clock for tim2
    (void)RCC_AHBENR; //dummy read for safety


    GPIOB_MODER &= ~(3U << (11U * 2U));// clean bits 22 and 23 for pin PB11
    GPIOB_MODER |=  (2U << (11U * 2U));//putting PB11 in alternate function mode

    GPIOB_AFRH  &= ~(0xFU << ((11U - 8U) * 4U));
    GPIOB_AFRH  |=  (0x1U << ((11U - 8U) * 4U)); //AF1

    GPIOB_OSPEEDR &= ~(3U << (11U * 2U));
    GPIOB_OSPEEDR |=  (3U << (11U * 2U)); //speed-high

    GPIOB_PUPDR &= ~(3U << (11U * 2U)); //no pull-up/ pull-down


    const uint32_t f_pwm = 38000UL; //wanted transmission frequency
    uint32_t timclk = Get_APB1_Frequency() * 2UL; //set variable to 36MHz (TIM2 clock)
    if (timclk == 0) timclk = 36000000UL; // fallback

    uint32_t arr = (timclk + (f_pwm/2U)) / f_pwm; /*variable for ARR register (auto reload register- the value at which the
                                                    timer resets) formula deduced from reference manual */
    if (arr == 0U) arr = 1U; //if one variable from the formula receives an error and arr =0 we force set it to '1' to make
                             //sure that if we later subtract '1' from it we wouldn't face problems with negative integers
    arr = arr - 1U; /* ARR = N-1 */


    TIM2_CR1 = 0U;          /* reset control */
    TIM2_PSC = 0U;          /* prescaler = 0 for better resolution, if the PSC would have been 35 for example the new arr
                               would have become a lot smaller */
    TIM2_ARR = arr;
    TIM2_CCR4 = (arr + 1U) / 2U; /* 50% duty cycle (50% high 50% low) */


    TIM2_CCMR2 &= ~(0xFFU << 8); //clear bits
    TIM2_CCMR2 |= (TIM_CCMR2_OC4M_PWM1 | TIM_CCMR2_OC4PE); //pwm  mode 1 and preload enable

    /* 6) enable preload for ARR */
    TIM2_CR1 |= TIM_CR1_ARPE;

    /* 7) enable capture/compare on CH4, active high */
    TIM2_CCER &= ~(1U << 13); /* clear CC4P (polarity) -> active high */
    TIM2_CCER |= TIM_CCER_CC4E; /* enable output */

    /* 8) generate update to load shadow registers */
    TIM2_EGR = TIM_EGR_UG;


}


void IR_PWM_Enable(void)
{

    TIM2_EGR = TIM_EGR_UG; //generate event
    TIM2_CR1 |= TIM_CR1_CEN; //counter enable
}


void IR_PWM_Disable(void)
{
    TIM2_CR1 &= ~TIM_CR1_CEN; //counter disable
}


void IR_SendPulse(uint32_t duration_ms)
{
    IR_PWM_Enable();
    DelayMs(duration_ms);
    IR_PWM_Disable();
}


void IR_SendBit(uint8_t bit)
{
    if (bit)
    {

        IR_PWM_Enable();
        DelayMs(1);
        IR_PWM_Disable();
    }

}
