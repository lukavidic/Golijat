#ifndef HC_SR04_H
#define HC_SR04_H

/* Instruction cycle frequency (Fcy = Fosc / 2 on dsPIC33F).
 * Match this value to the actual oscillator/PLL configuration. */
#ifndef HC_SR04_FCY_HZ
#define HC_SR04_FCY_HZ 4000000UL
#endif

#define HC_SR04_MIN_CM   3.0
#define HC_SR04_MAX_CM 400.0

#define HC_SR04_ERROR  (-1.0)

/* Initialize RA0 (TRIG), RA1 (ECHO), and Timer1.
 * Timer1 is reserved exclusively for this driver. */
void HC_SR04_Init(void);

/* Return distance in cm, or HC_SR04_ERROR on timeout/out of range.
 * Allow at least 60 ms between triggers. */
float HC_SR04_ReadCm(void);

#endif