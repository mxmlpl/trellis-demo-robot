#include "drive_gate.h"

#include "../drivers/motor_driver.h"
#include "safe_state.h"

// 800 mm/s per second, in steps of 10 ms
enum { GAIN_PER_RUN = 8 };

static int32_t requested;
static int32_t limit;
static int32_t speed;

void drive_gate_start(void)
{
    requested = 0;
    limit = 0;  // Until the obstacle monitor has seen that the way is free
    speed = 0;
    motor_driver_set_speed(0);
}

void drive_gate_request(int32_t mm_s)
{
    requested = mm_s;
}

void drive_gate_limit(int32_t mm_s)
{
    limit = mm_s < DRIVE_GATE_FASTEST ? mm_s : DRIVE_GATE_FASTEST;
}

static int32_t clamp(int32_t value, int32_t low, int32_t high)
{
    if (value < low) {
        return low;
    }
    return value > high ? high : value;
}

void drive_gate_run(void)
{
    if (safe_state_active()) {
        requested = 0;
        speed = 0;
    } else {
        int32_t wanted = clamp(requested, -limit, limit);
        // Slower at once, but faster only step by step
        int32_t low = speed < 0 ? speed - GAIN_PER_RUN : -GAIN_PER_RUN;
        int32_t high = speed > 0 ? speed + GAIN_PER_RUN : GAIN_PER_RUN;
        speed = clamp(wanted, low, high);
    }
    motor_driver_set_speed(speed);
}
