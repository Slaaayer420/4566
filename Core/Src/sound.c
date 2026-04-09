#include "sound.h"
#include "main.h"
uint8_t sound_detected(void) {
    /* HIGH = son detecte sur ce module */
    return (HAL_GPIO_ReadPin(SOUND_GPIO_Port, SOUND_Pin)
            == GPIO_PIN_SET) ? 1 : 0;
}
