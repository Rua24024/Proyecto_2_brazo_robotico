#include "servo.h"

volatile uint16_t servo_ticks[NUM_SERVOS] = {3000, 3000, 3000, 3000};

volatile uint8_t servo_actual = 0;
volatile uint8_t en_descanso = 1;
volatile uint16_t tiempo_usado_ticks = 0;

void apagar_todos_servos(void);
void encender_servo(uint8_t servo);

void Servo_init(void)
{
	// Servo 1 -> D9  -> PB1
	// Servo 2 -> D10 -> PB2
	// Servo 3 -> D11 -> PB3
	DDRB |= (1 << PB1) | (1 << PB2) | (1 << PB3);

	// Servo 4 -> D3 -> PD3
	DDRD |= (1 << PD3);

	apagar_todos_servos();

	TCCR1A = 0;
	TCCR1B = 0;
	TCNT1 = 0;

	// Timer1 modo normal
	// Prescaler 8
	// 16 MHz / 8 = 2 MHz
	// 1 tick = 0.5 us
	TCCR1B |= (1 << CS11);

	OCR1A = TCNT1 + 40000; // primer frame de 20 ms

	TIMSK1 |= (1 << OCIE1A);

	sei();
}

void Servo_write(uint8_t servo, uint8_t posicion)
{
	uint16_t pulso_us;

	if (servo >= NUM_SERVOS)
	{
		return;
	}

	// Rango amplio para 180 grados
	// 0   -> 500 us
	// 255 -> 2500 us
	pulso_us = 500 + ((uint32_t)posicion * 2000) / 255;

	Servo_writeMicroseconds(servo, pulso_us);
}

void Servo_writeMicroseconds(uint8_t servo, uint16_t us)
{
	uint16_t ticks;

	if (servo >= NUM_SERVOS)
	{
		return;
	}

	if (us < 500)
	{
		us = 500;
	}

	if (us > 2500)
	{
		us = 2500;
	}

	// 1 tick = 0.5 us
	ticks = us * 2;

	cli();
	servo_ticks[servo] = ticks;
	sei();
}

void apagar_todos_servos(void)
{
	PORTB &= ~((1 << PB1) | (1 << PB2) | (1 << PB3));
	PORTD &= ~(1 << PD3);
}

void encender_servo(uint8_t servo)
{
	if (servo == 0)
	{
		PORTB |= (1 << PB1); // D9
	}
	else if (servo == 1)
	{
		PORTB |= (1 << PB2); // D10
	}
	else if (servo == 2)
	{
		PORTB |= (1 << PB3); // D11
	}
	else if (servo == 3)
	{
		PORTD |= (1 << PD3); // D3
	}
}

ISR(TIMER1_COMPA_vect)
{
	uint16_t pulso_actual;

	if (en_descanso == 1)
	{
		servo_actual = 0;
		tiempo_usado_ticks = 0;
		en_descanso = 0;

		encender_servo(servo_actual);

		pulso_actual = servo_ticks[servo_actual];
		tiempo_usado_ticks += pulso_actual;

		OCR1A += pulso_actual;
	}
	else
	{
		apagar_todos_servos();

		servo_actual++;

		if (servo_actual < NUM_SERVOS)
		{
			encender_servo(servo_actual);

			pulso_actual = servo_ticks[servo_actual];
			tiempo_usado_ticks += pulso_actual;

			OCR1A += pulso_actual;
		}
		else
		{
			en_descanso = 1;

			if (tiempo_usado_ticks < 40000)
			{
				OCR1A += (40000 - tiempo_usado_ticks);
			}
			else
			{
				OCR1A += 1000;
			}
		}
	}
}