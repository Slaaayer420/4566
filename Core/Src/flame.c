#include "flame.h"
#include "main.h"
uint8_t flame_detected(void) {
    /* HIGH = flamme detectee sur ce module */
    return (HAL_GPIO_ReadPin(FLAME_DO_GPIO_Port, FLAME_DO_Pin)
            == GPIO_PIN_SET) ? 1 : 0;
}
