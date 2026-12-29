#include "telemetry.h"

#include "../application/mission.h"
#include "../drivers/battery.h"
#include "../drivers/board.h"
#include "../drivers/odometry.h"
#include "../safety/safe_state.h"
#include "protocol.h"

enum { PERIOD_MS = 500 };

static uint32_t last_status_ms;

void telemetry_start(void)
{
    last_status_ms = 0;
}

void telemetry_run(uint32_t now_ms)
{
    if (now_ms - last_status_ms < PERIOD_MS) {
        return;
    }
    last_status_ms = now_ms;
    Message status = {.type = MESSAGE_STATUS, .count = STATUS_VALUES};
    status.values[STATUS_POSITION] = odometry_position_mm();
    status.values[STATUS_BATTERY] = battery_percent();
    status.values[STATUS_JOB] = (int32_t)mission_state();
    status.values[STATUS_CAUSE] = (int32_t)safe_state_cause();
    uint8_t bytes[PROTOCOL_LONGEST];
    int count = protocol_pack(&status, bytes);
    for (int i = 0; i < count; i++) {
        // Without room, the message is lost, and the next one follows soon.
        board_radio_write(bytes[i]);
    }
}
