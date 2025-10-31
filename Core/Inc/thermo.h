#ifndef THERMO_H
#define THERMO_H

#include <stdint.h>

float Read_Sensor(void);
float Read_Sensor_FromRaw(uint32_t adc_raw);  /* folosit și din main dacă vrei */

int   Read_Encoder(void);
float Correct_Encoder(int enc_value);

void  Hysteresis(float Set_Temperature, float Current_Temperature, int *led_ON);
void  LCD_Write(float Set_Temperature, float Current_Temperature, int* led_ON);
void LCD_Write_Summer(float Current_Temperature);
#endif /* THERMO_H */
