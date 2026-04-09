#include "ldr.h"
#include "main.h"

uint8_t ldr_is_dark(void)
{
    /* Inverser si le module a logique opposee */
    return (HAL_GPIO_ReadPin(LDR_D0_GPIO_Port, LDR_D0_Pin)
            == GPIO_PIN_SET) ? 1 : 0;  /* SET = sombre */
}
