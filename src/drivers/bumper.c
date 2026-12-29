#include "bumper.h"

#include "board.h"

bool bumper_pressed(void)
{
    return board_read(BOARD_BUMPER) != 0;
}
