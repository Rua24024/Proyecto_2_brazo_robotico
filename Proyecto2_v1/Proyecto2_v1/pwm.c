#include "pwm.h"

void PWM_init(void)
{
	// =====================================
	// TIMER1
	// D9  = PB1 = OC1A = Rotativo
	// D10 = PB2 = OC1B = Brazo
	// =====================================

	DDRB |= (1 << PB1) | (1 << PB2);

	TCCR1A = 0;
	TCCR1B = 0;

	TCNT1 = 0;

	// Fast PWM TOP = ICR1
	TCCR1A |= (1 << COM1A1);
	TCCR1A |= (1 << COM1B1);

	TCCR1A |= (1 << WGM11);

	TCCR1B |= (1 << WGM12);
	TCCR1B |= (1 << WGM13);

	// Prescaler 8
	TCCR1B |= (1 << CS11);

	// 20 ms
	ICR1 = 39999;

	// Posicion inicial centro
	OCR1A = 3000;
	OCR1B = 3000;

	// =====================================
	// TIMER2
	// D11 = PB3 = OC2A = Articulacion
	// D3  = PD3 = OC2B = Garra
	// =====================================

	DDRB |= (1 << PB3);

	DDRD |= (1 << PD3);

	TCCR2A = 0;
	TCCR2B = 0;

	TCNT2 = 0;

	// Fast PWM
	TCCR2A |= (1 << COM2A1);
	TCCR2A |= (1 << COM2B1);

	TCCR2A |= (1 << WGM21);
	TCCR2A |= (1 << WGM20);

	// Prescaler 1024
	TCCR2B |= (1 << CS22);
	TCCR2B |= (1 << CS21);
	TCCR2B |= (1 << CS20);

	// Posicion inicial
	OCR2A = 25;
	OCR2B = 25;
}

void PWM_writeServo(uint8_t servo, uint16_t valor_adc)
{
	// =====================================
	// ROTATIVO D9
	// =====================================

	if (servo == SERVO_1)
	{
		OCR1A = SERVO1_MIN +
		((uint32_t)valor_adc *
		(SERVO1_MAX - SERVO1_MIN)) / 1023;
	}

	// =====================================
	// BRAZO D10
	// =====================================

	else if (servo == SERVO_2)
	{
		OCR1B = SERVO2_MIN +
		((uint32_t)valor_adc *
		(SERVO2_MAX - SERVO2_MIN)) / 1023;
	}

	// =====================================
	// ARTICULACION D11
	// =====================================

	else if (servo == SERVO_3)
	{
		OCR2A = SERVO3_MIN +
		((uint32_t)valor_adc *
		(SERVO3_MAX - SERVO3_MIN)) / 1023;
	}

	// =====================================
	// GARRA D3
	// =====================================

	else if (servo == SERVO_4)
	{
		OCR2B = SERVO4_MIN +
		((uint32_t)valor_adc *
		(SERVO4_MAX - SERVO4_MIN)) / 1023;
	}
}

void PWM_writeServo8(uint8_t servo, uint8_t valor)
{
	// =====================================
	// ROTATIVO D9
	// =====================================

	if (servo == SERVO_1)
	{
		OCR1A = SERVO1_MIN +
		((uint32_t)valor *
		(SERVO1_MAX - SERVO1_MIN)) / 255;
	}

	// =====================================
	// BRAZO D10
	// =====================================

	else if (servo == SERVO_2)
	{
		OCR1B = SERVO2_MIN +
		((uint32_t)valor *
		(SERVO2_MAX - SERVO2_MIN)) / 255;
	}

	// =====================================
	// ARTICULACION D11
	// =====================================

	else if (servo == SERVO_3)
	{
		OCR2A = SERVO3_MIN +
		((uint32_t)valor *
		(SERVO3_MAX - SERVO3_MIN)) / 255;
	}

	// =====================================
	// GARRA D3
	// =====================================

	else if (servo == SERVO_4)
	{
		OCR2B = SERVO4_MIN +
		((uint32_t)valor *
		(SERVO4_MAX - SERVO4_MIN)) / 255;
	}
}