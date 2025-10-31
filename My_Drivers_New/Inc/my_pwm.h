/*
 * my_ir_pwm.h
 * Bare-metal IR LED PWM driver header for STM32F303RE
 * Author: stefanbrotea
 */

#ifndef MY_IR_PWM_H
#define MY_IR_PWM_H

#include <stdint.h>

/* Initialize PWM on PB11 (TIM2_CH4, 38kHz) */
void IR_PWM_Init(void);

/* Enable / Disable PWM */
void IR_PWM_Enable(void);
void IR_PWM_Disable(void);

/* Send pulse burst of given duration (ms) */
void IR_SendPulse(uint32_t duration_ms);

/* Send logical bit (1 = ON, 0 = OFF) */
void IR_SendBit(uint8_t bit);

#endif /* MY_IR_PWM_H */
