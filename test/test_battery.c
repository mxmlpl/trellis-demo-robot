#include "tests.h"

#include "../sim/world.h"
#include "../src/application/mission.h"
#include "../src/drivers/battery.h"
#include "../src/safety/safe_state.h"

// trellis: verifies SR-12
void test_refuses_jobs_on_a_low_battery(void)
{
    world_start();
    world.battery_mv = 23470;
    world_step();
    CHECK(battery_percent() == 19);
    world_send(MESSAGE_GO, 2);
    world_run_connected(1000);
    CHECK(mission_state() == MISSION_IDLE);
    CHECK(!safe_state_active());
    world.battery_mv = 23500;
    world_step();
    CHECK(battery_percent() == 20);
    world_send(MESSAGE_GO, 2);
    world_step();
    CHECK(mission_state() == MISSION_DRIVING);
}

// trellis: verifies SR-01
void test_finishes_a_job_on_a_low_battery(void)
{
    world_start();
    world_send(MESSAGE_GO, 2);
    world_run_connected(1000);
    world.battery_mv = 23400;
    world_run_connected(10000);
    CHECK(mission_state() == MISSION_ARRIVED);
}

// trellis: verifies SR-13
void test_an_empty_battery_leads_to_the_safe_state(void)
{
    world_start();
    world_send(MESSAGE_GO, 3);
    world_run_connected(2000);
    world.battery_mv = 22400;
    world_step();
    CHECK(battery_percent() == 5);
    CHECK(!safe_state_active());
    world.battery_mv = 22360;
    world_step();
    CHECK(battery_percent() == 4);
    CHECK(safe_state_active());
    CHECK(safe_state_cause() == CAUSE_BATTERY);
    CHECK(world_speed() == 0);
}

void test_the_charge_is_between_0_and_100(void)
{
    world_start();
    world.battery_mv = 21000;
    world_step();
    CHECK(battery_percent() == 0);
    world.battery_mv = 25700;
    world_step();
    CHECK(battery_percent() == 50);
    world.battery_mv = 30000;
    world_step();
    CHECK(battery_percent() == 100);
}
