#include "my_adc.h"
#include "my_gpio.h"
#include "my_I2C.h"
#include "my_uart.h"
#include "i2c-lcd.h"
#include "math.h"
#include <stdio.h>
#include "thermo.h"
#include "my_sys_clock.h"
#include "my_tim1.h"
#include "my_pwm.h"



static float last_valid_temp_c = 25.0f;
static int topology_known = 0;

static int temp_plausible(float tc)
{

    return (tc > -10.0f && tc < 80.0f);
}

static float beta_to_celsius(float R_ntc, float R0, float B, float T0_K)
{
    if (R_ntc <= 0.0f) return last_valid_temp_c;
    float invT = (1.0f / T0_K) + (1.0f / B) * logf(R_ntc / R0);
    float Tk = 1.0f / invT;
    return Tk - 273.15f;
}


float Read_Sensor_FromRaw(uint32_t adc_raw)
{
    const float Vsupply = 3.27f;
    const float R_fixed = 10000.0f;
    const float B_param = 3450.0f;
    const float T0      = 298.15f;


    if (adc_raw <= 1U)    adc_raw = 1U;
    if (adc_raw >= 4094U) adc_raw = 4094U;

    const float ADC_FS = 4095.0f;
    float Vout = (float)adc_raw * (Vsupply / ADC_FS);


    if (Vout < 0.001f || (Vsupply - Vout) < 0.001f) {
        return last_valid_temp_c;
    }


    float R_ntc_bottom = (R_fixed * Vout) / (Vsupply - Vout);
    float R_ntc_top    = (R_fixed * (Vsupply - Vout)) / Vout;

    float t_bottom = beta_to_celsius(R_ntc_bottom, R_fixed, B_param, T0);
    float t_top    = beta_to_celsius(R_ntc_top,    R_fixed, B_param, T0);

    float chosen = last_valid_temp_c;

    if (!topology_known) {

        int pb = temp_plausible(t_bottom);
        int pt = temp_plausible(t_top);
        if (pb && !pt) { topology_known = 1; chosen = t_bottom; }
        else if (!pb && pt) { topology_known = 2; chosen = t_top; }
        else if (pb && pt) {

            float db = fabsf(t_bottom - last_valid_temp_c);
            float dt = fabsf(t_top    - last_valid_temp_c);
            topology_known = (db <= dt) ? 1 : 2;
            chosen = (topology_known == 1) ? t_bottom : t_top;
        } else {

            return last_valid_temp_c;
        }
    } else {
        chosen = (topology_known == 1) ? t_bottom : t_top;
        if (!temp_plausible(chosen)) {

            float alt = (topology_known == 1) ? t_top : t_bottom;
            if (temp_plausible(alt)) {
                topology_known = (topology_known == 1) ? 2 : 1;
                chosen = alt;
            } else {
                return last_valid_temp_c;
            }
        }
    }

    last_valid_temp_c = chosen;
    return chosen;
}

float Read_Sensor(void)
{

    uint32_t raw_acc = 0;
    for (int i = 0; i < 8; ++i) raw_acc += ADC3_Read();
    uint32_t raw = raw_acc / 8U;
    return Read_Sensor_FromRaw(raw);
}

int Read_Encoder(void)
{
    int raw = (int)(Encoder_GetCount());
    if (raw > 32767) raw -= 65536;
    return raw >> 2;
}

float Correct_Encoder(int enc_value)
{
    const float Base_Temp = 20.0f;
    float Set = Base_Temp + enc_value * 0.5f;
    if (Set < 5.0f)  Set = 5.0f;
    if (Set > 40.0f) Set = 40.0f;
    return Set;
}

void Hysteresis(float Set_Temperature, float Current_Temperature, int *led_ON)
{
    static int prev_state = -1;
    float hysteresis = 0.5f;
    int new_state = *led_ON;

    if (!new_state && Current_Temperature < (Set_Temperature - hysteresis)) {
        new_state = 1;
    } else if (new_state && Current_Temperature > (Set_Temperature + hysteresis)) {
        new_state = 0;
    }

    if (new_state != prev_state) {

        if (new_state){
            MY_GPIO_Reset('C', 9);
            MY_GPIO_Reset('A', 8);
            MY_GPIO_Set('C', 1);}
        else{
            MY_GPIO_Reset('C', 1);
            MY_GPIO_Reset('A', 8);
            MY_GPIO_Set('C', 9);   }

            IR_SendBit(1);

        prev_state = new_state;
    }

    *led_ON = new_state;
}


void LCD_Write(float Set_Temperature, float Current_Temperature, int* led_ON)
{
    char flt_temp_set[8];
    char flt_temp_cur[8];
    sprintf(flt_temp_set, "%.1f", Set_Temperature);
    sprintf(flt_temp_cur, "%.1f", Current_Temperature);

    cursor_shift(0, 0);
    type_string("SET:");
    type_string(flt_temp_set);
    type_string("   ");

    cursor_shift(1, 0);
    type_string("NOW:");
    type_string(flt_temp_cur);
    type_string("   ");

    cursor_shift(1, 12);
    if (*led_ON) type_string("ON ");
    else         type_string("OFF");
}

void LCD_Write_Summer(float Current_Temperature)
{

    char flt_temp_cur[8];
    clear_display();
    sprintf(flt_temp_cur, "%.1f", Current_Temperature);

    cursor_shift(0, 0);
    type_string("SUMMER MODE");


    cursor_shift(1, 0);
    type_string("NOW:");
    type_string(flt_temp_cur);
    type_string("   ");
    MY_GPIO_Reset('C', 1);
    MY_GPIO_Reset('C', 9);
    MY_GPIO_Set('A', 8);
}
