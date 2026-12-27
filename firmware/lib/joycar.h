// joycar.h - biblioteka za upravljanje motorima Joy-IT Joy-Car vozila
// Komunikacija: I2C1 (7-bit adresa PWM kontrolera: 0x70, write bajt: 0xE0)
// Povezivanje preko micro:bit edge konektora: Pin 19 (SCL), Pin 20 (SDA), GND

#ifndef JOYCAR_H
#define JOYCAR_H

#include <stdint.h>

// I2C adresa PCA9633 PWM kontrolera na Joy-Car ploci
#define JOYCAR_I2C_ADDR_7BIT    0x70
#define JOYCAR_I2C_WRITE_ADDR   0xE0    // (0x70 << 1) | 0

// Registri PWM kontrolera
#define JOYCAR_REG_MODE1        0x00
#define JOYCAR_REG_PWM0         0x02    // Desni motor A (nazad)
#define JOYCAR_REG_PWM1         0x03    // Desni motor B (naprijed)
#define JOYCAR_REG_PWM2         0x04    // Lijevi motor A (nazad)
#define JOYCAR_REG_PWM3         0x05    // Lijevi motor B (naprijed)
#define JOYCAR_REG_LEDOUT       0xE8    // LEDOUT (0x08) sa auto-increment bitom

// Opseg brzine (0 - 255)
#define JOYCAR_SPEED_MIN        0
#define JOYCAR_SPEED_MAX        255
#define JOYCAR_SPEED_DEFAULT    150

// Inicijalizacija I2C1 modula i PWM kontrolera na Joy-Car ploci
void JoyCar_Init(void);

// Postavljanje podrazumijevane brzine (0 - 255) za naredne komande kretanja
void JoyCar_SetSpeed(uint8_t speed);

// Osnovne komande kretanja (koriste trenutno zadanu brzinu)
void JoyCar_Forward(void);
void JoyCar_Backward(void);
void JoyCar_TurnLeft(void);         // Blagi okret lijevo (radi samo lijevi/desni tocak)
void JoyCar_TurnRight(void);        // Blagi okret desno
void JoyCar_SpinLeft(void);         // Okret u mjestu ulijevo (suprotni smjerovi tockova)
void JoyCar_SpinRight(void);        // Okret u mjestu udesno
void JoyCar_Stop(void);             // Naglo zaustavljanje (kocenje)

// Direktno zadavanje brzine i smjera za lijevi i desni motor posebno (-255 do +255)
void JoyCar_SetMotors(int16_t left_speed, int16_t right_speed);

#endif