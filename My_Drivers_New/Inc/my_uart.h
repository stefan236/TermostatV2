#ifndef MY_UART_H_
#define MY_UART_H_

#include <stdint.h>

void UART4_Init(uint32_t baudrate, uint32_t pclk);
uint8_t UART4_Available(void);
uint8_t UART4_ReadByte(void);

#endif
