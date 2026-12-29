#include "obstacle_monitor.h"

#include "../drivers/bumper.h"
#include "../drivers/range_sensor.h"
#include "drive_gate.h"
#include "safe_state.h"

enum {
    STOP_BELOW_MM = 500,
    SLOW_BELOW_MM = 1500,
    SLOW_MM_S = 300,
    LONGEST_SILENCE_MS = 100,
};

static uint32_t last_value_ms;

void obstacle_monitor_start(void)
{
    last_value_ms = 0;
}

void obstacle_monitor_run(uint32_t now_ms)
{
    int32_t distance;
    if (range_sensor_read(&distance)) {
        last_value_ms = now_ms;
        if (distance < STOP_BELOW_MM) {
            drive_gate_limit(0);
        } else if (distance < SLOW_BELOW_MM) {
            drive_gate_limit(SLOW_MM_S);
        } else {
            drive_gate_limit(DRIVE_GATE_FASTEST);
        }
    }
    safe_state_report(CAUSE_RANGE_SENSOR, now_ms - last_value_ms > LONGEST_SILENCE_MS);
    safe_state_report(CAUSE_CONTACT, bumper_pressed());
}
