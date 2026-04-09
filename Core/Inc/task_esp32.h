/**
 * @file    task_esp32.h
 * @brief   Tache FreeRTOS — reception JSON depuis ESP32 via UART1
 *          UART1 : PA9 (TX) / PA10 (RX) — deja configure par CubeMX
 *          Format JSON : {"t":23.5,"h":48.0,"sound":1200,"cry":0}
 */
#ifndef TASK_ESP32_H
#define TASK_ESP32_H
#include "FreeRTOS.h"
#include "task.h"
void task_esp32_run(void *argument);
#endif
