#ifndef BUTTON_H
#define BUTTON_H

#include <stdint.h>

// Configura P2.10 como EINT0 con pull-up interno, flanco de bajada e IRQ
void button_init(void);

#endif
