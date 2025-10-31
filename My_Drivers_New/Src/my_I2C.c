
#include "my_I2C.h"
#include "my_sys_clock.h"
#include "my_registers.h"
#include <stdint.h>


static int wait_flag(volatile uint32_t *reg, uint32_t mask, uint32_t expected_set, uint32_t timeout)
{
    while (timeout--) {
        uint32_t v = *reg;
        if (expected_set) { if (v & mask) return 1; }
        else              { if (!(v & mask)) return 1; }
    }
    return 0;
}
/*the above function is a custom timeout iteration for checking if the operation 'and' between a register and a mask has the
  same value as the expected set in a given timeout. ex: if the 'x' bit set in the register from the mask is the same
  value as the 'expected_set' */
void I2C1_Init(void)
{
    /* Enable GPIOB (for pins PB8 and PB9) and I2C1 clocks */
    RCC_AHBENR  |= RCC_AHBENR_GPIOBEN;
    RCC_APB1ENR |= RCC_APB1ENR_I2C1EN;
    (void)RCC_AHBENR; //dummy read for safety


    GPIOB_MODER &= ~((3U << (8U*2U)) | (3U << (9U*2U))); // clear bits for pins PB8 and PB9
    GPIOB_MODER |=  ((2U << (8U*2U)) | (2U << (9U*2U))); // put pins PB8 and PB9 in alternate function mode
    GPIOB_AFRH  &= ~((0xFU << ((8U-8U)*4U)) | (0xFU << ((9U-8U)*4U))); //clearing bits for pins PB8 and PB9
    GPIOB_AFRH  |=  ((4U  << ((8U-8U)*4U)) | (4U  << ((9U-8U)*4U))); //putting pins in AF4 as written in the data sheet
    GPIOB_OTYPER |= (1U << 8) | (1U << 9); //PB8 and PB9 in output open-drain
    GPIOB_PUPDR  &= ~((3U << (8U*2U)) | (3U << (9U*2U))); //clear bits for PB8 and PB9
    GPIOB_PUPDR  |=  ((1U << (8U*2U)) | (1U << (9U*2U))); // I2C pins set to pull-up
    GPIOB_OSPEEDR &= ~((3U << (8U*2U)) | (3U << (9U*2U))); //clear bits for output speed register
    GPIOB_OSPEEDR |=  ((3U << (8U*2U)) | (3U << (9U*2U))); //set OSPEEDR for PB8 and PB9 to '11' = high speed
    /*for I2C communication we must go with the combination of pins set to output open-drain+ pull-up. this combination
      ensures that the line is held high and that connected devices can only pull the line to ground, this way we eliminate
      the risk of 1 device setting the pin high while other low */

    I2C1_CR1 &= ~I2C_CR1_PE; //disable peripheral enable on bit 0
    I2C1_ICR = I2C_ICR_STOPCF | I2C_ICR_NACKCF | I2C_ICR_BERRCF | I2C_ICR_ARLOCF; //clear necessary flags for master mode
    I2C1_TIMINGR = I2C_TIMINGR_PRESC | I2C_TIMINGR_NULL | I2C_TIMINGR_SCLDEL | I2C_TIMINGR_SDADEL | I2C_TIMINGR_SCLH |
    		      I2C_TIMINGR_SCLL;
    /*PRESC= 0000 tPRESC = (PRESC + 1) x tI2CCLK
      NULL= 0000, reserved
      SCLDEL= 0010  tSCLDEL = (SCLDEL + 1) x tPRESC
      SDADEL= 0000 tSDADEL= SDADEL x tPRESC
      SCLH= 0001 1101 tSCLH = (SCLH + 1) x tPRESC
      SCLL= 0010 1011 tSCLL = (SCLL + 1) x tPRESC */
    I2C1_CR1 |= I2C_CR1_PE; // enable 'peripheral enable' after setting timing
}

void I2C1_Write(uint8_t addr7bit, uint8_t *data, uint8_t size)
{
    if (!size) return;


    (void)wait_flag(&I2C1_ISR, I2C_ISR_BUSY, 0, 100000U);// wait for busy flag to be 0


    uint32_t cr2 = 0U; // initializing a 32 bit variable for the control register 2
    cr2 |= (((uint32_t)(addr7bit & 0x7FU) << 1) & I2C_CR2_SADD_Msk); //moving the 7 bits of the slave address to  SADD 7:1
    cr2 |= ((uint32_t)size << I2C_CR2_NBYTES_Pos) & I2C_CR2_NBYTES_Msk; //moving the byte size to NBYTES section
    cr2 |= I2C_CR2_AUTOEND | I2C_CR2_START;
    I2C1_CR2 = cr2; //moving everything into CR2

    /*function for faulty start. Firstly, after the command "I2C1_CR2 = cr2;" the I2C communication starts and the master
      must wait for a response from the slave, either the slave responds with with ACK, in which case the TXIS bit is 1 and
      the program doesn't enter the if, or the slave doesn't respond and the hardware sets the NACKF bit to 1. In the case
      that the master doesn't  receive any message back from the slave and both bits, txis and nackf are '0' than it means
      that the communication hasn't been set up correctly, leading to a STOP and after a timeout for stopping the flags are
      reset to '0' */
    if (!wait_flag(&I2C1_ISR, (I2C_ISR_TXIS | I2C_ISR_NACKF), 1, 100000U)) {
        I2C1_CR2 |= I2C_CR2_STOP;
        (void)wait_flag(&I2C1_ISR, I2C_ISR_STOPF, 1, 100000U);
        I2C1_ICR = I2C_ICR_STOPCF | I2C_ICR_NACKCF;
        return;
    }

    for (uint8_t i = 0; i < size; i++) {
        if (I2C1_ISR & I2C_ISR_NACKF) { I2C1_ICR = I2C_ICR_NACKCF; break; } //reset flag in case slave is busy
        while (!(I2C1_ISR & I2C_ISR_TXIS)) {
            if (I2C1_ISR & I2C_ISR_NACKF) { I2C1_ICR = I2C_ICR_NACKCF; break; }
        }
        I2C1_TXDR = data[i]; //transmit byte
    }

    /*wait stop and clear afterwards */
    if (!wait_flag(&I2C1_ISR, I2C_ISR_STOPF, 1, 100000U)) {
        I2C1_CR2 |= I2C_CR2_STOP;
        (void)wait_flag(&I2C1_ISR, I2C_ISR_STOPF, 1, 100000U);
    }
    I2C1_ICR = I2C_ICR_STOPCF | I2C_ICR_NACKCF;
}

