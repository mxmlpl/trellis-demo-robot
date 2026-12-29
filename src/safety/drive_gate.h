#ifndef DRIVE_GATE_H
#define DRIVE_GATE_H

#include <stdint.h>

enum { DRIVE_GATE_FASTEST = 1200 };  // mm/s

void drive_gate_start(void);
// The speed that the robot should have. Below zero is backwards.
void drive_gate_request(int32_t mm_s);
// The speed that is allowed at the moment, in both directions
void drive_gate_limit(int32_t mm_s);
void drive_gate_run(void);

#endif
