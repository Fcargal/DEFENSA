#include "leds.h"
#include "lpc2378.h"

void leds_init(void)
{
    // Configura P2.0-P2.7 como GPIO
    PINSEL4 &= ~(0b1111111111111111);

    // Configura P2.0-P2.7 como salidas
    FIO2DIR0 |= 255u;

    // Apaga todos los LEDs inicialmente
    FIO2CLR0 = 255u;
}

void leds_write(uint8_t value)
{
    FIO2CLR0 = ~value;
    FIO2SET0 = value;
}

void leds_on(uint8_t led)
{
    if (led >= 8)
    {
        return;
    }

    FIO2SET0 = (1u << led);
}

void leds_off(uint8_t led)
{
    if (led >= 8)
    {
        return;
    }

    FIO2CLR0 = (1u << led);
}

void leds_clear(void)
{
    FIO2CLR0 = 255u;
}

void leds_set_all(void)
{
    FIO2SET0 = 255u;
}