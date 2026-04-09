/**
 * @file    task_esp32.c
 * @brief   Tache FreeRTOS — reception et parsing JSON ESP32
 *
 *  Protocole :
 *    ESP32 envoie toutes les secondes via Serial2 (115200 baud) :
 *    {"t":23.5,"h":48.0,"sound":1200,"cry":0}\n
 *
 *  STM32 recoit sur UART1 (PA10=RX) caractere par caractere
 *  jusqu'au '\n', puis parse le JSON manuellement.
 */
#include "task_esp32.h"
#include "system_state.h"
#include "buzzer.h"
#include "debug_log.h"
#include "main.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

extern UART_HandleTypeDef huart1;

#define RX_BUF_SIZE  128
#define TEMP_LOW     20
#define TEMP_HIGH    22
#define HUM_HIGH     55

/* ---------------------------------------------------------------
 * Parser une valeur numerique apres une cle JSON
 * Exemple : parse_json_int("{\"cry\":1}", "cry") retourne 1
 * --------------------------------------------------------------- */
static int parse_json_int(const char *json, const char *key)
{
    char search[32];
    snprintf(search, sizeof(search), "\"%s\":", key);
    const char *pos = strstr(json, search);
    if (!pos) return -1;
    pos += strlen(search);
    return atoi(pos);
}

static float parse_json_float(const char *json, const char *key)
{
    char search[32];
    snprintf(search, sizeof(search), "\"%s\":", key);
    const char *pos = strstr(json, search);
    if (!pos) return -1.0f;
    pos += strlen(search);
    return (float)atof(pos);
}

/* ---------------------------------------------------------------
 * Tache principale
 * --------------------------------------------------------------- */
void task_esp32_run(void *argument)
{
    char     rx_buf[RX_BUF_SIZE];
    uint8_t  rx_char;
    uint8_t  idx      = 0;
    uint8_t  in_json  = 0;

    debug_print("[ESP32] Tache demarree — attente JSON\r\n");

    for (;;)
    {
        /* Lire un caractere depuis UART1 */
        if (HAL_UART_Receive(&huart1, &rx_char, 1, 100) != HAL_OK)
            continue;

        /* Detecter debut JSON */
        if (rx_char == '{') {
            idx     = 0;
            in_json = 1;
        }

        if (in_json && idx < RX_BUF_SIZE - 1) {
            rx_buf[idx++] = rx_char;
        }

        /* Detecter fin JSON */
        if (in_json && (rx_char == '\n' || rx_char == '}')) {
            rx_buf[idx] = '\0';
            in_json = 0;
            idx     = 0;

            /* Verifier que c'est un JSON valide */
            if (strstr(rx_buf, "{") == NULL) continue;

            /* Parser les valeurs */
            float temp  = parse_json_float(rx_buf, "t");
            float hum   = parse_json_float(rx_buf, "h");
            int   sound = parse_json_int(rx_buf,   "sound");
            int   cry   = parse_json_int(rx_buf,   "cry");

            if (temp < 0 || hum < 0) continue; /* JSON invalide */

            /* Afficher */
            debug_printf("[ESP32] T=%d C  H=%d%%  Son=%d  Pleurs=%d\r\n",
                         (int)temp, (int)hum, sound, cry);

            /* Mettre a jour structure partagee */
            if (xSemaphoreTake(hMutex_State, pdMS_TO_TICKS(10)) == pdTRUE) {
                xSemaphoreGive(hMutex_State);
            }

            /* Alertes temperature */
            if ((int)temp < TEMP_LOW) {
                debug_printf("[ESP32] AVERT Temp basse %dC\r\n", (int)temp);
                buzzer_beep(1, 100);
            } else if ((int)temp > TEMP_HIGH) {
                debug_printf("[ESP32] AVERT Temp haute %dC\r\n", (int)temp);
                buzzer_beep(1, 100);
            }

            /* Alerte humidite */
            if ((int)hum > HUM_HIGH) {
                debug_printf("[ESP32] AVERT Humidite %d%%\r\n", (int)hum);
            }

            /* Alerte pleurs */
            if (cry == 1) {
                debug_print("[ESP32] ALERTE Pleurs detectes!\r\n");
                buzzer_beep(2, 150);
                if (xSemaphoreTake(hMutex_State, pdMS_TO_TICKS(10)) == pdTRUE) {
                    g_state.state = STATE_WARNING;
                    xSemaphoreGive(hMutex_State);
                }
            }
        }
    }
}
