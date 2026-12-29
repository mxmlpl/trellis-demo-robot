#ifndef MOTOR_DRIVER_H
#define MOTOR_DRIVER_H

#include <stdint.h>

// Only the drive gate may call this. Trellis checks it.
void motor_driver_set_speed(int32_t mm_s);

#endif
