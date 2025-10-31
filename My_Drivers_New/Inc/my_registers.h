#ifndef INC_MY_REGISTERS_H
#define INC_MY_REGISTERS_H

#include <stdint.h>


#define RCC_BASE           0x40021000UL
#define RCC_CR             (*(volatile uint32_t *)(RCC_BASE + 0x00U))
#define RCC_CFGR           (*(volatile uint32_t *)(RCC_BASE + 0x04U))
#define RCC_CFGR2          (*(volatile uint32_t *)(RCC_BASE + 0x2CU))
#define RCC_CFGR3          (*(volatile uint32_t *)(RCC_BASE + 0x30U))
#define RCC_AHBENR         (*(volatile uint32_t *)(RCC_BASE + 0x14U))
#define RCC_APB2ENR        (*(volatile uint32_t *)(RCC_BASE + 0x18U))
#define RCC_APB1ENR        (*(volatile uint32_t *)(RCC_BASE + 0x1CU))


#define RCC_CR_HSION       (1U << 0)
#define RCC_CR_HSIRDY      (1U << 1)
#define RCC_CR_HSEON       (1U << 16)
#define RCC_CR_HSERDY      (1U << 17)
#define RCC_CR_PLLON       (1U << 24)
#define RCC_CR_PLLRDY      (1U << 25)


#define RCC_CFGR_SW_PLL        (0x2U << 0)
#define RCC_CFGR_SWS_PLL       (0x2U << 2)


#define RCC_CFGR_HPRE_DIV1     (0x0U << 4)
#define RCC_CFGR_PPRE1_DIV1    (0x0U << 8)
#define RCC_CFGR_PPRE1_DIV2    (0x4U << 8)
#define RCC_CFGR_PPRE2_DIV1    (0x0U << 11)


#define RCC_CFGR_PLLSRC_HSE_PREDIV (1U << 16)

#define RCC_CFGR_PLLMUL9       (0x7U << 18)


#define RCC_CFGR2_PREDIV_Pos   0U
#define RCC_CFGR2_PREDIV_Msk   (0xFU << RCC_CFGR2_PREDIV_Pos)
#define RCC_CFGR2_PREDIV_DIV1  (0x0U << RCC_CFGR2_PREDIV_Pos)
#define RCC_CFGR2_PREDIV_DIV2  (0x1U << RCC_CFGR2_PREDIV_Pos)

#define RCC_CFGR2_ADC34PRES_Pos 8U
#define RCC_CFGR2_ADC34PRES_Msk (0xFU << RCC_CFGR2_ADC34PRES_Pos)
#define RCC_CFGR2_ADC34PRES_DIV1  (0x0U << RCC_CFGR2_ADC34PRES_Pos)


#define RCC_CFGR3_I2C1SW       (1U << 4)



#define RCC_AHBENR_GPIOAEN     (1U << 17)
#define RCC_AHBENR_GPIOBEN     (1U << 18)
#define RCC_AHBENR_GPIOCEN     (1U << 19)
#define RCC_AHBENR_GPIODEN     (1U << 20)
#define RCC_AHBENR_GPIOEEN     (1U << 21)

#define RCC_AHBENR_IOPBEN      RCC_AHBENR_GPIOBEN

#define RCC_APB1ENR_TIM2EN     (1U << 0)
#define RCC_APB1ENR_UART4EN    (1U << 19)
#define RCC_APB1ENR_I2C1EN     (1U << 21)


#define RCC_APB2ENR_TIM1EN     (1U << 11)
#define RCC_AHBENR_ADC12EN   (1U << 28)
#define RCC_AHBENR_ADC34EN   (1U << 29)



#define FLASH_BASE             0x40022000UL
#define FLASH_ACR              (*(volatile uint32_t *)(FLASH_BASE + 0x00U))
#define FLASH_ACR_LATENCY_Pos  0
#define FLASH_ACR_LATENCY_Msk  (0x7U << FLASH_ACR_LATENCY_Pos)
#define FLASH_ACR_LATENCY_1    (1U << FLASH_ACR_LATENCY_Pos)
#define FLASH_ACR_PRFTBE       (1U << 4)


