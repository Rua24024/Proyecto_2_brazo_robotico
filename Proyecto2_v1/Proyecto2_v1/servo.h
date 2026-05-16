#ifndef SERVO_H_
#define SERVO_H_

#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>

#define NUM_SERVOS 4

void Servo_init(void);
void Servo_write(uint8_t servo, uint8_t posicion);
void Servo_writeMicroseconds(uint8_t servo, uint16_t us);

#endif