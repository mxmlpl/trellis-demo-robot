#include "scheduler.h"

#include <stdbool.h>
#include <stdint.h>

#include "../communication/remote_commands.h"
#include "../communication/telemetry.h"
#include "../drivers/board.h"
#include "../safety/drive_gate.h"
#include "../safety/health_monitor.h"
#include "../safety/obstacle_monitor.h"
#include "../safety/safe_state.h"
#include "mission.h"
#include "navigation.h"

void scheduler_start(void)
{
    safe_state_start();
    drive_gate_start();
    obstacle_monitor_start();
    health_monitor_start();
    navigation_start();
    mission_start();
    remote_commands_start();
    telemetry_start();
}

static void run(bool with_navigation)
{
    uint32_t now_ms = board_time_ms();
    remote_commands_run(now_ms);
    mission_run();
    if (with_navigation) {
        navigation_run(now_ms);
    }
    // The safety functions come last, so they have the last word.
    obstacle_monitor_run(now_ms);
    health_monitor_run(now_ms);
    drive_gate_run();
    remote_commands_drive();
    telemetry_run(now_ms);
}

void scheduler_run(void)
{
    run(true);
}

void scheduler_run_without_navigation(void)
{
    run(false);
}