#define SYSTICK_BASE           0xE000E010UL
#define SYSTICK_CSR            (*(volatile uint32_t *)(SYSTICK_BASE + 0x00U))
#define SYSTICK_RVR            (*(volatile uint32_t *)(SYSTICK_BASE + 0x04U))
#define SYSTICK_CVR            (*(volatile uint32_t *)(SYSTICK_BASE + 0x08U))
#define SYSTICK_CLKSOURCE_AHB  (1U << 2)
#define SYSTICK_TICKINT        (1U << 1)
#define SYSTICK_ENABLE         (1U << 0)


#define GPIOA_BASE      0x48000000UL
#define GPIOB_BASE      0x48000400UL
#define GPIOC_BASE      0x48000800UL
#define GPIOD_BASE      0x48000C00UL
#define GPIOE_BASE      0x48001000UL

#define MODER_OFFSET    0x00U
#define OTYPER_OFFSET   0x04U
#define OSPEEDR_OFFSET  0x08U
#define PUPDR_OFFSET    0x0CU
#define IDR_OFFSET      0x10U
#define ODR_OFFSET      0x14U
#define BSRR_OFFSET     0x18U
#define AFRL_OFFSET     0x20U
#define AFRH_OFFSET     0x24U


#define GPIOA_MODER     (*(volatile uint32_t *)(GPIOA_BASE + MODER_OFFSET))
#define GPIOA_OTYPER    (*(volatile uint32_t *)(GPIOA_BASE + OTYPER_OFFSET))
#define GPIOA_OSPEEDR   (*(volatile uint32_t *)(GPIOA_BASE + OSPEEDR_OFFSET))
#define GPIOA_PUPDR     (*(volatile uint32_t *)(GPIOA_BASE + PUPDR_OFFSET))
#define GPIOA_IDR       (*(volatile uint32_t *)(GPIOA_BASE + IDR_OFFSET))
#define GPIOA_ODR       (*(volatile uint32_t *)(GPIOA_BASE + ODR_OFFSET))
#define GPIOA_BSRR      (*(volatile uint32_t *)(GPIOA_BASE + BSRR_OFFSET))
#define GPIOA_AFRL      (*(volatile uint32_t *)(GPIOA_BASE + AFRL_OFFSET))
#define GPIOA_AFRH      (*(volatile uint32_t *)(GPIOA_BASE + AFRH_OFFSET))

#define GPIOB_MODER     (*(volatile uint32_t *)(GPIOB_BASE + MODER_OFFSET))
#define GPIOB_OTYPER    (*(volatile uint32_t *)(GPIOB_BASE + OTYPER_OFFSET))
#define GPIOB_OSPEEDR   (*(volatile uint32_t *)(GPIOB_BASE + OSPEEDR_OFFSET))
#define GPIOB_PUPDR     (*(volatile uint32_t *)(GPIOB_BASE + PUPDR_OFFSET))
#define GPIOB_IDR       (*(volatile uint32_t *)(GPIOB_BASE + IDR_OFFSET))
#define GPIOB_ODR       (*(volatile uint32_t *)(GPIOB_BASE + ODR_OFFSET))
#define GPIOB_BSRR      (*(volatile uint32_t *)(GPIOB_BASE + BSRR_OFFSET))
#define GPIOB_AFRL      (*(volatile uint32_t *)(GPIOB_BASE + AFRL_OFFSET))
#define GPIOB_AFRH      (*(volatile uint32_t *)(GPIOB_BASE + AFRH_OFFSET))

#define GPIOC_MODER     (*(volatile uint32_t *)(GPIOC_BASE + MODER_OFFSET))
#define GPIOC_OTYPER    (*(volatile uint32_t *)(GPIOC_BASE + OTYPER_OFFSET))
#define GPIOC_OSPEEDR   (*(volatile uint32_t *)(GPIOC_BASE + OSPEEDR_OFFSET))
#define GPIOC_PUPDR     (*(volatile uint32_t *)(GPIOC_BASE + PUPDR_OFFSET))
#define GPIOC_IDR       (*(volatile uint32_t *)(GPIOC_BASE + IDR_OFFSET))
#define GPIOC_ODR       (*(volatile uint32_t *)(GPIOC_BASE + ODR_OFFSET))
#define GPIOC_BSRR      (*(volatile uint32_t *)(GPIOC_BASE + BSRR_OFFSET))
#define GPIOC_AFRL      (*(volatile uint32_t *)(GPIOC_BASE + AFRL_OFFSET))
#define GPIOC_AFRH      (*(volatile uint32_t *)(GPIOC_BASE + AFRH_OFFSET))


