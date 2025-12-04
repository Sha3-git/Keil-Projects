#include "lcd.h"

void lcd_send_cmd (char cmd) {
    char data_u, data_l;
    data_u = (cmd & 0xF0);
    data_l = ((cmd << 4) & 0xF0);
    uint8_t data_t[4] = {data_u | 0x0C, data_u | 0x08, data_l | 0x0C, data_l | 0x08};

    i2c1_writeMemoryMulti(SLAVE_ADDRESS_LCD,(uint8_t *) data_t, 4);
}


void lcd_send_data (char data) {
    char data_u, data_l;
    data_u = (data & 0xF0);
    data_l = ((data << 4) & 0xF0);
    uint8_t data_t[4] = {data_u | 0x0D, data_u | 0x09, data_l | 0x0D, data_l | 0x09};

    i2c1_writeMemoryMulti(SLAVE_ADDRESS_LCD,(uint8_t *) data_t, 4);
}

void lcd_backlight_Off() {
    uint8_t data = 0x00;
    i2c1_writeMemoryMulti(SLAVE_ADDRESS_LCD, &data, 1);
}

void lcd_send_cmd_dark (char cmd) {
    char data_u, data_l;
    data_u = (cmd & 0xF0);
    data_l = ((cmd << 4) & 0xF0);
    uint8_t data_t[4] = {data_u | 0x04, data_u | 0x00, data_l | 0x04, data_l | 0x00};

    i2c1_writeMemoryMulti(SLAVE_ADDRESS_LCD,(uint8_t *) data_t, 4);
}


void lcd_send_data_dark (char data) {
    char data_u, data_l;
    data_u = (data & 0xF0);
    data_l = ((data << 4) & 0xF0);
    uint8_t data_t[4] = {data_u | 0x05, data_u | 0x01, data_l | 0x05, data_l | 0x01};

    i2c1_writeMemoryMulti(SLAVE_ADDRESS_LCD,(uint8_t *) data_t, 4);
}

void lcd_off() {
	delay_ms(10);
    uint8_t data[] = {0x01}; //clear the display
    i2c1_writeMemoryMulti(SLAVE_ADDRESS_LCD, data, 1);
}



void lcd_backlight_On() {
    uint8_t data = 0x08;  // Backlight ON
    i2c1_writeMemoryMulti(SLAVE_ADDRESS_LCD, &data, 1);
}

void lcd_on() {
    lcd_send_cmd(0x0C);  // Display ON, Cursor OFF, Blink OFF
    lcd_backlight_On();
}
void lcd_init (void)
{
  //4 bit initialisation
  delay_ms(50);  //wait for >40ms
  lcd_send_cmd (0x30);
  delay_ms(5);  //wait for >4.1ms
  lcd_send_cmd (0x30);
  delay_ms(1);  //wait for >100us
  lcd_send_cmd (0x30);
  delay_ms(10);
  lcd_send_cmd (0x20);  //4bit mode
  delay_ms(10);

  // display initialisation
  lcd_send_cmd (0x28); // Function set --> DL=0 (4 bit mode), N = 1 (2 line display) F = 0 (5x8 characters)
  delay_ms(1);
  lcd_send_cmd (0x08); //Display on/off control --> D=0,C=0, B=0  ---> display off
  delay_ms(1);
  lcd_send_cmd (0x01);  // clear display
  delay_ms(2);
  lcd_send_cmd (0x06); //Entry mode set --> I/D = 1 (increment cursor) & S = 0 (no shift)
  delay_ms(1);
  lcd_send_cmd (0x0C); //Display on/off control --> D = 1, C and B = 0. (Cursor and blink, last two bits)
}

void lcd_send_string (char *str)
{
  while (*str) lcd_send_data (*str++);
}
void lcd_send_string_dark(char *str) {
    while (*str) lcd_send_data_dark(*str++);
}


void lcd_put_cur(int row, int col)
{
    switch (row)
    {
        case 0:
            col |= 0x80;
            break;
        case 1:
            col |= 0xC0;
            break;
    }
    lcd_send_cmd (col);
}

void lcd_put_cur_dark(int row, int col) {
    switch (row) {
        case 0:
            col |= 0x80;
            break;
        case 1:
            col |= 0xC0;
            break;
    }
    lcd_send_cmd_dark(col);
}


void lcd_loading_bar(void) {
    lcd_put_cur(1, 0);  
    lcd_send_string("[          ] "); 
    delay_ms(500);

    for (int i = 1; i <= 10; i++) {  
        lcd_put_cur(1, i); 
        lcd_send_data(0xFF); //fill each lcd block
        delay_ms(300);
    }
}
