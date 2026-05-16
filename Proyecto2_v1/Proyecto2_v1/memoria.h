#ifndef MEMORIA_H_
#define MEMORIA_H_

#include <avr/io.h>
#include <avr/eeprom.h>
#include <stdint.h>

void EEPROM_guardarRotativo(uint8_t posicion);
void EEPROM_guardarBrazo(uint8_t posicion);
void EEPROM_guardarArticulacion(uint8_t posicion);
void EEPROM_guardarGarra(uint8_t posicion);
void EEPROM_guardarTodos(uint8_t posicion);

void EEPROM_cargarRotativo(uint8_t posicion);
void EEPROM_cargarBrazo(uint8_t posicion);
void EEPROM_cargarArticulacion(uint8_t posicion);
void EEPROM_cargarGarra(uint8_t posicion);
void EEPROM_cargarTodos(uint8_t posicion);

#endif