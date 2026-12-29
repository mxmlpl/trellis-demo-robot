#include "odometry.h"

#include "board.h"

int32_t odometry_position_mm(void)
{
    int64_t ticks = (int64_t)board_read(BOARD_ENCODER_LEFT) + board_read(BOARD_ENCODER_RIGHT);
    return (int32_t)(ticks * 1000 / (2 * BOARD_TICKS_PER_M));
}
