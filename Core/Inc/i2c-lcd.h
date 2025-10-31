#include "main.h"
#ifndef INC_LCD_H
#define INC_LCD_H

void lcd_init(void);
void send_command(char cmd);
void send_data(char data);
void clear_display(void);
void cursor_shift(int row, int col);
void type_string(char *str);

#endif
