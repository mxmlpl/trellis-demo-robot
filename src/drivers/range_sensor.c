#include "range_sensor.h"

#include "board.h"

bool range_sensor_read(int32_t *distance_mm)
{
    if (!board_read(BOARD_RANGE_VALID)) {
        return false;
    }
    *distance_mm = board_read(BOARD_RANGE_MM);
    return true;
}
