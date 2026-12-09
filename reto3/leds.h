#ifndef LEDS_H
#define LEDS_H

#include <stdint.h>

#define LEDS_COUNT  8u

//Configura P2.0-P2.7 como salidas GPIO y apaga todos los LEDs
void leds_init(void);

// Muestra un valor binario de 8 bits en la matriz de LEDs
void leds_write(uint8_t value);

// Enciende un LED concreto sin afectar al resto
void leds_on(uint8_t led);

// Apaga un LED concreto sin afectar al resto
void leds_off(uint8_t led);

// Apaga los 8 LEDs
void leds_clear(void);

// Enciende los 8 LEDs
void leds_set_all(void);

#endif