/**
 * @file    task_pir.c
 * @brief   Tache FreeRTOS — surveillance PIR
 *          Buzzer uniquement sur alerte immobilite (pas sur mouvement)
 */
#include "task_pir.h"
#include "pir.h"
#include "buzzer.h"
#include "system_state.h"
#include "debug_log.h"
#include "main.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

#define IMMOBILITY_WARN_MS   (40UL * 60 * 1000)
#define IMMOBILITY_ALERT_MS  (60UL * 60 * 1000)
#define MOTION_COOLDOWN_MS   3000

void task_pir_run(void *argument) {
    TickType_t xLastWake      = xTaskGetTickCount();
    uint32_t   last_motion_ms = HAL_GetTick();
    uint32_t   last_log_ms    = 0;
    uint8_t    warned_40      = 0;
    uint8_t    warned_60      = 0;

    debug_print("[PIR] Tache demarree\r\n");

    for (;;) {
        vTaskDelayUntil(&xLastWake, pdMS_TO_TICKS(100));
        uint8_t  motion   = pir_read();
        uint32_t now      = HAL_GetTick();
        uint32_t still_ms = now - last_motion_ms;

        if (xSemaphoreTake(hMutex_State, pdMS_TO_TICKS(10)) == pdTRUE) {
            if (motion) {
                g_state.pir_detected  = 1;
                g_state.pir_last_tick = now;
            } else if ((now - g_state.pir_last_tick) > 5000) {
                g_state.pir_detected = 0;
            }
            xSemaphoreGive(hMutex_State);
        }

        if (motion) {
            last_motion_ms = now;
            warned_40 = warned_60 = 0;
            /* Log mouvement toutes les 3s — pas de buzzer */
            if ((now - last_log_ms) >= MOTION_COOLDOWN_MS) {
                last_log_ms = now;
                debug_print("[PIR] Mouvement detecte\r\n");
            }
        } else {
            /* Alerte immobilite — buzzer seulement ici */
            if (still_ms >= IMMOBILITY_ALERT_MS && !warned_60) {
                warned_60 = 1;
                buzzer_beep(3, 300);
                debug_printf("[PIR] ALERTE immobile %lu min\r\n",
                             still_ms / 60000);
                if (xSemaphoreTake(hMutex_State, pdMS_TO_TICKS(10)) == pdTRUE) {
                    g_state.state = STATE_ALERT;
                    xSemaphoreGive(hMutex_State);
                }
            } else if (still_ms >= IMMOBILITY_WARN_MS && !warned_40) {
                warned_40 = 1;
                buzzer_beep(2, 200);
                debug_printf("[PIR] AVERT immobile %lu min\r\n",
                             still_ms / 60000);
            }
        }
    }
}
