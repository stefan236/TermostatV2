/*
 * my_I2C.h
 *
 *  Created on: Sep 26, 2025
 *      Author: stefa
 */

#ifndef INC_MY_I2C_H
#define INC_MY_I2C_H

#include <stdint.h>



void I2C1_Init(void);
void I2C1_Write(uint8_t addr, uint8_t *data, uint8_t size);

#endif

