#include "servo.h"

// Za Fosc = 8 MHz -> Fcy = 4 MHz.
// Sa Timer2 preskalerom 1:8 -> Ftimer = 500 kHz (1 tick = 2 us).
// Perioda PWM-a 50 Hz (20 ms = 20000 us) -> 20000 / 2 = 10000 tickova -> PR2 = 9999.
#define SERVO_PR2          9999
#define SERVO_MIN_PULSE_US 1000
#define SERVO_MAX_PULSE_US 2000
#define SERVO_MIN_TICKS    500   // 1000 us / 2 us = 500 tickova (0 stepeni)
#define SERVO_MAX_TICKS    1000  // 2000 us / 2 us = 1000 tickova (180 stepeni)

void Servo_Init(void) {
    // Pin RD0 (OC1) kao izlaz
    TRISDbits.TRISD0 = 0;
    LATDbits.LATD0 = 0;

    // Iskljuci OC1 i Timer2 prije konfiguracije
    OC1CONbits.OCM = 0b000;
    T2CONbits.TON = 0;

    // Konfiguracija Timer2 (preskaler 1:8, interni takt Fcy)
    T2CONbits.TCS = 0;
    T2CONbits.TGATE = 0;
    T2CONbits.TCKPS = 0b01; // Preskaler 1:8
    TMR2 = 0;
    PR2 = SERVO_PR2;

    // Pocetni polozaj: 90 stepeni (1500 us -> 750 tickova)
    OC1R = 750;
    OC1RS = 750;

    // Konfiguracija OC1 u PWM modu bez fault pina (Timer2 kao izvor takta)
    OC1CONbits.OCTSEL = 0;   // Timer2
    OC1CONbits.OCM = 0b110;  // PWM mode on OC1, Fault pin disabled

    // Pokreni Timer2
    T2CONbits.TON = 1;
}

void Servo_SetPulseUs(uint16_t pulse_us) {
    uint16_t ticks;

    // Ogranici sirinu impulsa na sigurni opseg (1000 - 2000 us)
    if (pulse_us < SERVO_MIN_PULSE_US) {
        pulse_us = SERVO_MIN_PULSE_US;
    } else if (pulse_us > SERVO_MAX_PULSE_US) {
        pulse_us = SERVO_MAX_PULSE_US;
    }

    // Konverzija mikrosekundi u tickove (1 tick = 2 us)
    ticks = pulse_us / 2;

    OC1RS = ticks;
}

void Servo_SetAngle(uint8_t angle) {
    uint16_t pulse_us;

    if (angle > 180) {
        angle = 180;
    }

    // Linearno mapiranje 0 - 180 stepeni u 1000 - 2000 us
    pulse_us = SERVO_MIN_PULSE_US + ((uint32_t)angle * (SERVO_MAX_PULSE_US - SERVO_MIN_PULSE_US)) / 180;

    Servo_SetPulseUs(pulse_us);
}