                                    #include "servo.h"

// Za Fosc = 10 MHz -> Fcy = 5 MHz.
// Sa Timer2 preskalerom 1:8 -> Ftimer = 625 kHz (1 tick = 1.6 us).
// Perioda 20 ms (20000 us) = 20000 / 1.6 = 12500 tikova -> PR2 = 12499.
#define SERVO_PERIOD_TICKS   12499U
#define SERVO_MIN_PULSE_US   1000U   // 0 stepeni
#define SERVO_MAX_PULSE_US   2000U   // 180 stepeni

void Servo_Init(void) {
    TRISDbits.TRISD0 = 0;   // RD0 (OC1) kao izlaz

    OC1CON = 0x0000;        // Iskljuci OC1 prije podesavanja
    T2CON  = 0x0000;        // Iskljuci Timer2

    TMR2 = 0;
    PR2  = SERVO_PERIOD_TICKS;
    T2CONbits.TCKPS = 0b01; // Preskaler 1:8

    // Pocetni polozaj: 90 stepeni (1500 us / 1.6 = 938 tikova)
    OC1R  = 938U;
    OC1RS = 938U;

    OC1CONbits.OCTSEL = 0;      // Timer2 kao izvor takta za OC1
    OC1CONbits.OCM    = 0b110;  // PWM mode bez fault pina

    T2CONbits.TON = 1;          // Pokreni Timer2
}

void Servo_SetPulseUs(uint16_t pulse_us) {
    if (pulse_us < SERVO_MIN_PULSE_US) {
        pulse_us = SERVO_MIN_PULSE_US;
    } else if (pulse_us > SERVO_MAX_PULSE_US) {
        pulse_us = SERVO_MAX_PULSE_US;
    }

    // Broj tikova = pulse_us / 1.6 = (pulse_us * 5) / 8
    OC1RS = (uint16_t)(((uint32_t)pulse_us * 5UL) / 8UL);
}

void Servo_SetAngle(uint8_t angle) {
    uint16_t pulse_us;

    if (angle > 180U) {
        angle = 180U;
    }

    pulse_us = SERVO_MIN_PULSE_US + (((uint32_t)angle * 1000UL) / 180UL);
    Servo_SetPulseUs(pulse_us);
}