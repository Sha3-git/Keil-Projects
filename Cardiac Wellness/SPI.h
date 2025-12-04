#ifndef __spi__h
#define __spi__h
#include "stm32f10x.h"                  // Device header
#include "stdint.h"

void spi_write(unsigned char c);
void spi_print( char *p);
void spi_init(void);
void SPI2_Init(void);
uint16_t spi_read_write(unsigned char c);
#endif