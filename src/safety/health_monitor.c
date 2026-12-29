#include "health_monitor.h"

#include "../drivers/battery.h"
#include "safe_state.h"

enum { EMPTY_BELOW_PERCENT = 5, LONGEST_SILENCE_MS = 100 };

static uint32_t last_sign_ms;

void health_monitor_start(void)
{
    last_sign_ms = 0;
}

void health_monitor_alive(uint32_t now_ms)
{
    last_sign_ms = now_ms;
}

void health_monitor_run(uint32_t now_ms)
{
    safe_state_report(CAUSE_NAVIGATION, now_ms - last_sign_ms > LONGEST_SILENCE_MS);
    safe_state_report(CAUSE_BATTERY, battery_percent() < EMPTY_BELOW_PERCENT);
}
