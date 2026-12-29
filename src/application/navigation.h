#ifndef NAVIGATION_H
#define NAVIGATION_H

#include <stdbool.h>
#include <stdint.h>

void navigation_start(void);
void navigation_go_to(int32_t position_mm);
void navigation_stop(void);
bool navigation_arrived(void);
void navigation_run(uint32_t now_ms);

#endif
