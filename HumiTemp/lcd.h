#ifndef __lcd__h
#define __lcd__h
#include "stm32f10x.h"
#include "i2c.h"
#include "timer.h"
#define SLAVE_ADDRESS_LCD 0x4E //lcd address 8bit
void lcd_send_cmd (char cmd);
void lcd_send_data (char data);
void lcd_send_cmd_dark (char cmd);
void lcd_send_data_dark (char data);
void lcd_init (void);
void lcd_send_string (char *str);
void lcd_send_string_dark (char *str);
void lcd_put_cur(int row, int col);
void lcd_put_cur_dark(int row, int col);
void lcd_backlight_Off();
void lcd_loading_bar(void);
void lcd_off();
void lcd_on();
//Code reference
//https://controllerstech.com/i2c-lcd-in-stm32/
#endif