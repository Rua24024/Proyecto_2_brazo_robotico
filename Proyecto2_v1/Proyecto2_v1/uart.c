#include "uart.h"

void UART_init(void)
{
	UBRR0H = (uint8_t)(MYUBRR >> 8);
	UBRR0L = (uint8_t)(MYUBRR);

	UCSR0B = (1 << RXEN0) | (1 << TXEN0);

	UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void UART_writeChar(char data)
{
	while (!(UCSR0A & (1 << UDRE0)));

	UDR0 = data;
}

void UART_writeText(char texto[])
{
	uint8_t i = 0;

	while (texto[i] != '\0')
	{
		UART_writeChar(texto[i]);
		i++;
	}
}

uint8_t UART_available(void)
{
	if (UCSR0A & (1 << RXC0))
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

char UART_readChar(void)
{
	while (!(UCSR0A & (1 << RXC0)));

	return UDR0;
}