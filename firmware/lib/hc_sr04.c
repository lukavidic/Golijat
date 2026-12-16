#include "hc_sr04.h"

/* mikroC PRO for dsPIC hardware pin aliases. */
sbit HC_TRIG_PIN at LATA0_bit;
sbit HC_TRIG_DIR at TRISA0_bit;
sbit HC_ECHO_PIN at RA1_bit;
sbit HC_ECHO_DIR at TRISA1_bit;

#define TIMER1_PRESCALER 64.0
#define TIMER1_TICK_US (TIMER1_PRESCALER * 1000000.0 / HC_SR04_FCY_HZ)
#define ECHO_START_TIMEOUT_TICKS ((unsigned int)(30000.0 / TIMER1_TICK_US))
#define ECHO_HIGH_TIMEOUT_TICKS  ((unsigned int)(25000.0 / TIMER1_TICK_US))
#define MIN_ECHO_TICKS ((unsigned int)( \
    (HC_SR04_MIN_CM * 58UL * \
    (HC_SR04_FCY_HZ / 1000UL) + \
    TIMER1_PRESCALER * 1000UL - 1UL) / \
    (TIMER1_PRESCALER * 1000UL)))


void HC_SR04_Init(void) {
    /* Set output latch before enabling the output driver. */
    HC_TRIG_PIN = 0;
    HC_TRIG_DIR = 0;
    HC_ECHO_DIR = 1;

    /* Timer1: internal instruction clock, prescaler 1:64, stopped.
     * At Fcy = 4 MHz one timer tick is 16 us. */
    T1CON = 0x0020;
    TMR1 = 0;
    PR1 = 0xFFFF;
    T1IE_bit = 0;
    T1IF_bit = 0;
}

float HC_SR04_ReadCm(void) {
    unsigned int pulse_ticks;
    float distance_cm;

    /* Reject a stale HIGH echo before issuing a new trigger. */
    if (HC_ECHO_PIN) {
        return HC_SR04_ERROR;
    }

    HC_TRIG_PIN = 0;
    Delay_us(2);
    HC_TRIG_PIN = 1;
    Delay_us(10);
    HC_TRIG_PIN = 0;

    /* Start Timer1 and wait for the rising edge of ECHO. */
    TMR1 = 0;
    T1IF_bit = 0;
    T1CON = 0x8020;
    while (!HC_ECHO_PIN) {
        if (TMR1 >= ECHO_START_TIMEOUT_TICKS) {
            T1CON = 0x0020;
            return HC_SR04_ERROR;
        }
    }

    /* Measure the duration of the HIGH echo pulse. */
    TMR1 = 0;
    while (HC_ECHO_PIN) {
        if (TMR1 >= ECHO_HIGH_TIMEOUT_TICKS) {
            T1CON = 0x0020;
            return HC_SR04_ERROR;
        }
    }
    T1CON = 0x0020;
    pulse_ticks = TMR1;

       if (pulse_ticks < MIN_ECHO_TICKS) {

        return HC_SR04_ERROR;
    }

    /* Round-trip echo time in microseconds divided by 58 gives cm. */
    distance_cm = (pulse_ticks * TIMER1_TICK_US) / 58.0;
  if (distance_cm < HC_SR04_MIN_CM ||
    distance_cm > HC_SR04_MAX_CM) {
    return HC_SR04_ERROR;
}
    return distance_cm;
}