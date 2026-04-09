#include "task_sound.h"
#include "sound.h"
#include "buzzer.h"
#include "system_state.h"
#include "debug_log.h"
#include "main.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

#define CRY_CONFIRM_MS  2000
#define ALERT_COOLDOWN  5000

void task_sound_run(void *argument) {
    TickType_t xLastWake     = xTaskGetTickCount();
    uint32_t   sound_start   = 0;
    uint32_t   last_alert    = 0;
    uint8_t    crying        = 0;

    debug_print("[SOUND] Tache demarree\r\n");

    for (;;) {
        vTaskDelayUntil(&xLastWake, pdMS_TO_TICKS(50));
        uint8_t  sound = sound_detected();
        uint32_t now   = HAL_GetTick();

        if (sound) {
            if (sound_start == 0) sound_start = now;
            if ((now - sound_start) >= CRY_CONFIRM_MS && !crying) {
                crying = 1;
                if ((now - last_alert) >= ALERT_COOLDOWN) {
                    last_alert = now;
                    debug_print("[SOUND] Pleurs detectes!\r\n");
                    buzzer_beep(2, 150);
                    if (xSemaphoreTake(hMutex_State, pdMS_TO_TICKS(10)) == pdTRUE) {
                        g_state.sound_detected = 1;
                        g_state.state = STATE_WARNING;
                        xSemaphoreGive(hMutex_State);
                    }
                }
            }
        } else {
            if (crying) debug_print("[SOUND] Son arrete\r\n");
            sound_start = 0;
            crying = 0;
            if (xSemaphoreTake(hMutex_State, pdMS_TO_TICKS(10)) == pdTRUE) {
                g_state.sound_detected = 0;
                xSemaphoreGive(hMutex_State);
            }
        }
    }
}
