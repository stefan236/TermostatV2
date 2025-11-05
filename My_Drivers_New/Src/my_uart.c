
#include "my_uart.h"
#include "my_registers.h"
#include <stdint.h>


#define UART_RX_BUFFER_SIZE 16 // receive buffer size
static volatile uint8_t  rx_buffer[UART_RX_BUFFER_SIZE]; //receive buffer (16 elements of 8 bits)
static volatile uint16_t rx_head = 0; // vector position for next written byte
static volatile uint16_t rx_tail = 0; // vector position for next read byte

//initialization function for UART with general attributes for custom baudrate and clock settings
void UART4_Init(uint32_t baudrate, uint32_t pclk)
{

    RCC_AHBENR  |= RCC_AHBENR_GPIOCEN; //enable clock for port C (rx=PC11, tx=PC10)
    RCC_APB1ENR |= RCC_APB1ENR_UART4EN; //enable clock for UART4
    (void)RCC_AHBENR; //dummy read

    /*putting PC11 and PC10 in alternate function mode, AF5 */
    GPIOC_MODER &= ~((3U << (10U * 2U)) | (3U << (11U * 2U)));
    GPIOC_MODER |=  ((2U << (10U * 2U)) | (2U << (11U * 2U)));
    GPIOC_AFRH  &= ~((0xFU << ((10U - 8U) * 4U)) | (0xFU << ((11U - 8U) * 4U)));
    GPIOC_AFRH  |=  ((5U  << ((10U - 8U) * 4U)) | (5U  << ((11U - 8U) * 4U)));

    /*pull-up for pin PC11 (rx) and no pull-up/ pull-down for PC10. */
    GPIOC_PUPDR &= ~((3U << (10U * 2U)) | (3U << (11U * 2U)));
    GPIOC_PUPDR |=  (1U << (11U * 2U));
    //set GPIO speed to high speed
    GPIOC_OSPEEDR |= ((3U << (10U * 2U)) | (3U << (11U * 2U)));

    //baudrate formula for BRR register
    UART4_BRR = (pclk + (baudrate / 2U)) / baudrate;

    // putting cr1 and cr2 at reset value
    UART4_CR1 = 0U;
    UART4_CR2 = 0U;



    UART4_ICR = 0xFFFFFFFF; // clear all flags
    (void)UART4_RDR; // clear RDR register


    UART4_CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_RXNEIE | USART_CR1_UE; /* receiver enable, transmitter enable,
    A USART interrupt is generated whenever ORE=1 or RXNE=1 in the USART_ISR register, usart/uart enable  */


    NVIC_SetPriority(UART4_IRQn, 1U); //set to priority 1
    NVIC_EnableIRQ(UART4_IRQn); //enable interrupt
}



uint8_t UART4_Available(void)
{
    return (rx_head != rx_tail); } //verifies if there is any byte in the buffer


uint8_t UART4_ReadByte(void)
{
    while (rx_head == rx_tail) {

    }
    uint8_t data = rx_buffer[rx_tail]; //data receives one byte
    rx_tail = (uint16_t)((rx_tail + 1U) % UART_RX_BUFFER_SIZE);
    return data;
}


void UART4_IRQHandler(void) // TermostatV2/ Core/ Startup/ startup_stm32f303retx.s - line 202
{
    if (UART4_ISR & USART_ISR_RXNE) { //if there is data in the rdr register byte receives it
        uint8_t byte = (uint8_t)UART4_RDR;

        uint16_t next_head = (uint16_t)((rx_head + 1U) % UART_RX_BUFFER_SIZE);
        if (next_head != rx_tail) {
            rx_buffer[rx_head] = byte;
            rx_head = next_head;
        }

    }
}
