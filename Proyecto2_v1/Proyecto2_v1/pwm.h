#ifndef PWM_H_
#define PWM_H_

#include <avr/io.h>
#include <stdint.h>

// =========================
// Definicion de Servos
// =========================

// D9  -> Rotativo
#define SERVO_1 1

// D10 -> Brazo
#define SERVO_2 2

// D11 -> Articulacion
#define SERVO_3 3

// D3  -> Garra
#define SERVO_4 4

// =========================
// Rangos Timer1
// D9 y D10
// =========================

#define SERVO1_MIN 2000
#define SERVO1_MAX 4000

#define SERVO2_MIN 1500
#define SERVO2_MAX 3000

// =========================
// Rangos Timer2
// D11 y D3
// =========================

#define SERVO3_MIN 22
#define SERVO3_MAX 36

#define SERVO4_MIN 11
#define SERVO4_MAX 15

// =========================
// Prototipos
// =========================

void PWM_init(void);

void PWM_writeServo(uint8_t servo, uint16_t valor_adc);

void PWM_writeServo8(uint8_t servo, uint8_t valor);

#endif