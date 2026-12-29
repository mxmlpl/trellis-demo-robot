// Shows a short day of the robot: a delivery, somebody in the way, and a bump.
#include <stdio.h>
#include <string.h>

#include "../src/application/mission.h"
#include "../src/safety/safe_state.h"
#include "world.h"

enum { WIDTH = 41 };

static const double mm_per_sign = 200;

static const char *const jobs[] = {"waiting", "driving", "arrived"};
static const char *const causes[] = {
    "", "contact", "range sensor lost", "battery empty", "navigation stalled", "stopped by operator",
};

static void put(char *aisle, double mm, char sign)
{
    int place = (int)(mm / mm_per_sign + 0.5);
    if (place >= 0 && place < WIDTH) {
        aisle[place] = sign;
    }
}

static void show(void)
{
    char aisle[WIDTH + 1];
    memset(aisle, '.', WIDTH);
    aisle[WIDTH] = '\0';
    put(aisle, 0, '1');
    put(aisle, 4000, '2');
    put(aisle, 8000, '3');
    put(aisle, world.obstacle_mm, 'P');
    put(aisle, world.position_mm, 'R');
    printf("%5.1f s  %s  %5.0f mm/s  ", world.time_ms / 1000.0, aisle, world_speed());
    if (safe_state_active()) {
        printf("SAFE STATE: %s\n", causes[safe_state_cause()]);
    } else {
        printf("%s\n", jobs[mission_state()]);
    }
}

static void run(double seconds)
{
    for (int i = 0; i < (int)(seconds * 2); i++) {
        world_run_connected(500);
        show();
    }
}

static void run_until_done(void)
{
    do {
        run(0.5);
    } while (mission_state() == MISSION_DRIVING && world.time_ms < 60000);
}

int main(void)
{
    world_start();
    printf("R is the robot, P a person, and 1 to 3 are the stations.\n\n");

    puts("Job: drive to station 3.");
    world_send(MESSAGE_GO, 3);
    run(3);

    puts("A person steps into the aisle.");
    world.obstacle_mm = 5000;
    run(5);

    puts("The person walks away.");
    world.obstacle_mm = WORLD_FREE;
    run_until_done();

    puts("Job: back to station 1. On the way, something hits the bumper.");
    world_send(MESSAGE_GO, 1);
    run(2);
    world.bumper_pressed = true;
    run(1);

    puts("The bumper is free again, and the operator resets the robot.");
    world.bumper_pressed = false;
    world_step();
    world_send(MESSAGE_RESET, 0);
    world_step();
    world_send(MESSAGE_GO, 1);
    run_until_done();

    bool is_home = mission_state() == MISSION_ARRIVED;
    puts(is_home ? "\nBack at station 1." : "\nThe robot did not come back.");
    return is_home ? 0 : 1;
}
