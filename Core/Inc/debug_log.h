#ifndef DEBUG_LOG_H
#define DEBUG_LOG_H
#include <stdint.h>
void debug_log_init(void);
void debug_print(const char *msg);
void debug_printf(const char *fmt, ...);
#endif
