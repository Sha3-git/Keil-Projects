#ifndef __dht22stbl__h
#define __dht22stbl__h
#include "stm32f10x.h"
#include "i2c.h"
#include "timer.h"
#include "lcd.h"
#include <stdio.h>
//stablizer for the temp sensor
//implemented to get better readings
void DHT22_Stable_Start(void);
uint8_t DHT22_Stable_Check_Response(void);
uint8_t DHT22_Stable_Read(void);
//Code reference
//https://controllerstech.com/temperature-measurement-using-dht22-in-stm32/

#endif