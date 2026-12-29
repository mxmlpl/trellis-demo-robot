#include "tests.h"

#include "../sim/world.h"
#include "../src/application/mission.h"
#include "../src/safety/safe_state.h"

// On the way to station 3 at full speed, at about 2 m.
static void drive(void)
{
    world_start();
    world_send(MESSAGE_GO, 3);
    world_run_connected(2500);
}

static bool in_safe_state_because_of(Cause cause)
{
    return safe_state_active() && safe_state_cause() == cause;
}

// trellis: verifies SR-05
void test_stops_in_time_for_an_obstacle(void)
{
    drive();
    CHECK(world_speed() > 1000);
    world.obstacle_mm = world.position_mm + 511;  // 499 after the next 10 ms
    world_run_connected(200);
    CHECK(world_speed() == 0);
}

// trellis: verifies SR-05
void test_never_reaches_the_obstacle(void)
{
    drive();
    world.obstacle_mm = 5000;
    world_run_connected(10000);
    CHECK(world_speed() == 0);
    CHECK(world.position_mm < 5000 - 450);
    CHECK(!safe_state_active());
}

// trellis: verifies SR-01
void test_goes_on_when_the_way_is_free(void)
{
    drive();
    world.obstacle_mm = 5000;
    world_run_connected(10000);
    world.obstacle_mm = WORLD_FREE;
    world_run_connected(10000);
    CHECK(mission_state() == MISSION_ARRIVED);
}

// trellis: verifies SR-06
void test_is_slow_near_an_obstacle(void)
{
    drive();
    world.obstacle_mm = world.position_mm + 1511;  // 1499 after the next 10 ms
    world_step();
    CHECK(world_speed() > 0);
    CHECK(world_speed() <= 300);
}

// trellis: verifies SR-07
void test_contact_leads_to_the_safe_state(void)
{
    drive();
    world.bumper_pressed = true;
    world_step();
    CHECK(in_safe_state_because_of(CAUSE_CONTACT));
    CHECK(world_speed() == 0);
}

// trellis: verifies SR-08
void test_a_silent_sensor_leads_to_the_safe_state(void)
{
    drive();
    world.range_sensor_works = false;
    world_run_connected(100);
    CHECK(!safe_state_active());
    world_step();
    CHECK(in_safe_state_because_of(CAUSE_RANGE_SENSOR));
    CHECK(world_speed() == 0);
}

// trellis: verifies SR-09
void test_does_not_drive_in_the_safe_state(void)
{
    drive();
    world.bumper_pressed = true;
    world_step();
    double place = world.position_mm;
    world_send(MESSAGE_GO, 2);
    world_run_connected(5000);
    CHECK(world.position_mm == place);
    CHECK(mission_state() == MISSION_IDLE);
}

// trellis: verifies SR-10
void test_a_reset_needs_the_cause_to_be_gone(void)
{
    drive();
    world.bumper_pressed = true;
    world_step();
    world_send(MESSAGE_RESET, 0);
    world_run_connected(100);
    CHECK(safe_state_active());
    world.bumper_pressed = false;
    world_run_connected(5000);
    CHECK(safe_state_active());
    world_send(MESSAGE_RESET, 0);
    world_run_connected(100);
    CHECK(!safe_state_active());
}

// trellis: verifies SR-10
void test_a_reset_does_nothing_while_a_cause_is_present(void)
{
    safe_state_start();
    safe_state_report(CAUSE_CONTACT, true);
    safe_state_report(CAUSE_BATTERY, true);
    safe_state_report(CAUSE_CONTACT, false);
    safe_state_reset();
    CHECK(in_safe_state_because_of(CAUSE_CONTACT));
    safe_state_report(CAUSE_BATTERY, false);
    safe_state_reset();
    CHECK(!safe_state_active());
}

// trellis: verifies SR-10
void test_waits_for_a_new_job_after_a_reset(void)
{
    drive();
    world_send(MESSAGE_STOP, 0);
    world_run_connected(100);
    world_send(MESSAGE_RESET, 0);
    world_run_connected(5000);
    CHECK(world_speed() == 0);
    world_send(MESSAGE_GO, 3);
    world_run_connected(20000);
    CHECK(mission_state() == MISSION_ARRIVED);
}

// trellis: verifies SR-11
void test_a_stalled_navigation_leads_to_the_safe_state(void)
{
    drive();
    world.navigation_works = false;
    world_run_connected(100);
    CHECK(!safe_state_active());
    world_step();
    CHECK(in_safe_state_because_of(CAUSE_NAVIGATION));
    CHECK(world_speed() == 0);
}

// trellis: verifies SR-18
void test_the_first_cause_stays(void)
{
    drive();
    world.bumper_pressed = true;
    world_step();
    world.range_sensor_works = false;
    world_run_connected(1000);
    CHECK(in_safe_state_because_of(CAUSE_CONTACT));
}
