/*
 * BrazoRobotico.c
 *
 * Created:
 * Author: Sebastian Ruano
 * Description: Brazo robotico con ADC, PWM, EEPROM, UART, Adafruit y LED indicador
 */

/****************************************/
// Encabezado (Libraries)

#define F_CPU 16000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>

#include "adc.h"
#include "pwm.h"
#include "uart.h"
#include "memoria.h"
#include "led.h"

/****************************************/
// Function prototypes

#define BOTON_MODO PD7

#define POT_1 0   // A0 -> Rotativo D9
#define POT_2 1   // A1 -> Brazo D10
#define POT_3 2   // A2 -> Articulacion D11
#define POT_4 3   // A3 -> Garra D3

void setup(void);
void revisar_boton(void);
void modo_manual(void);
void modo_eeprom(void);
void modo_adafruit(void);
void revisar_comandos_eeprom(void);
void mostrarComandos(void);

/****************************************/
// Variables Globales

uint8_t modo = MODO_MANUAL;

/****************************************/
// Main Function

int main(void)
{
	setup();

	while (1)
	{
		revisar_boton();

		LED_setModo(modo);

		switch (modo)
		{
			case MODO_MANUAL:
				modo_manual();
			break;

			case MODO_EEPROM:
				modo_eeprom();
			break;

			case MODO_ADAFRUIT:
				modo_adafruit();
			break;

			default:
				modo = MODO_MANUAL;
			break;
		}
	}
}

/****************************************/
// NON-Interrupt subroutines

void setup(void)
{
	ADC_init();
	PWM_init();
	UART_init();
	LED_init();

	DDRD &= ~(1 << BOTON_MODO);
	PORTD |= (1 << BOTON_MODO);

	mostrarComandos();

	sei();
}

void revisar_boton(void)
{
	static uint8_t boton_anterior = 1;
	static uint8_t boton_bloqueado = 0;
	static uint16_t rebote = 0;

	uint8_t boton_actual = (PIND & (1 << BOTON_MODO)) ? 1 : 0;

	if (rebote > 0)
	{
		rebote--;
		return;
	}

	if ((boton_actual == 0) && (boton_anterior == 1) && (boton_bloqueado == 0))
	{
		boton_bloqueado = 1;
		rebote = 800;

		modo++;

		if (modo > MODO_ADAFRUIT)
		{
			modo = MODO_MANUAL;
		}

		if (modo == MODO_MANUAL)
		{
			UART_writeText("\r\nModo manual\r\n");
		}
		else if (modo == MODO_EEPROM)
		{
			UART_writeText("\r\nModo EEPROM\r\n");
			UART_writeText("Esperando comando de carga...\r\n");
		}
		else if (modo == MODO_ADAFRUIT)
		{
			UART_writeText("\r\nModo Adafruit/UART\r\n");
		}
	}

	if (boton_actual == 1)
	{
		boton_bloqueado = 0;
	}

	boton_anterior = boton_actual;
}

void modo_manual(void)
{
	uint16_t pot1 = ADC_read(POT_1);
	uint16_t pot2 = ADC_read(POT_2);
	uint16_t pot3 = ADC_read(POT_3);
	uint16_t pot4 = ADC_read(POT_4);

	PWM_writeServo(SERVO_1, pot1);
	PWM_writeServo(SERVO_2, pot2);
	PWM_writeServo(SERVO_3, pot3);
	PWM_writeServo(SERVO_4, pot4);

	if (UART_available())
	{
		revisar_comandos_eeprom();
	}
}

void modo_eeprom(void)
{
	if (UART_available())
	{
		revisar_comandos_eeprom();
	}
}

void modo_adafruit(void)
{
	if (UART_available())
	{
		char servo = UART_readChar();

		while (!UART_available());
		uint8_t valor = UART_readChar();

		if (servo == '1')
		{
			PWM_writeServo8(SERVO_1, valor); // Rotativo D9
		}
		else if (servo == '2')
		{
			PWM_writeServo8(SERVO_2, valor); // Brazo D10
		}
		else if (servo == '3')
		{
			PWM_writeServo8(SERVO_3, valor); // Articulacion D11
		}
		else if (servo == '4')
		{
			PWM_writeServo8(SERVO_4, valor); // Garra D3
		}
	}
}