#define GPIO_MODER_OFFSET    MODER_OFFSET
#define GPIO_OTYPER_OFFSET   OTYPER_OFFSET
#define GPIO_OSPEEDR_OFFSET  OSPEEDR_OFFSET
#define GPIO_PUPDR_OFFSET    PUPDR_OFFSET
#define GPIO_ODR_OFFSET      ODR_OFFSET
#define GPIO_BSRR_OFFSET     BSRR_OFFSET

#define TIM1_BASE       0x40012C00UL
#define TIM1_CR1        (*(volatile uint32_t *)(TIM1_BASE + 0x00U))
#define TIM1_SMCR       (*(volatile uint32_t *)(TIM1_BASE + 0x08U))
#define TIM1_CCMR1      (*(volatile uint32_t *)(TIM1_BASE + 0x18U))
#define TIM1_CCER       (*(volatile uint32_t *)(TIM1_BASE + 0x20U))
#define TIM1_CNT        (*(volatile uint32_t *)(TIM1_BASE + 0x24U))
#define TIM1_PSC        (*(volatile uint32_t *)(TIM1_BASE + 0x28U))
#define TIM1_ARR        (*(volatile uint32_t *)(TIM1_BASE + 0x2CU))
#define TIM_CR1_ARPE (1U << 7)


#define TIM2_BASE       0x40000000UL
#define TIM2_CR1        (*(volatile uint32_t *)(TIM2_BASE + 0x00U))
#define TIM2_EGR        (*(volatile uint32_t *)(TIM2_BASE + 0x14U))
#define TIM2_CCMR1      (*(volatile uint32_t *)(TIM2_BASE + 0x18U))
#define TIM2_CCMR2      (*(volatile uint32_t *)(TIM2_BASE + 0x1CU))
#define TIM2_CCER       (*(volatile uint32_t *)(TIM2_BASE + 0x20U))
#define TIM2_CNT        (*(volatile uint32_t *)(TIM2_BASE + 0x24U))
#define TIM2_PSC        (*(volatile uint32_t *)(TIM2_BASE + 0x28U))
#define TIM2_ARR        (*(volatile uint32_t *)(TIM2_BASE + 0x2CU))
#define TIM2_CCR1       (*(volatile uint32_t *)(TIM2_BASE + 0x34U))
#define TIM2_CCR2       (*(volatile uint32_t *)(TIM2_BASE + 0x38U))
#define TIM2_CCR3       (*(volatile uint32_t *)(TIM2_BASE + 0x3CU))
#define TIM2_CCR4       (*(volatile uint32_t *)(TIM2_BASE + 0x40U))


#define TIM_CR1_CEN               (1U << 0)
#define TIM_EGR_UG                (1U << 0)
#define TIM_SMCR_SMS_ENCODER3     (0x3U << 0)
#define TIM_CCMR1_CC1S_TI1        (0x1U << 0)
#define TIM_CCMR1_CC2S_TI2        (0x1U << 8)
#define TIM_CCMR1_IC1F_MASK       (0xFU << 4)
#define TIM_CCMR1_IC2F_MASK       (0xFU << 12)
#define TIM_CCER_CC1E             (1U << 0)
#define TIM_CCER_CC2E             (1U << 4)
#define TIM_CR1_ARPE   (1U << 7)

#define TIM_CCER_CC4E             (1U << 12)
#define TIM_CCMR2_OC4M_PWM1       (0x6U << 12)
#define TIM_CCMR2_OC4PE           (1U << 11)
#define TIM_CCMR1_OC1M_PWM1       (0x6U << 4)
#define TIM_CCMR1_OC1PE           (1U << 3)


#define TIM2_CCMR1_OC1M_MASK      TIM_CCMR1_OC1M_PWM1
#define TIM2_CCMR2_OC4M_MASK      TIM_CCMR2_OC4M_PWM1


