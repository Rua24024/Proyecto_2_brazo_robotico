#ifndef UART_H_
#define UART_H_

#include <avr/io.h>
#include <stdint.h>

#define F_CPU 16000000UL
#define BAUD 9600
#define MYUBRR F_CPU/16/BAUD-1

void UART_init(void);
void UART_writeChar(char data);
void UART_writeText(char texto[]);
uint8_t UART_available(void);
char UART_readChar(void);

#endif