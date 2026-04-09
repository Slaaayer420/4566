/**
 * @file    buzzer.c
 * @brief   Driver buzzer actif 3 broches
 *          PC8 — HIGH = ON, LOW = OFF
 */
#include "buzzer.h"
#include "main.h"

void buzzer_init(void) {
    HAL_GPIO_WritePin(Buzzer_GPIO_Port, Buzzer_Pin, GPIO_PIN_RESET); /* LOW = OFF */
}
void buzzer_on(void)  { HAL_GPIO_WritePin(Buzzer_GPIO_Port, Buzzer_Pin, GPIO_PIN_SET); }
void buzzer_off(void) { HAL_GPIO_WritePin(Buzzer_GPIO_Port, Buzzer_Pin, GPIO_PIN_RESET); }
void buzzer_beep(uint8_t nb_bips, uint16_t duration_ms) {
    for (uint8_t i = 0; i < nb_bips; i++) {
        buzzer_on();
        HAL_Delay(duration_ms);
        buzzer_off();
        if (i < nb_bips - 1) HAL_Delay(100);
    }
}
