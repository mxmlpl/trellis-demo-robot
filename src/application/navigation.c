#include "navigation.h"

#include "../drivers/odometry.h"
#include "../safety/drive_gate.h"
#include "../safety/health_monitor.h"

enum { CLOSE_ENOUGH_MM = 10, SLOWEST_MM_S = 150 };

static bool is_driving;
static int32_t target_mm;

void navigation_start(void)
{
    is_driving = false;
    target_mm = 0;
}

void navigation_go_to(int32_t position_mm)
{
    target_mm = position_mm;
    is_driving = true;
}

void navigation_stop(void)
{
    is_driving = false;
}

static int32_t distance_left(void)
{
    return target_mm - odometry_position_mm();
}

bool navigation_arrived(void)
{
    int32_t left = distance_left();
    return left <= CLOSE_ENOUGH_MM && left >= -CLOSE_ENOUGH_MM;
}

// The closer, the slower, so that the robot stops gently.
static int32_t speed_for(int32_t left)
{
    int32_t speed = left * 3 / 5;
    if (speed > 0 && speed < SLOWEST_MM_S) {
        return SLOWEST_MM_S;
    }
    return speed <= 0 && speed > -SLOWEST_MM_S ? -SLOWEST_MM_S : speed;
}

void navigation_run(uint32_t now_ms)
{
    health_monitor_alive(now_ms);
    if (!is_driving || navigation_arrived()) {
        drive_gate_request(0);
    } else {
        drive_gate_request(speed_for(distance_left()));
    }
}
