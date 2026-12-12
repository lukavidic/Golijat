                      #ifndef SERVO_H
#define SERVO_H

#include <stdint.h>

// Inicijalizuje OC1 (pin RD0) i Timer2 za PWM 50 Hz (Fosc = 10 MHz -> Fcy = 5 MHz)
void Servo_Init(void);

// Postavlja ugao servo motora (0 - 180 stepeni)
void Servo_SetAngle(uint8_t angle);

// Direktno zadaje sirinu impulsa u mikrosekundama (1000 - 2000 us)
void Servo_SetPulseUs(uint16_t pulse_us);

#endif