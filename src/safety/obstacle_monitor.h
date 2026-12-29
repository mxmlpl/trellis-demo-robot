#ifndef OBSTACLE_MONITOR_H
#define OBSTACLE_MONITOR_H

#include <stdint.h>

void obstacle_monitor_start(void);
void obstacle_monitor_run(uint32_t now_ms);

#endif
