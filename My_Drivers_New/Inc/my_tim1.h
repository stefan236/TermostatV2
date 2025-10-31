/*
 * encoder_tim1.h
 * TIM1 Encoder Mode Driver for STM32F303RE
 * Bare Metal - No HAL
 *
 * Encoder: KY-040
 * Pins: PC0 (TIM1_CH1 - CLK), PA9 (TIM1_CH2 - DT)
 *
 * Author: stefanbroteanu
 * Date: 2025-01-12
 */

#ifndef ENCODER_TIM1_H
#define ENCODER_TIM1_H

#include <stdint.h>

/**
 * @brief  Initialize TIM1 in Encoder Mode
 * @param  None
 * @retval None
 *
 * Configuration:
 * - TIM1_CH1: PC0 (CLK) with pull-up
 * - TIM1_CH2: PA9 (DT) with pull-up
 * - Encoder Mode 3 (count on both edges)
 * - ARR: 0xFFFF (16-bit counter)
 */
void Encoder_TIM1_Init(void);

/**
 * @brief  Get current encoder count
 * @param  None
 * @retval Current encoder position (16-bit)
 */
int16_t Encoder_GetCount(void);

/**
 * @brief  Reset encoder count to zero
 * @param  None
 * @retval None
 */
void Encoder_ResetCount(void);

/**
 * @brief  Set encoder count to specific value
 * @param  count: Value to set
 * @retval None
 */
void Encoder_SetCount(int16_t count);

/**
 * @brief  Get encoder direction
 * @param  None
 * @retval 1 = clockwise, -1 = counter-clockwise, 0 = not moving
 */
int8_t Encoder_GetDirection(void);

#endif /* ENCODER_TIM1_H */
