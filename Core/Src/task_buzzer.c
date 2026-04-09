/**
 * @file    task_buzzer.c
 * @brief   Tache FreeRTOS — buzzer
 *          2 bips au demarrage uniquement
 */
#include "task_buzzer.h"
#include "buzzer.h"
#include "debug_log.h"
#include "main.h"
#include "FreeRTOS.h"
#include "task.h"

void task_buzzer_run(void *argument) {
    buzzer_beep(2, 100);
    debug_print("[Buzzer] Systeme pret\r\n");
    for (;;) { vTaskDelay(pdMS_TO_TICKS(1000)); }
}
