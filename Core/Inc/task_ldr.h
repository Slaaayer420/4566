/**
 * @file    task_ldr.h
 * @brief   Tache FreeRTOS — surveillance luminosite + eclairage adaptatif
 *          Periode  : 200ms
 *          Priorite : 2
 */
#ifndef TASK_LDR_H
#define TASK_LDR_H
#include "FreeRTOS.h"
#include "task.h"
void task_ldr_run(void *argument);
#endif
