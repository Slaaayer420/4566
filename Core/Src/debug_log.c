#include "debug_log.h"
#include "main.h"
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
extern UART_HandleTypeDef huart2;
void debug_log_init(void) {}
void debug_print(const char *msg) {
    HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), 500);
}
void debug_printf(const char *fmt, ...) {
    char buf[128];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    debug_print(buf);
}
