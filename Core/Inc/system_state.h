#ifndef SYSTEM_STATE_H
#define SYSTEM_STATE_H
#include "stm32f4xx_hal.h"
#include "FreeRTOS.h"
#include "semphr.h"

typedef enum {
    STATE_NORMAL   = 0,
    STATE_WARNING  = 1,
    STATE_ALERT    = 2,
    STATE_CRITICAL = 3
} SystemState_t;

typedef struct {
    uint8_t       pir_detected;
    uint32_t      pir_last_tick;
    uint8_t       flame_detected;
    uint8_t       sound_detected;
    int           bpm;
    int           spo2;
    SystemState_t state;
} SystemData_t;

extern SemaphoreHandle_t hMutex_State;
extern SystemData_t      g_state;
#endif
