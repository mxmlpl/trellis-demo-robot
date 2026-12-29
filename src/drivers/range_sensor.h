#ifndef RANGE_SENSOR_H
#define RANGE_SENSOR_H

#include <stdbool.h>
#include <stdint.h>

// The distance to the next obstacle, in front or behind. False if the sensor
// has no valid value.
bool range_sensor_read(int32_t *distance_mm);

#endif
