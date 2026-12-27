// test_joycar.c - Jedinicni test biblioteke za upravljanje motorima Joy-Car vozila
// Hardver: EasyPIC Fusion v7 (dsPIC33FJ256GP710A, Fosc = 8 MHz)
// Povezivanje:
//   - I2C1: RG2 (SCL1) -> Joy-Car Pin 19 (SCL)
//           RG3 (SDA1) -> Joy-Car Pin 20 (SDA)
//           GND        -> Joy-Car GND
//   - LED indikacija na PORTA (RA0 - RA3):
//           RA0 (0b0001) -> Naprijed (srednja brzina)
//           RA1 (0b0010) -> Nazad
//           RA2 (0b0100) -> Okret lijevo / Spin lijevo
//           RA3 (0b1000) -> Okret desno / Spin desno
//           RA0+RA3 (0b1001) -> Naprijed (veca brzina)
//           Sve ugasene (0x00) -> Stop

#include "../../lib/joycar.h"

void main() {
    // Sve analogne pinove postavi u digitalni mod
    AD1PCFGL = 0xFFFF;
    AD1PCFGH = 0xFFFF;

    // Podesi RA0 - RA3 kao izlazne pinove za LED indikaciju
    TRISAbits.TRISA0 = 0;
    TRISAbits.TRISA1 = 0;
    TRISAbits.TRISA2 = 0;
    TRISAbits.TRISA3 = 0;
    LATA &= 0xFFF0;

    // Inicijalizacija I2C1 komunikacije i Joy-Car PWM kontrolera
    JoyCar_Init();
    Delay_ms(1000);

    while (1) {
        // 1. Naprijed (srednja brzina: 140 / 255)
        JoyCar_SetSpeed(140);
        LATA = (LATA & 0xFFF0) | 0x01;      // RA0 ON
        JoyCar_Forward();
        Delay_ms(2000);

        // Pauza (Stop)
        LATA &= 0xFFF0;
        JoyCar_Stop();
        Delay_ms(1000);

        // 2. Nazad (brzina: 140 / 255)
        LATA = (LATA & 0xFFF0) | 0x02;      // RA1 ON
        JoyCar_Backward();
        Delay_ms(2000);

        // Pauza (Stop)
        LATA &= 0xFFF0;
        JoyCar_Stop();
        Delay_ms(1000);

        // 3. Blagi okret lijevo
        LATA = (LATA & 0xFFF0) | 0x04;      // RA2 ON
        JoyCar_TurnLeft();
        Delay_ms(1500);

        // Pauza (Stop)
        LATA &= 0xFFF0;
        JoyCar_Stop();
        Delay_ms(800);

        // 4. Blagi okret desno
        LATA = (LATA & 0xFFF0) | 0x08;      // RA3 ON
        JoyCar_TurnRight();
        Delay_ms(1500);

        // Pauza (Stop)
        LATA &= 0xFFF0;
        JoyCar_Stop();
        Delay_ms(800);

        // 5. Okret u mjestu ulijevo (Spin Left)
        LATA = (LATA & 0xFFF0) | 0x05;      // RA0 + RA2 ON
        JoyCar_SpinLeft();
        Delay_ms(1500);

        // Pauza (Stop)
        LATA &= 0xFFF0;
        JoyCar_Stop();
        Delay_ms(800);

        // 6. Okret u mjestu udesno (Spin Right)
        LATA = (LATA & 0xFFF0) | 0x0A;      // RA1 + RA3 ON
        JoyCar_SpinRight();
        Delay_ms(1500);

        // Pauza (Stop)
        LATA &= 0xFFF0;
        JoyCar_Stop();
        Delay_ms(1000);

        // 7. Test promjene brzine: Naprijed vecom brzinom (220 / 255)
        JoyCar_SetSpeed(220);
        LATA = (LATA & 0xFFF0) | 0x09;      // RA0 + RA3 ON
        JoyCar_Forward();
        Delay_ms(2000);

        // Kraj ciklusa - duza pauza prije ponavljanja
        LATA &= 0xFFF0;
        JoyCar_Stop();
        Delay_ms(3000);
    }
}