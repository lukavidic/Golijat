// test_ir_servo.c - integracioni test: IR senzor na servu
// EasyPIC Fusion v7, dsPIC33FJ256GP710A, 8 MHz
#include "../../lib/servo.h"
#include "../../lib/ir_dist.h"

unsigned int ugao, cm;
char txt[7];

void main() {
  AD1PCFGL = 0xFFFF;        // sve digitalno (mora prije ir_init)
  AD1PCFGH = 0xFFFF;
  AD2PCFGL = 0xFFFF;

  TRISCbits.TRISC1 = 1;     // tasteri
  TRISCbits.TRISC2 = 1;
  TRISCbits.TRISC3 = 1;
  TRISAbits.TRISA0 = 0;     // LED
  TRISAbits.TRISA1 = 0;
  TRISAbits.TRISA2 = 0;

  ir_init();                // vraca AN8 na analogni
  Servo_Init();             // servo na 90
  ugao = 90;
  LATA = 0x0002;

  UART1_Init(9600);
  Delay_ms(200);
  UART1_Write_Text("Test IR + servo\r\n");

  while (1) {
    if (PORTCbits.RC1 == 0) {
      ugao = 0;
      LATA = 0x0001;
    } else if (PORTCbits.RC2 == 0) {
      ugao = 90;
      LATA = 0x0002;
    } else if (PORTCbits.RC3 == 0) {
      ugao = 180;
      LATA = 0x0004;
    }

    Servo_SetAngle(ugao);
    Delay_ms(300);          // da se servo smiri
    cm = ir_read_cm();

    WordToStr(ugao, txt);
    UART1_Write_Text("ugao: ");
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
  }
}