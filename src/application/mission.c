#include "mission.h"

#include "../drivers/battery.h"
#include "../safety/safe_state.h"
#include "navigation.h"

enum { STATIONS = 3, LOW_BELOW_PERCENT = 20 };

static const int32_t station_mm[STATIONS] = {0, 4000, 8000};

static MissionState state;

void mission_start(void)
{
    state = MISSION_IDLE;
}

bool mission_go_to(int32_t station)
{
    if (station < 1 || station > STATIONS) {
        return false;
    }
    if (safe_state_active() || battery_percent() < LOW_BELOW_PERCENT) {
        return false;
    }
    navigation_go_to(station_mm[station - 1]);
    state = MISSION_DRIVING;
    return true;
}

void mission_cancel(void)
{
    navigation_stop();
    state = MISSION_IDLE;
}

MissionState mission_state(void)
{
    return state;
}

void mission_run(void)
{
    if (state != MISSION_DRIVING) {
        return;
    }
    if (safe_state_active()) {
        mission_cancel();
    } else if (navigation_arrived()) {
        navigation_stop();
        state = MISSION_ARRIVED;
    }
}
