/**
 * @file    task_ldr.c
 * @brief   Tache FreeRTOS — LDR + eclairage adaptatif via relay
 *
 *  Logique cahier des charges :
 *    Luminosite  | Mouvement PIR | Action relay (eclairage)
 *    ------------|---------------|-------------------------
 *    Sombre      | Oui           | ON  (lumiere si bebe bouge la nuit)
 *    Sombre      | Non           | OFF (bebe dort, pas de lumiere)
 *    Eclaire     | Indifferent   | OFF
 */
#include "task_ldr.h"
#include "ldr.h"
#include "system_state.h"
#include "debug_log.h"
#include "main.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

/* Relay : PC7 — active HIGH sur ce module */
#define RELAY_ON()   HAL_GPIO_WritePin(Relay_GPIO_Port, Relay_Pin, GPIO_PIN_SET)
#define RELAY_OFF()  HAL_GPIO_WritePin(Relay_GPIO_Port, Relay_Pin, GPIO_PIN_RESET)

void task_ldr_run(void *argument)
{
    TickType_t xLastWake  = xTaskGetTickCount();
    uint8_t    relay_state = 0;

    debug_print("[LDR] Tache demarree\r\n");

    for (;;)
    {
        vTaskDelayUntil(&xLastWake, pdMS_TO_TICKS(200));

        uint8_t dark = ldr_is_dark();

        /* Log toutes les 2s pour voir les valeurs */
        static uint32_t last_log = 0;
        uint32_t now = HAL_GetTick();
        if (now - last_log >= 2000) {
            last_log = now;
            debug_printf("[LDR] dark=%d pir=%d relay=%d\r\n",
                         dark, g_state.pir_detected, relay_state);
        }



        uint8_t pir = 0;
        if (xSemaphoreTake(hMutex_State, pdMS_TO_TICKS(20)) == pdTRUE)
        {
            pir = g_state.pir_detected;
            xSemaphoreGive(hMutex_State);
        }

        uint8_t new_relay = (dark && pir) ? 1 : 0;

        if (new_relay != relay_state)
        {
            relay_state = new_relay;
            if (relay_state) {
                RELAY_ON();
                debug_print("[LDR] Eclairage ON\r\n");
            } else {
                RELAY_OFF();
                debug_print("[LDR] Eclairage OFF\r\n");
            }
        }
    }
}
