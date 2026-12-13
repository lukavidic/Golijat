// ir_dist.c - biblioteka za IR distance click
#include "ir_dist.h"

#define IR_BROJ_TACAKA  10
#define IR_ADC_PREBLIZU 660   // iznad ovoga je meta blize od 10 cm
#define IR_ADC_NEMA     65    // ispod ovoga nema mete (dalje od ~120 cm, 150 cm daje ~57)

// Kalibraciona tabela (izmjereno): ADC opada kako udaljenost raste
const unsigned int ir_adc[IR_BROJ_TACAKA] = {639, 415, 315, 221, 165, 141, 127, 106, 85, 76};
const unsigned int ir_cm [IR_BROJ_TACAKA] = { 10,  15,  20,  30,  40,  50,  60,  80, 100, 120};

void ir_init(void) {
  AD1PCFGLbits.PCFG8 = 0;     // AN8 analogni ulaz   (PIC24: ANSBbits.ANSB15 = 1)
  TRISBbits.TRISB8   = 1;     // RB8 ulaz            (PIC24: TRISBbits.TRISB15 = 1)
  ADC1_Init();
}

unsigned int ir_read_adc(void) {
  unsigned long sum = 0;
  unsigned int i;

  for (i = 0; i < IR_UZORCI; i++) {
    sum += ADC1_Get_Sample(IR_KANAL);
    Delay_ms(1);
  }
  return sum / IR_UZORCI;
}

unsigned int ir_adc_to_cm(unsigned int adc) {
  unsigned int i;
  unsigned long cm;

  if (adc > IR_ADC_PREBLIZU)                return IR_PREBLIZU;    // blize od 10 cm
  if (adc >= ir_adc[0])                     return ir_cm[0];       // oko 10 cm
  if (adc < IR_ADC_NEMA)                    return IR_NEMA_METE;   // nista ispred
  if (adc <= ir_adc[IR_BROJ_TACAKA - 1])    return ir_cm[IR_BROJ_TACAKA - 1];  // oko 120 cm

  // nadji izmedju koje dvije tacke je adc i racunaj linearno izmedju njih
  for (i = 0; i < IR_BROJ_TACAKA - 1; i++) {
    if (adc <= ir_adc[i] && adc >= ir_adc[i + 1]) {
      cm = ir_cm[i] + (unsigned long)(ir_adc[i] - adc) * (ir_cm[i + 1] - ir_cm[i])
                      / (ir_adc[i] - ir_adc[i + 1]);
      return cm;
    }
  }
  return IR_NEMA_METE;
}

unsigned int ir_read_cm(void) {
  return ir_adc_to_cm(ir_read_adc());
}