#define I2C1_BASE        0x40005400UL
#define I2C1_CR1         (*(volatile uint32_t *)(I2C1_BASE + 0x00U))
#define I2C1_CR2         (*(volatile uint32_t *)(I2C1_BASE + 0x04U))
#define I2C1_OAR1        (*(volatile uint32_t *)(I2C1_BASE + 0x08U))
#define I2C1_TIMINGR     (*(volatile uint32_t *)(I2C1_BASE + 0x10U))
#define I2C1_ISR         (*(volatile uint32_t *)(I2C1_BASE + 0x18U))
#define I2C1_ICR         (*(volatile uint32_t *)(I2C1_BASE + 0x1CU))
#define I2C1_RXDR        (*(volatile uint32_t *)(I2C1_BASE + 0x24U))
#define I2C1_TXDR        (*(volatile uint32_t *)(I2C1_BASE + 0x28U))


#define UART4_BASE       0x40004C00UL
#define UART4_CR1        (*(volatile uint32_t *)(UART4_BASE + 0x00U))
#define UART4_CR2        (*(volatile uint32_t *)(UART4_BASE + 0x04U))
#define UART4_BRR        (*(volatile uint32_t *)(UART4_BASE + 0x0CU))
#define UART4_ISR        (*(volatile uint32_t *)(UART4_BASE + 0x1CU))
#define UART4_RDR        (*(volatile uint32_t *)(UART4_BASE + 0x24U))


#define USART_CR1_UE     (1U << 0)
#define USART_CR1_RE     (1U << 2)
#define USART_CR1_RXNEIE (1U << 5)
#define USART_ISR_RXNE   (1U << 5)
#define USART_CR1_TE      (1U << 3)

#define UART4_IRQn       52U


#define ADC3_BASE        0x50000400UL
#define ADC3_ISR         (*(volatile uint32_t *)(ADC3_BASE + 0x00U))
#define ADC3_IER         (*(volatile uint32_t *)(ADC3_BASE + 0x04U))
#define ADC3_CR          (*(volatile uint32_t *)(ADC3_BASE + 0x08U))
#define ADC3_CFGR        (*(volatile uint32_t *)(ADC3_BASE + 0x0CU))
#define ADC3_SMPR1       (*(volatile uint32_t *)(ADC3_BASE + 0x14U))
#define ADC3_SMPR2       (*(volatile uint32_t *)(ADC3_BASE + 0x18U))
#define ADC3_SQR1        (*(volatile uint32_t *)(ADC3_BASE + 0x30U))
#define ADC3_DR          (*(volatile uint32_t *)(ADC3_BASE + 0x40U))


#define ADC_ISR_ADRDY    (1U << 0)
#define ADC_ISR_EOC      (1U << 2)
#define ADC_ISR_EOS      (1U << 3)


#define ADC_CR_ADEN      (1U << 0)
#define ADC_CR_ADDIS     (1U << 1)
#define ADC_CR_ADSTART   (1U << 2)
#define ADC_CR_JADSTART  (1U << 3)
#define ADC_CR_ADSTP     (1U << 4)
#define ADC_CR_JADSTP    (1U << 5)
#define ADC_CR_ADVREGEN  (1U << 28)
#define ADC_CR_DEEPPWD   (1U << 29)
#define ADC_CR_ADCAL     (1U << 31)


#define ADC_SMPR_SMP_1C5      0x0U
#define ADC_SMPR_SMP_7C5      0x1U
#define ADC_SMPR_SMP_13C5     0x2U
#define ADC_SMPR_SMP_28C5     0x3U
#define ADC_SMPR_SMP_41C5     0x4U
#define ADC_SMPR_SMP_55C5     0x5U
#define ADC_SMPR_SMP_71C5     0x6U
#define ADC_SMPR_SMP_601CYCLES    0x7U


#define ADC_SMPR_CH_SHIFT(ch)   (((ch) % 10U) * 3U)
#define ADC_SMPRX_FOR_CHANNEL(ch)  ((ch) < 10 ? &ADC3_SMPR1 : &ADC3_SMPR2)


#define ADC_SQR1_L_Pos         0U
#define ADC_SQR1_L_Msk         (0xFU << ADC_SQR1_L_Pos)
#define ADC_SQR1_SQ1_Pos       6U
#define ADC_SQR1_SQ1_Msk       (0x1FU << ADC_SQR1_SQ1_Pos)


#define NVIC_ISER_BASE   ((volatile uint32_t *)0xE000E100UL)
#define NVIC_IPR_BASE    ((volatile uint8_t  *)0xE000E400UL)


