#include "pir.h"
#include "main.h"
uint8_t pir_read(void) {
    return (HAL_GPIO_ReadPin(PIR_GPIO_Port, PIR_Pin) == GPIO_PIN_SET) ? 1 : 0;
}