void revisar_comandos_eeprom(void)
{
	static char comando = 0;

	char dato = UART_readChar();

	if (dato == '\r' || dato == '\n')
	{
		return;
	}

	if (comando == 0)
	{
		comando = dato;
		return;
	}

	char numero = dato;

	if (numero < '1' || numero > '4')
	{
		UART_writeText("\r\nPosicion invalida. Use 1, 2, 3 o 4\r\n");
		comando = 0;
		return;
	}

	uint8_t posicion = numero - '1';

	if (comando == 'R')
	{
		EEPROM_guardarRotativo(posicion);
		UART_writeText("\r\nRotativo guardado\r\n");
	}
	else if (comando == 'B')
	{
		EEPROM_guardarBrazo(posicion);
		UART_writeText("\r\nBrazo guardado\r\n");
	}
	else if (comando == 'A')
	{
		EEPROM_guardarArticulacion(posicion);
		UART_writeText("\r\nArticulacion guardada\r\n");
	}
	else if (comando == 'G')
	{
		EEPROM_guardarGarra(posicion);
		UART_writeText("\r\nGarra guardada\r\n");
	}
	else if (comando == 'T')
	{
		EEPROM_guardarTodos(posicion);
		UART_writeText("\r\nTodos guardados\r\n");
	}
	else if (comando == 'r')
	{
		EEPROM_cargarRotativo(posicion);
		UART_writeText("\r\nRotativo cargado\r\n");
	}
	else if (comando == 'b')
	{
		EEPROM_cargarBrazo(posicion);
		UART_writeText("\r\nBrazo cargado\r\n");
	}
	else if (comando == 'a')
	{
		EEPROM_cargarArticulacion(posicion);
		UART_writeText("\r\nArticulacion cargada\r\n");
	}
	else if (comando == 'g')
	{
		EEPROM_cargarGarra(posicion);
		UART_writeText("\r\nGarra cargada\r\n");
	}
	else if (comando == 't')
	{
		EEPROM_cargarTodos(posicion);
		UART_writeText("\r\nTodos cargados\r\n");
	}
	else
	{
		UART_writeText("\r\nComando invalido\r\n");
	}

	comando = 0;
}

void mostrarComandos(void)
{
	UART_writeText(" BRAZO ROBOTICO\r\n");

	UART_writeText("\r\nMODOS:\r\n");
	UART_writeText("LED apagado -> Manual\r\n");
	UART_writeText("LED medio   -> EEPROM\r\n");
	UART_writeText("LED maximo  -> Adafruit\r\n");

	UART_writeText("\r\nCONTROL MANUAL:\r\n");
	UART_writeText("A0 -> Rotativo \r\n");
	UART_writeText("A1 -> Brazo \r\n");
	UART_writeText("A2 -> Articulacion \r\n");
	UART_writeText("A3 -> Garra \r\n");

	UART_writeText("\r\nGUARDAR EEPROM:\r\n");
	UART_writeText("R1 R2 R3 R4 -> Guardar rotativo\r\n");
	UART_writeText("B1 B2 B3 B4 -> Guardar brazo\r\n");
	UART_writeText("A1 A2 A3 A4 -> Guardar articulacion\r\n");
	UART_writeText("G1 G2 G3 G4 -> Guardar garra\r\n");
	UART_writeText("T1 T2 T3 T4 -> Guardar todos\r\n");

	UART_writeText("\r\nCARGAR EEPROM:\r\n");
	UART_writeText("r1 r2 r3 r4 -> Cargar rotativo\r\n");
	UART_writeText("b1 b2 b3 b4 -> Cargar brazo\r\n");
	UART_writeText("a1 a2 a3 a4 -> Cargar articulacion\r\n");
	UART_writeText("g1 g2 g3 g4 -> Cargar garra\r\n");
	UART_writeText("t1 t2 t3 t4 -> Cargar todos\r\n");

	UART_writeText("\r\nADAFRUIT IO:\r\n");

	UART_writeText("\r\n==============================\r\n");
}

/****************************************/
// Interrupt routines