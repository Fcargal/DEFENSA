#include <stdint.h>
#include "lpc2378.h"
#include "uart.h"
#include "leds.h"

volatile uint8_t flags;

const char* uint8_tToString(uint8_t number)
{
    static char sNumber[4];
    if(number >= 100)
    {
        sNumber[0] = (number / 100) + '0';
        number %= 100;
        if(number >= 10)
            sNumber[1] = (number / 10) + '0';
        else
            sNumber[1] = '0'; 
        number %= 10;
        sNumber[2] = number + '0'; 
        sNumber[3] = 0;
    }
    else if(number >= 10)
    {
        sNumber[0] = (number / 10) + '0';
        number %= 10;
        sNumber[1] = number + '0';
        sNumber[2] = 0;
    }
    else
    {
        sNumber[0] = number + '0';
        sNumber[1] = 0;
        sNumber[2] = 0;
    }

    return sNumber;
}

void delay_ms(uint32_t ms)
{
    if (ms == 0u)
        return;

    T0TCR = 2u;
    T0TCR = 1u;
    while (T0TC < ms)
    {
        // Espera activa
    }

    T0TCR = 0u;
}

/* Required by startup.S */
void irq_handler_c(void)
{
    if (VICIRQStatus & (1u << 14))
    {
        // Activa la flag
        flags |= (1u << 0);
        // Borra la interrupción
        EXTINT = (1u << 0);
    }
}

/* Required by startup.S */
void fiq_handler_c(void)
{
    for (;;) {
    }
}

int main(void)
{
    // Inicializa los LEDs
    leds_init();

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

    // Inicializa UART1 a 9600 baudios y muestra el estado en los LEDs
    lpc_uart myUart1;
    uint8_t err = uart_init(1, 9600, &myUart1);
    if(err == ERR_UART_OK)
    {
        leds_on(0);
    }
    else if (err == ERR_UART_INVALID_UART)
    {
        leds_on(1);
    }
    else if (err == ERR_UART_INVALID_BAUDS)
    {
        leds_on(2);
    }
    else
    {
        leds_on(3);
    }

    // Envía mensaje si UART se configuró bien
    if(myUart1.configured)
        uart_print(&myUart1, "hola, versión 2!\r\n");
    
    // Configuración del reloj
    PCLKSEL0 &= ~(1u << 3);
    PCLKSEL0 |= (1u << 2);
    T0PR = 3999u;

    // Inicializa el contador
    uint8_t counter = 0;

    // Limpia flags y habilita la interrupción de EINT0
    EXTINT = (1u << 0);
    flags = 0;
    VICIntEnable |= (1u << 14);
    
    // Bucle principal
    while(1)
    {
        if(flags)
        {
            if (flags & (1u << 0))
            {
                uart_print(&myUart1, "botón pulsado!\r\n");
                counter++;
            }
            // Modifica el estado de los LEDs y manda por UART el número
            leds_write(counter);
            uart_print(&myUart1, "printing number: ");
            uart_print(&myUart1, uint8_tToString(counter));
            uart_print(&myUart1, "\r\n");
            flags = 0;
        }
    }
    return 0;
}