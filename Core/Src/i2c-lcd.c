#include "i2c-lcd.h"
#include "my_I2C.h"
#include "my_sys_clock.h"

#define SLAVE_ADDRESS_LCD 0x27 //slave address of lcd module


#define LCD_BL  (1U << 3)
#define LCD_E   (1U << 2)
#define LCD_RW  (1U << 1)
#define LCD_RS  (1U << 0)


static inline void lcd_i2c_write(uint8_t b)
{
    I2C1_Write(SLAVE_ADDRESS_LCD, &b, 1); //function for lcd_write
}


static void lcd_pulse_enable(uint8_t data)
{
    lcd_i2c_write(data | LCD_E);

    for (volatile int i = 0; i < 40; ++i) __asm volatile("nop");
    lcd_i2c_write(data & ~LCD_E);
    for (volatile int i = 0; i < 40; ++i) __asm volatile("nop");
}


static void lcd_write_nibble(uint8_t nibble_high, uint8_t rs)
{
    uint8_t data = (nibble_high & 0xF0);
    data |= LCD_BL;
    if (rs) data |= LCD_RS;

    lcd_pulse_enable(data);
}


static void lcd_write_byte(uint8_t value, uint8_t rs)
{
    lcd_write_nibble(value & 0xF0, rs);
    lcd_write_nibble((value << 4) & 0xF0, rs);
}


void send_command(char cmd) { lcd_write_byte((uint8_t)cmd, 0); }
void send_data(char data)   { lcd_write_byte((uint8_t)data, 1); }

void clear_display(void)
{
    send_command(0x01);
    DelayMs(2);
}

void cursor_shift(int row, int col)
{
    switch (row) {
        case 0: col |= 0x80; break;
        case 1: col |= 0xC0; break;
        default: col |= 0x80; break;
    }
    send_command((char)col);
}

void lcd_init(void)
{
    DelayMs(50);


    lcd_write_nibble(0x30, 0);
    DelayMs(5);
    lcd_write_nibble(0x30, 0);
    DelayMs(5);
    lcd_write_nibble(0x30, 0);
    DelayMs(10);
    lcd_write_nibble(0x20, 0);
    DelayMs(5);


    send_command(0x28);
    DelayMs(1);
    send_command(0x08);
    DelayMs(1);
    clear_display();
    send_command(0x06);
    DelayMs(1);
    send_command(0x0C);
    DelayMs(1);
}

void type_string(char *str)
{
    while (*str) send_data(*str++);
}
