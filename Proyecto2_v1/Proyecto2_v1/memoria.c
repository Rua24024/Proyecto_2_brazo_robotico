#include "memoria.h"

// Cada posicion guarda:
// rotativo = 2 bytes
// brazo = 2 bytes
// articulacion = 1 byte
// garra = 1 byte
// Total por posicion = 6 bytes

#define BLOQUE_POSICION 6

#define OFFSET_ROTATIVO     0
#define OFFSET_BRAZO        2
#define OFFSET_ARTICULACION 4
#define OFFSET_GARRA        5

uint16_t direccion_base(uint8_t posicion)
{
	if (posicion > 3)
	{
		posicion = 0;
	}

	return posicion * BLOQUE_POSICION;
}

void EEPROM_guardarRotativo(uint8_t posicion)
{
	uint16_t dir = direccion_base(posicion) + OFFSET_ROTATIVO;
	eeprom_write_word((uint16_t*)dir, OCR1A);
}

void EEPROM_guardarBrazo(uint8_t posicion)
{
	uint16_t dir = direccion_base(posicion) + OFFSET_BRAZO;
	eeprom_write_word((uint16_t*)dir, OCR1B);
}

void EEPROM_guardarArticulacion(uint8_t posicion)
{
	uint16_t dir = direccion_base(posicion) + OFFSET_ARTICULACION;
	eeprom_write_byte((uint8_t*)dir, OCR2A);
}

void EEPROM_guardarGarra(uint8_t posicion)
{
	uint16_t dir = direccion_base(posicion) + OFFSET_GARRA;
	eeprom_write_byte((uint8_t*)dir, OCR2B);
}

void EEPROM_guardarTodos(uint8_t posicion)
{
	EEPROM_guardarRotativo(posicion);
	EEPROM_guardarBrazo(posicion);
	EEPROM_guardarArticulacion(posicion);
	EEPROM_guardarGarra(posicion);
}

void EEPROM_cargarRotativo(uint8_t posicion)
{
	uint16_t dir = direccion_base(posicion) + OFFSET_ROTATIVO;
	OCR1A = eeprom_read_word((uint16_t*)dir);
}

void EEPROM_cargarBrazo(uint8_t posicion)
{
	uint16_t dir = direccion_base(posicion) + OFFSET_BRAZO;
	OCR1B = eeprom_read_word((uint16_t*)dir);
}

void EEPROM_cargarArticulacion(uint8_t posicion)
{
	uint16_t dir = direccion_base(posicion) + OFFSET_ARTICULACION;
	OCR2A = eeprom_read_byte((uint8_t*)dir);
}

void EEPROM_cargarGarra(uint8_t posicion)
{
	uint16_t dir = direccion_base(posicion) + OFFSET_GARRA;
	OCR2B = eeprom_read_byte((uint8_t*)dir);
}

void EEPROM_cargarTodos(uint8_t posicion)
{
	EEPROM_cargarRotativo(posicion);
	EEPROM_cargarBrazo(posicion);
	EEPROM_cargarArticulacion(posicion);
	EEPROM_cargarGarra(posicion);
}