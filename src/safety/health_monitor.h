#ifndef HEALTH_MONITOR_H
#define HEALTH_MONITOR_H

#include <stdint.h>

void health_monitor_start(void);
// The navigation says that it is still running.
void health_monitor_alive(uint32_t now_ms);
void health_monitor_run(uint32_t now_ms);

#endif
