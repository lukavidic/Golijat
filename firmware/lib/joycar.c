// joycar.c - biblioteka za upravljanje motorima Joy-IT Joy-Car vozila
#include "joycar.h"

static uint8_t current_speed = JOYCAR_SPEED_DEFAULT;

// Interna pomocna funkcija za upis jednog bajta u registar preko I2C1
static void JoyCar_WriteReg(uint8_t reg, uint8_t value) {
    I2C1_Start();
    I2C1_Write(JOYCAR_I2C_WRITE_ADDR);
    I2C1_Write(reg);
    I2C1_Write(value);
    I2C1_Stop();
}

// Interna pomocna funkcija za upis sva 4 PWM kanala odjednom
static void JoyCar_WriteAllPWM(uint8_t pwm0, uint8_t pwm1, uint8_t pwm2, uint8_t pwm3) {
    JoyCar_WriteReg(JOYCAR_REG_PWM0, pwm0);
    JoyCar_WriteReg(JOYCAR_REG_PWM1, pwm1);
    JoyCar_WriteReg(JOYCAR_REG_PWM2, pwm2);
    JoyCar_WriteReg(JOYCAR_REG_PWM3, pwm3);
}

void JoyCar_Init(void) {
    // Inicijalizacija hardverskog I2C1 modula na 100 kHz (Fosc = 8 MHz)
    I2C1_Init(100000);
    Delay_ms(50);

    // Budjenje oscilatora na PWM kontroleru (MODE1 = 0x01)
    JoyCar_WriteReg(JOYCAR_REG_MODE1, 0x01);
    Delay_ms(5);

    // Omogucavanje individualne PWM kontrole za sve 4 linije motora (LEDOUT = 0xAA)
    JoyCar_WriteReg(JOYCAR_REG_LEDOUT, 0xAA);
    Delay_ms(5);

    // Zaustavi motore na pocetku
    JoyCar_Stop();
}

void JoyCar_SetSpeed(uint8_t speed) {
    current_speed = speed;
}

void JoyCar_Forward(void) {
    // Desni naprijed (PWM1), Lijevi naprijed (PWM3)
    JoyCar_WriteAllPWM(0, current_speed, 0, current_speed);
}

void JoyCar_Backward(void) {
    // Desni nazad (PWM0), Lijevi nazad (PWM2)
    JoyCar_WriteAllPWM(current_speed, 0, current_speed, 0);
}

void JoyCar_TurnLeft(void) {
    // Blagi okret ulijevo: desni motor vuce naprijed, lijevi stoji
    JoyCar_WriteAllPWM(0, current_speed, 0, 0);
}

void JoyCar_TurnRight(void) {
    // Blagi okret udesno: lijevi motor vuce naprijed, desni stoji
    JoyCar_WriteAllPWM(0, 0, 0, current_speed);
}

void JoyCar_SpinLeft(void) {
    // Okret u mjestu ulijevo: desni naprijed, lijevi nazad
    JoyCar_WriteAllPWM(0, current_speed, current_speed, 0);
}

void JoyCar_SpinRight(void) {
    // Okret u mjestu udesno: desni nazad, lijevi naprijed
    JoyCar_WriteAllPWM(current_speed, 0, 0, current_speed);
}

void JoyCar_Stop(void) {
    // Naglo zaustavljanje (svi izlazi na 0)
    JoyCar_WriteAllPWM(0, 0, 0, 0);
}

void JoyCar_SetMotors(int16_t left_speed, int16_t right_speed) {
    uint8_t r_a = 0, r_b = 0;
    uint8_t l_a = 0, l_b = 0;

    // Ogranicavanje opsega na [-255, 255]
    if (left_speed > 255)  left_speed = 255;
    if (left_speed < -255) left_speed = -255;
    if (right_speed > 255)  right_speed = 255;
    if (right_speed < -255) right_speed = -255;

    // Desni motor
    if (right_speed > 0) {
        r_b = (uint8_t)right_speed;
    } else if (right_speed < 0) {
        r_a = (uint8_t)(-right_speed);
    }

    // Lijevi motor
    if (left_speed > 0) {
        l_b = (uint8_t)left_speed;
    } else if (left_speed < 0) {
        l_a = (uint8_t)(-left_speed);
    }

    JoyCar_WriteAllPWM(r_a, r_b, l_a, l_b);
}