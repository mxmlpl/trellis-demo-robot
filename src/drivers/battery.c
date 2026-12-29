#include "battery.h"

#include "board.h"

enum { EMPTY_MV = 22000, FULL_MV = 29400 };

int32_t battery_percent(void)
{
    int32_t percent = (board_read(BOARD_BATTERY_MV) - EMPTY_MV) * 100 / (FULL_MV - EMPTY_MV);
    if (percent < 0) {
        return 0;
    }
    return percent > 100 ? 100 : percent;
}
