
#include "my_gpio.h"
#include "my_registers.h"
#include <stdint.h>
//---------------------------------------
/*This driver is not a general GPIO driver, this driver is only made for setting a pin as GPIO output and for declaring the
  functions for setting, resetting and toggling the selected pin.
  Every other setting for the GPIO pins are done in the drivers which uses them. */
//---------------------------------------
/*function for getting the GPIO base for the selected port */
static uint32_t GPIO_GetBase(char port)
{
    switch (port)
    {
        case 'A': return GPIOA_BASE;
        case 'B': return GPIOB_BASE;
        case 'C': return GPIOC_BASE;
        case 'D': return GPIOD_BASE;
        case 'E': return GPIOE_BASE;
        default:  return 0U;
    }
}

/* function for enabling the RCC Clock for the selected GPIO port (AHB bus) */
static void GPIO_EnableClock(char port)
{
    switch (port)
    {
        case 'A': RCC_AHBENR |= RCC_AHBENR_GPIOAEN; break;
        case 'B': RCC_AHBENR |= RCC_AHBENR_GPIOBEN; break;
        case 'C': RCC_AHBENR |= RCC_AHBENR_GPIOCEN; break;
        case 'D': RCC_AHBENR |= RCC_AHBENR_GPIODEN; break;
        case 'E': RCC_AHBENR |= RCC_AHBENR_GPIOEEN; break;
        default: break;
    }
    /* Dummy read for synchronization, before the initialization we need to make sure that the RCC_AHBENR register is fully
     loaded */
    (void)RCC_AHBENR;
}



/* Initialize any GPIO pin as push-pull output, no pull, medium speed */
void MY_GPIO_Init(char port, uint8_t pin)
{
    if (pin > 15U) return; // there are only 16 pins to each port (pin 0-pin 15)

    uint32_t base = GPIO_GetBase(port); // getting the selected base
    if (!base) return; // verifying for valid base

    GPIO_EnableClock(port); //enabling the RCC Clock for the selected port

    volatile uint32_t *MODER   = (volatile uint32_t *)(base + GPIO_MODER_OFFSET);
    volatile uint32_t *OTYPER  = (volatile uint32_t *)(base + OTYPER_OFFSET);
    volatile uint32_t *OSPEEDR = (volatile uint32_t *)(base + OSPEEDR_OFFSET);
    volatile uint32_t *PUPDR   = (volatile uint32_t *)(base + PUPDR_OFFSET);
    volatile uint32_t *BSRR    = (volatile uint32_t *)(base + BSRR_OFFSET);

    /* The MODER register is responsible for setting the mode for the selected combination of port+pin */
    *MODER &= ~(0x3U << (pin * 2));  /*clearing the bits for the selected pin. each pin has 2 bits for the different modes */
    *MODER |=  (0x1U << (pin * 2));  /*we put '01' to the selected place of the MODER reg for "General purpose output mode"*/

    /* The OTYPER register is the output type register, each pin has 1 bit '0' for output push-pull and '1' for output
       open-drain */
    *OTYPER &= ~(1U << pin);//writing '0' to pin bit

    /* OSPEEDR is the Output Speed Register, each pin has 2 bits, writing '01' in the selected bits for a pin results in
       medium speed for that pin */
    *OSPEEDR &= ~(0x3U << (pin * 2)); //clearing bits
    *OSPEEDR |=  (0x1U << (pin * 2)); //writing 01 to the selected bits to set the speed to medium

    /* Pull-up Pull-down register */
    *PUPDR &= ~(0x3U << (pin * 2)); //writing '00' for no pull-up/pull-down

    /* GPIO port bit SET/RESET register. The BSRR register is split into 2 sections of 16 bits, in the upper write-only
       section we write '1' for reseting the pin and in the lower write-only section we write '1' for setting the pin */
    *BSRR = (1U << (pin + 16U)); // writing 1 in the upper section just to be sure we start with the pin in reset mode
}


void MY_GPIO_Set(char port, uint8_t pin)
{
    if (pin > 15U) return;

    uint32_t base = GPIO_GetBase(port);
    if (!base) return;

    volatile uint32_t *BSRR = (volatile uint32_t *)(base + BSRR_OFFSET);
    *BSRR = (1U << pin); //writing '1' in the lower section of the BSRR register
}


void MY_GPIO_Reset(char port, uint8_t pin)
{
    if (pin > 15U) return;

    uint32_t base = GPIO_GetBase(port);
    if (!base) return;

    volatile uint32_t *BSRR = (volatile uint32_t *)(base + BSRR_OFFSET);
    *BSRR = (1U << (pin + 16U)); //writing '1' to the upper part of the BSRR register
}

/*for toggling the pin we use directly the Output Data Register because we can not use the BSRR register for atomic set/reset
  because it is write-only */
void MY_GPIO_Toggle(char port, uint8_t pin)
{
    if (pin > 15U) return;

    uint32_t base = GPIO_GetBase(port);
    if (!base) return;

    volatile uint32_t *ODR = (volatile uint32_t *)(base + ODR_OFFSET);
    *ODR ^= (1U << pin);
}
