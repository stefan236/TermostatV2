#ifndef MY_ADC_H
#define MY_ADC_H

#include <stdint.h>

/* API existent */
void     ADC3_Init(void);
uint32_t ADC3_Read(void);

/* Nou: pentru sampling mediat (folosit de main și/sau de Read_Sensor) */
uint32_t ADC3_ReadAvg(uint8_t samples);

#endif /* MY_ADC_H */
