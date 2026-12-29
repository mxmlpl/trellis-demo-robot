#include "tests.h"

#include <math.h>
#include <stdlib.h>

#include "../sim/world.h"
#include "../src/application/mission.h"
#include "../src/drivers/odometry.h"

// trellis: verifies SR-01
void test_delivers_to_every_station(void)
{
    const double places[] = {0, 4000, 8000};
    world_start();
    for (int station = 3; station >= 1; station--) {
        world_send(MESSAGE_GO, station);
        world_run_connected(20000);
        CHECK(mission_state() == MISSION_ARRIVED);
        CHECK(world_speed() == 0);
        CHECK(fabs(world.position_mm - places[station - 1]) < 50);
    }
}

// trellis: verifies SR-01
void test_refuses_an_unknown_station(void)
{
    world_start();
    world_send(MESSAGE_GO, 4);
    world_send(MESSAGE_GO, 0);
    world_run_connected(1000);
    CHECK(mission_state() == MISSION_IDLE);
    CHECK(world.position_mm == 0);
}

// trellis: verifies SR-02
void test_never_drives_too_fast(void)
{
    world_start();
    world_send(MESSAGE_GO, 3);
    world_run_connected(20000);
    CHECK(world.fastest_mm_s > 1100);
    CHECK(world.fastest_mm_s <= 1200);
}

// trellis: verifies SR-03
void test_speeds_up_gently(void)
{
    world_start();
    world_send(MESSAGE_GO, 3);
    world_run_connected(20000);
    world_send(MESSAGE_GO, 1);
    world_run_connected(20000);
    CHECK(world.hardest_mm_s2 > 0);
    CHECK(world.hardest_mm_s2 <= 800);
}

// trellis: verifies SR-04
void test_measures_the_position(void)
{
    world_start();
    world_send(MESSAGE_GO, 3);
    for (int i = 0; i < 100; i++) {
        world_run_connected(200);
        double error = fabs(odometry_position_mm() - world.position_mm);
        CHECK(error <= 2 + world.position_mm / 100);
    }
}
