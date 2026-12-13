// test_ir.c - jedinicni test za IR distance click
// EasyPIC Fusion v7, dsPIC33FJ256GP710A, 8 MHz
// Ispis preko UART1 (RF2 = RX, RF3 = TX), USB UART B, 9600 baud
#include "../../lib/ir_dist.h"

unsigned int adc_val, cm;
char txt[7];

void main() {
  ir_init();
  UART1_Init(9600);
  Delay_ms(200);
  UART1_Write_Text("Test IR senzora\r\n");

  while (1) {
    adc_val = ir_read_adc();       // jedno mjerenje
    cm = ir_adc_to_cm(adc_val);    // isto mjerenje pretvoreno u cm

    WordToStr(adc_val, txt);
    UART1_Write_Text("ADC: ");
    UART1_Write_Text(txt);

    if (cm == IR_PREBLIZU) {
      UART1_Write_Text("   blize od 10 cm\r\n");
    } else if (cm == IR_NEMA_METE) {
      UART1_Write_Text("   nema mete\r\n");
    } else {
      WordToStr(cm, txt);
      UART1_Write_Text("   cm: ");
      UART1_Write_Text(txt);
      UART1_Write_Text("\r\n");
    }

    Delay_ms(500);
  }
}