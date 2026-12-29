#ifndef TELEMETRY_H
#define TELEMETRY_H

#include <stdint.h>

void telemetry_start(void);
void telemetry_run(uint32_t now_ms);

#endif
