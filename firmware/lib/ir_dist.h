// ir_dist.h - biblioteka za IR distance click (Sharp GP2Y0A60SZ0F)
// Senzor daje analogni napon, MCU ga cita preko ADC-a.
// Kalibracija: bijela meta, napajanje senzora 3.3 V, 10-bit ADC (11.12.2026.)

#ifndef IR_DIST_H
#define IR_DIST_H

#define IR_KANAL        8     // AN8 = RB8 (EasyPIC, mikroBUS 1). Na PIC24 ploci: AN9 = RB15
#define IR_UZORCI       16    // broj uzoraka za usrednjavanje

#define IR_PREBLIZU     0     // meta blize od 10 cm
#define IR_NEMA_METE    999   // nema mete ili je dalje od 120 cm

void ir_init(void);                            // podesava pin i ADC
unsigned int ir_read_adc(void);                // vraca usrednjenu ADC vrijednost (0-1023)
unsigned int ir_adc_to_cm(unsigned int adc);   // pretvara ADC vrijednost u cm (10-120), 0 ili 999
unsigned int ir_read_cm(void);                 // mjeri i vraca udaljenost u cm

#endif