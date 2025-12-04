#ifndef __dht22__h
#define __dht22__h
#include "stm32f10x.h"
#include "i2c.h"
#include "timer.h"
#include "lcd.h"
#include <stdio.h>
#include <stdbool.h>
void DHT22_Start(void);
uint8_t DHT22_Check_Response(void);
uint8_t DHT22_Read(void);
void Display_Temp (float Temp, bool dark);
void Display_humid (float humid, bool dark);
//Code reference
//https://controllerstech.com/temperature-measurement-using-dht22-in-stm32/
#endif