#include "led.h"

void LED_init(void)
{
	DDRD |= (1 << LED_MODO);

	// D6 = OC0A
	TCCR0A = 0;
	TCCR0B = 0;

	// Fast PWM no invertido
	TCCR0A |= (1 << COM0A1);
	TCCR0A |= (1 << WGM01) | (1 << WGM00);

	// Prescaler 64
	TCCR0B |= (1 << CS01) | (1 << CS00);

	OCR0A = 0;
}

void LED_setModo(uint8_t modo)
{
	if (modo == MODO_MANUAL)
	{
		OCR0A = 0;      // LED apagado
	}
	else if (modo == MODO_EEPROM)
	{
		OCR0A = 128;    // Brillo medio
	}
	else if (modo == MODO_ADAFRUIT)
	{
		OCR0A = 255;    // Brillo maximo
	}
}