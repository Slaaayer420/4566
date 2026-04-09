#include "task_max30102.h"
#include "max30102.h"
#include "system_state.h"
#include "buzzer.h"
#include "debug_log.h"
#include "main.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

extern I2C_HandleTypeDef hi2c1;

#define BUF_SIZE   500
#define BPM_LOW    120
#define BPM_HIGH   180
#define SPO2_LOW   95

static uint8_t is_peak(uint32_t prev, uint32_t curr, uint32_t next) {
    return (curr > prev && curr > next && curr > 10000) ? 1 : 0;
}

void task_max30102_run(void *argument) {
    TickType_t xLastWake = xTaskGetTickCount();
    debug_print("[MAX30102] Initialisation...\r\n");

    if (!MAX30102_IsPresent(&hi2c1)) {
        debug_print("[MAX30102] ERREUR: capteur non detecte\r\n");
        vTaskDelete(NULL); return;
    }
    if (MAX30102_Init(&hi2c1) != HAL_OK) {
        debug_print("[MAX30102] ERREUR: init echouee\r\n");
        vTaskDelete(NULL); return;
    }
    debug_print("[MAX30102] OK — poser le doigt\r\n");

    static uint32_t ir_buf[BUF_SIZE];
    static uint32_t red_buf[BUF_SIZE];
    uint16_t idx      = 0;
    uint8_t  buf_full = 0;

    for (;;) {
        vTaskDelayUntil(&xLastWake, pdMS_TO_TICKS(10));
        uint32_t red = 0, ir = 0;
        if (MAX30102_ReadFIFO(&hi2c1, &red, &ir) != HAL_OK) continue;

        ir_buf[idx] = ir; red_buf[idx] = red;
        idx++;
        if (idx >= BUF_SIZE) { idx = 0; buf_full = 1; }
        if (!buf_full) continue;

        /* BPM */
        uint16_t peaks = 0;
        for (uint16_t i = 1; i < BUF_SIZE-1; i++)
            if (is_peak(ir_buf[i-1], ir_buf[i], ir_buf[i+1])) peaks++;
        int bpm = peaks * 12;

        /* SpO2 */
        uint32_t dc_ir = 0, dc_red = 0;
        uint32_t max_ir = 0, min_ir = 0xFFFFFFFF;
        uint32_t max_red = 0, min_red = 0xFFFFFFFF;
        for (uint16_t i = 0; i < BUF_SIZE; i++) {
            dc_ir += ir_buf[i]; dc_red += red_buf[i];
            if (ir_buf[i]  > max_ir)  max_ir  = ir_buf[i];
            if (ir_buf[i]  < min_ir)  min_ir  = ir_buf[i];
            if (red_buf[i] > max_red) max_red = red_buf[i];
            if (red_buf[i] < min_red) min_red = red_buf[i];
        }
        dc_ir /= BUF_SIZE; dc_red /= BUF_SIZE;

        int spo2 = 0;
        if (dc_ir > 0 && dc_red > 0) {
            float ac_ir  = (float)(max_ir  - min_ir);
            float ac_red = (float)(max_red - min_red);
            if (ac_ir > 0) {
                float R = (ac_red/(float)dc_red) / (ac_ir/(float)dc_ir);
                float s = 110.0f - 25.0f * R;
                if (s > 100.0f) s = 100.0f;
                if (s < 0.0f)   s = 0.0f;
                spo2 = (int)s;
            }
        }

        if (dc_ir < 10000) {
            debug_print("[MAX30102] Pas de doigt\r\n");
            buf_full = 0; idx = 0; continue;
        }

        debug_printf("[MAX30102] BPM=%d  SpO2=%d%%\r\n", bpm, spo2);

        if (xSemaphoreTake(hMutex_State, pdMS_TO_TICKS(10)) == pdTRUE) {
            g_state.bpm  = bpm;
            g_state.spo2 = spo2;
            xSemaphoreGive(hMutex_State);
        }

        /* Attendre 5s avant prochaine lecture */
        vTaskDelay(pdMS_TO_TICKS(5000));

        buf_full = 0;
        idx = 0;


    }
}
