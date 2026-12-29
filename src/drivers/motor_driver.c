#include "motor_driver.h"

#include "board.h"

void motor_driver_set_speed(int32_t mm_s)
{
    board_write(BOARD_MOTOR_LEFT, mm_s);
    board_write(BOARD_MOTOR_RIGHT, mm_s);
}
