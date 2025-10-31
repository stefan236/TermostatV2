/*
 * my_sys_clock.h
 * Bare-metal System Clock Configuration for STM32F303RE
 * Author: stefanbroteaOK
 * Date: 2025-10-12
 */

#ifndef MY_SYS_CLOCK_H
#define MY_SYS_CLOCK_H

#include <stdint.h>

/* Public API */
void My_SystemClock_Config(void);     // initialize PLL, buses, peripherals, SysTick
uint32_t GetTick(void);               // return current system tick (1 ms)
void DelayMs(uint32_t delay);         // blocking delay in milliseconds

/* Getter functions for peripheral frequencies */
uint32_t Get_APB1_Frequency(void);
uint32_t Get_APB2_Frequency(void);
uint32_t Get_AHB_Frequency(void);

/* Global variable (optional, declared extern for other modules) */
extern volatile uint32_t system_tick;

#endif /* MY_SYS_CLOCK_H */
