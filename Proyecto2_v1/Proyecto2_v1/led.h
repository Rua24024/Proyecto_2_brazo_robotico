#ifndef LED_H_
#define LED_H_

#include <avr/io.h>
#include <stdint.h>

#define LED_MODO PD6

#define MODO_MANUAL   0
#define MODO_EEPROM   1
#define MODO_ADAFRUIT 2

void LED_init(void);
void LED_setModo(uint8_t modo);

#endif