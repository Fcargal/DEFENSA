#include "button.h"
#include "lpc2378.h"

void button_init(void)
{
    // Configura P2.10 como EINT0 y como entrada
    PINSEL4 &= ~(3u << 20);
    PINSEL4 |= (1u << 20);
    FIO2DIR1 &= ~(1 << 2);

    // Activa resistencia pull-up interna en P2.10
    PINMODE4 &= ~(3u << 20);

    // Configura EINT0 por flanco bajo
    EXTMODE |= (1u << 0);
    EXTPOLAR &= ~(1u << 0);

    // Configura EINT0 como IRQ
    VICIntSelect &= ~(1u << 14);

    // Limpia flag pendiente y habilita la interrupción de EINT0
    EXTINT = (1u << 0);
    VICIntEnable |= (1u << 14);
}