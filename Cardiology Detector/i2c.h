#ifndef __i2c__h
#define __i2c__h
#include "stm32f10x.h"
#include "uart.h"
#include "timer.h"
//code refrence
//https://blog.embeddedexpert.io/?p=1493
void i2c1_writeMemoryMulti(uint8_t saddr, uint8_t *data, uint8_t length);
void i2c1_scan_bus(void);
void i2c_init();

#endif