static inline void NVIC_EnableIRQ(uint32_t IRQn)
{
    NVIC_ISER_BASE[IRQn >> 5] = (1U << (IRQn & 0x1FU));
}
static inline void NVIC_SetPriority(uint32_t IRQn, uint32_t priority)
{

    NVIC_IPR_BASE[IRQn] = (uint8_t)((priority & 0xFU) << 4);
}

#define REG32(addr)      (*(volatile uint32_t *)(addr))
#define I2C_CR1_PE          (1U << 0)

#define I2C_CR2_SADD_Pos    0U
#define I2C_CR2_SADD_Msk    (0x3FFU << I2C_CR2_SADD_Pos)
#define I2C_CR2_RD_WRN      (1U << 10)
#define I2C_CR2_START       (1U << 13)
#define I2C_CR2_STOP        (1U << 14)
#define I2C_CR2_NACK        (1U << 15)
#define I2C_CR2_NBYTES_Pos  16U
#define I2C_CR2_NBYTES_Msk  (0xFFU << I2C_CR2_NBYTES_Pos)
#define I2C_CR2_RELOAD      (1U << 24)
#define I2C_CR2_AUTOEND     (1U << 25)

#define I2C_ISR_TXIS        (1U << 1)
#define I2C_ISR_RXNE        (1U << 2)
#define I2C_ISR_NACKF       (1U << 4)
#define I2C_ISR_STOPF       (1U << 5)
#define I2C_ISR_TC          (1U << 6)
#define I2C_ISR_TCR         (1U << 7)
#define I2C_ISR_BERR        (1U << 8)
#define I2C_ISR_ARLO        (1U << 9)
#define I2C_ISR_BUSY        (1U << 15)

#define I2C_ICR_NACKCF      (1U << 4)
#define I2C_ICR_STOPCF      (1U << 5)
#define I2C_ICR_BERRCF      (1U << 8)
#define I2C_ICR_ARLOCF      (1U << 9)
#define TIM_CCMR1_IC1F_FDTS_N8 (0x3U << 4)
#define TIM_CCMR1_IC2F_FDTS_N8 (0x3U << 12)

#define RCC_CFGR2_ADC12PRES_Pos 4U
#define RCC_CFGR2_ADC12PRES_Msk (0xFU << RCC_CFGR2_ADC12PRES_Pos)
#define RCC_CFGR2_ADC12PRES_DIV1 (0x0U << RCC_CFGR2_ADC12PRES_Pos)

#define I2C_CR1_PE          (1U << 0)

#define I2C_CR2_SADD_Pos    0U
#define I2C_CR2_SADD_Msk    (0x3FFU << I2C_CR2_SADD_Pos)
#define I2C_CR2_RD_WRN      (1U << 10)
#define I2C_CR2_START       (1U << 13)
#define I2C_CR2_STOP        (1U << 14)
#define I2C_CR2_NACK        (1U << 15)
#define I2C_CR2_NBYTES_Pos  16U
#define I2C_CR2_NBYTES_Msk  (0xFFU << I2C_CR2_NBYTES_Pos)
#define I2C_CR2_RELOAD      (1U << 24)
#define I2C_CR2_AUTOEND     (1U << 25)

#define I2C_ISR_TXIS        (1U << 1)
#define I2C_ISR_RXNE        (1U << 2)
#define I2C_ISR_NACKF       (1U << 4)
#define I2C_ISR_STOPF       (1U << 5)
#define I2C_ISR_TC          (1U << 6)
#define I2C_ISR_TCR         (1U << 7)
#define I2C_ISR_BERR        (1U << 8)
#define I2C_ISR_ARLO        (1U << 9)
#define I2C_ISR_BUSY        (1U << 15)

#define I2C_ICR_NACKCF      (1U << 4)
#define I2C_ICR_STOPCF      (1U << 5)
#define I2C_ICR_BERRCF      (1U << 8)
#define I2C_ICR_ARLOCF      (1U << 9)
#define I2C_TIMINGR_PRESC   (0x0U << 28)
#define I2C_TIMINGR_NULL    (0x0U << 24)
#define I2C_TIMINGR_SCLDEL  (0x2U << 20)
#define I2C_TIMINGR_SDADEL  (0x0U << 16)
#define I2C_TIMINGR_SCLH    (0x1DU << 8)
#define I2C_TIMINGR_SCLL    (0x2BU << 0)

#endif
