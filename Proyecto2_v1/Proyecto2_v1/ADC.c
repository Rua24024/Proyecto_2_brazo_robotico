#include "ADC.h"

void ADC_init(void)
{
	ADMUX = (1 << REFS0);

	ADCSRA = (1 << ADEN)  |
	(1 << ADPS2) |
	(1 << ADPS1);   // Prescaler 64
}

uint16_t ADC_read(uint8_t canal)
{
	ADMUX = (1 << REFS0) | (canal & 0x07);

	// Descartar primera lectura al cambiar canal
	ADCSRA |= (1 << ADSC);
	while (ADCSRA & (1 << ADSC));

	ADCSRA |= (1 << ADSC);
	while (ADCSRA & (1 << ADSC));

	return ADC;
}