#ifndef LDR_H
#define LDR_H
#include <stdint.h>

/* DO du module LDR sur PC10
 * LOW  = sombre (obstacle/obscurite detecte)
 * HIGH = eclaire
 * Ajuster le potentiometre du module pour calibrer le seuil */
uint8_t ldr_is_dark(void);

#endif
