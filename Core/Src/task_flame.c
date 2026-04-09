#include "task_flame.h"
#include "flame.h"
#include "buzzer.h"
#include "system_state.h"
#include "debug_log.h"
#include "main.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

void task_flame_run(void *argument) {
    TickType_t xLastWake  = xTaskGetTickCount();
    uint8_t    prev_state = 0;
    debug_print("[FLAME] Tache demarree\r\n");

    for (;;) {
        vTaskDelayUntil(&xLastWake, pdMS_TO_TICKS(200));
        uint8_t fire = flame_detected();

        if (fire && !prev_state) {
            debug_print("[FLAME] !!! FLAMME DETECTEE !!!\r\n");
            buzzer_beep(5, 300);
            if (xSemaphoreTake(hMutex_State, pdMS_TO_TICKS(10)) == pdTRUE) {
                g_state.flame_detected = 1;
                g_state.state = STATE_CRITICAL;
                xSemaphoreGive(hMutex_State);
            }
        } else if (!fire && prev_state) {
            debug_print("[FLAME] Flamme eteinte\r\n");
            if (xSemaphoreTake(hMutex_State, pdMS_TO_TICKS(10)) == pdTRUE) {
                g_state.flame_detected = 0;
                g_state.state = STATE_NORMAL;
                xSemaphoreGive(hMutex_State);
            }
        }
        prev_state = fire;
    }
}
