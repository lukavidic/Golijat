#include "lib/hc_sr04.h"

/* Convert a valid, non-negative distance to ASCII with two decimals.
 * The output buffer must have room for at least 7 characters (400.00\0).
 * Kept in the application because the sensor driver returns a float. */
void DistanceToAscii(float d, char *text) {
    unsigned long scaled;
    unsigned long whole;
    unsigned int fraction;
    char temp[12];
    unsigned int i;
    unsigned int j;

    i = 0;
    j = 0;
    scaled = (unsigned long)(d * 100.0 + 0.5);
    whole = scaled / 100UL;
    fraction = (unsigned int)(scaled % 100UL);

    do {
        temp[i++] = (whole % 10UL) + '0';
        whole /= 10UL;
    } while (whole > 0);

    while (i > 0) {
        text[j++] = temp[--i];
    }

    text[j++] = '.';
    text[j++] = (fraction / 10) + '0';
    text[j++] = (fraction % 10) + '0';
    text[j] = '\0';
}

void main() {
    float dist;
    char tekst_ispis[20];

    /* Preserve the original test project's ADC port configuration. */
    AD1PCFGL = 0xFFFF;

    /* UART1: RF2 = RX, RF3 = TX, 9600 baud. */
    TRISF.B2 = 1;
    TRISF.B3 = 0;
    UART1_Init(9600);
    Delay_ms(100);

    HC_SR04_Init();
    UART1_Write_Text("Merenje udaljenosti zapoceto...\r\n");

    while (1) {
        dist = HC_SR04_ReadCm();
        if (dist < 0.0) {
            UART1_Write_Text("Greska: Senzor ne odgovara ili je van opsega!\r\n");
        } else {
            DistanceToAscii(dist, tekst_ispis);
            UART1_Write_Text("Udaljenost: ");
            UART1_Write_Text(tekst_ispis);
            UART1_Write_Text(" cm\r\n");
        }
        Delay_ms(500);
    }
}