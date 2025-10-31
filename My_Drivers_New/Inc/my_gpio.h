/*
 * my_gpio.h
 * Universal GPIO Output Driver
 */

#ifndef MY_GPIO_H
#define MY_GPIO_H

#include <stdint.h>

void MY_GPIO_Init(char port, uint8_t pin);
void MY_GPIO_Set(char port, uint8_t pin);
void MY_GPIO_Reset(char port, uint8_t pin);
void MY_GPIO_Toggle(char port, uint8_t pin);

#endif
