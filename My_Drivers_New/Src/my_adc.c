
#include "my_adc.h"
#include "my_registers.h"
#include "my_gpio.h"
#include <stdint.h>

#define ADC_TIMEOUT  2000000U // timeout for safety

static inline void adc_delay_cycles(volatile uint32_t n) { while (n--) __asm volatile("nop"); }
/*We declare a static inline function (a function that substitutes it's calling with it's code directly) to create a delay.
  By using assembly code "No Operation" and declaring it as volatile we make sure that the compiler doesn't interfere in this
  section of code to modify it and the cpu just waits for the time to pass*/


#define ADC34_COMMON_BASE   0x50000700UL //location in memory for the base of ADC34
#define ADC34_CCR           (*(volatile uint32_t *)(ADC34_COMMON_BASE + 0x08U)) /*location in memory for ADC34 common control
                                                                                  register*/
#define ADC_CCR_CKMODE_Pos  16U // mask for bit 16 of the CCR register
#define ADC_CCR_CKMODE_Msk  (0x3U << ADC_CCR_CKMODE_Pos) // mask for ADC_CCR register with '11' on bits 16-17
#define ADC_CCR_CKMODE_ASYNC (0x0U << ADC_CCR_CKMODE_Pos) //mask for ADC_CCR register with '00' on bits 16-17
#define ADC_CCR_CKMODE_SYNC_DIV1 (0x1U << ADC_CCR_CKMODE_Pos) //mask for ADC_CCR register with '01' on bits 16-17
/*all of the above defines are different settings for the same section of the ADC34_CCR register, the section in question is
  the CKMODE (clock mode) section and the pair of bits stand for: - '00'= CK_ADCx (x=123) (Asynchronous clock mode)
                                                                  - '01'=  HCLK/1 (Synchronous clock mode). This configuration
                                                                  must be enabled only if the AHB
                                                                  clock prescaler is set to 1 (HPRE[3:0] = 0xxx in
                                                                  RCC_CFGR register) and if the system clock
                                                                  has a 50% duty cycle. */


static void ADC3_SetSampleTime(uint8_t ch, uint32_t smp)
{
    if (ch < 10U) {
        uint32_t shift = (ch * 3U); // creating a variable for the bit location of every channel
        ADC3_SMPR1 &= ~(0x7U << shift); //clearing the 3 bits responsible for the selected channel
        ADC3_SMPR1 |=  ((smp & 0x7U) << shift); // putting in the 3 bits our constant, 'smp' = '111' for 601.5 ADC clock cycles
    } else {
        uint32_t shift = ((ch - 10U) * 3U);
        ADC3_SMPR2 &= ~(0x7U << shift);
        ADC3_SMPR2 |=  ((smp & 0x7U) << shift);
    }
}
/*in our case, the channel used is channel 1 for 'ADC3_IN1' and we determine the sampling time by how big is the impedance in
  the circuit. In our case, using a 10Kohm NTC with a voltage divider ST recommends using the highest sample time */


void ADC3_Init(void)
{
    volatile uint32_t tmp;
    uint32_t to;

    /* enable clock for port B and for adc34 */
    RCC_AHBENR |= (RCC_AHBENR_GPIOBEN | RCC_AHBENR_ADC34EN);
    tmp = RCC_AHBENR; (void)tmp; // dummy read for safety


    GPIOB_MODER &= ~(0x3U << (1U * 2U)); //clear bits for PB1
    GPIOB_MODER |=  (0x3U << (1U * 2U)); //put PB1 in analog mode
    GPIOB_PUPDR &= ~(0x3U << (1U * 2U)); //no pull-up or pull-down


    ADC34_CCR &= ~ADC_CCR_CKMODE_Msk; //clear bits 16-17 of the ADC34_CCR register
    ADC34_CCR |=  ADC_CCR_CKMODE_SYNC_DIV1; //putting ADC34 in synchronous mode with AHB1 at 36MHz


    ADC3_CR &= ~ADC_CR_DEEPPWD; //clearing bit 29 (deep power down)
    ADC3_CR |=  ADC_CR_ADVREGEN; // adc voltage regulator enabled
    /*the pair is named ADVREGEN[1:0] where the 29th bit is initialized as '1' at reset and to enable the voltage regulator
      we must first set the DEEPPWD bit to '0' */
    adc_delay_cycles(400U);  /* >10us delay as for reference manual instructions for timing after turning the voltage regulator
    on. The 400 number comes from the processor frequency of 36MHz. 1/36000000=27.7 ns= 0.027us, we need at least 10 us so
    0.027*n=10, n=370  */


    if (ADC3_CR & ADC_CR_ADEN) {
        ADC3_CR |= ADC_CR_ADDIS;
        to = ADC_TIMEOUT;
        while ((ADC3_CR & ADC_CR_ADEN) && --to) {}
    }
   /*the if statement from above has the job to disable the ADC, because in the reference manual ST says that the ADC must be
     disabled before further calibration. if the ADC_CR_ADEN bit is '1' we set the ADC_CR_ADDIS bit to '1' to disable the ADC
     and wait for the ADEN bit to turn 0 with a given reasonable timeout*/
    ADC3_CR |= ADC_CR_ADCAL; //start adc calibration
    to = ADC_TIMEOUT;
    while ((ADC3_CR & ADC_CR_ADCAL) && --to) {} //verify adc calibration


    ADC3_CFGR = 0; //initialize the entire configuration register to a known state, '0'
    ADC3_SetSampleTime(1U, ADC_SMPR_SMP_601CYCLES); //call of function for sample time, channel 1 and sample time 601.5


    ADC3_SQR1 &= ~(ADC_SQR1_L_Msk | ADC_SQR1_SQ1_Msk); //clearing the sections 'L' and 'SQ1' / +we need L as '0000' for 1 conv
    ADC3_SQR1 |= ((1U << ADC_SQR1_SQ1_Pos) & ADC_SQR1_SQ1_Msk); //isolating the SQ1 section and initializing it with '00001'
  /*bits 3:0 must be set to '0000' for 1 conversion and we set the SQ1 to '1' because is the first and only conversion */

    ADC3_ISR = (ADC_ISR_ADRDY | ADC_ISR_EOC | ADC_ISR_EOS); // clear bits ADRDY EOC and EOS
    ADC3_CR  |= ADC_CR_ADEN; // adc enable control
    to = ADC_TIMEOUT;
    while (!(ADC3_ISR & ADC_ISR_ADRDY) && --to) {} //timeout for making sure ADC3_ISR bit ADRDY is '1' set by hardware
    if (ADC3_ISR & ADC_ISR_ADRDY) ADC3_ISR = ADC_ISR_ADRDY; //clear the initialization flag for later real use



}



uint32_t ADC3_Read(void)
{
    uint32_t to;

    ADC3_CR |= ADC_CR_ADSTART;  // start conversion
    to = ADC_TIMEOUT;
    while (!(ADC3_ISR & ADC_ISR_EOC) && --to) {} //wait for end of conversion

    if (!(ADC3_ISR & ADC_ISR_EOC))
        return 0U;

    uint32_t val = ADC3_DR & 0x0000FFFFU; //return data from data register
    ADC3_ISR = (ADC_ISR_EOC | ADC_ISR_EOS); //end of conversion and end of sequence



    return val;
}



uint32_t ADC3_ReadAvg(uint8_t samples) //function for an average value read by the adc to eliminate noise
{
    if (samples == 0) samples = 1;
    uint32_t acc = 0;
    for (uint8_t i = 0; i < samples; i++)
        acc += ADC3_Read();
    return acc / samples;
}
