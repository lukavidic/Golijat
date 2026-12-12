#include "../../lib/servo.h"

void main(void) {
    // Svi analogni ulazi kao digitalni I/O
    AD1PCFGL = 0xFFFF;
    AD1PCFGH = 0xFFFF;
    AD2PCFGL = 0xFFFF;

    // RC1, RC2, RC3 kao ulazi za tastere
    TRISCbits.TRISC1 = 1;
    TRISCbits.TRISC2 = 1;
    TRISCbits.TRISC3 = 1;

    // RA0, RA1, RA2 kao izlazi za LED indikaciju
    TRISAbits.TRISA0 = 0;
    TRISAbits.TRISA1 = 0;
    TRISAbits.TRISA2 = 0;

    Servo_Init();

    // Pocetni polozaj: 90 stepeni
    Servo_SetAngle(90);
    LATA = 0x0002;

    while (1) {
        if (PORTCbits.RC1 == 0) {        // Taster RC1 pritisnut (0V) = 0 stepeni
            Servo_SetAngle(0);
            LATA = 0x0001;
            Delay_ms(200);
        } else if (PORTCbits.RC2 == 0) { // Taster RC2 pritisnut (0V) = 90 stepeni
            Servo_SetAngle(90);
            LATA = 0x0002;
            Delay_ms(200);
        } else if (PORTCbits.RC3 == 0) { // Taster RC3 pritisnut (0V) = 180 stepeni
            Servo_SetAngle(180);
            LATA = 0x0004;
            Delay_ms(200);
        }
    }
}