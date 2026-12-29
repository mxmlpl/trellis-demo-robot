#include "world.h"

#include <math.h>

#include "../src/application/scheduler.h"
#include "../src/drivers/board.h"

World world;

static Parser from_robot;
static double ticks;

static void set_inputs(void)
{
    double distance = fabs(world.obstacle_mm - world.position_mm);
    board_write(BOARD_CLOCK_MS, (int32_t)world.time_ms);
    board_write(BOARD_RANGE_MM, distance > 8000 ? 8000 : (int32_t)distance);
    board_write(BOARD_RANGE_VALID, world.range_sensor_works);
    board_write(BOARD_BUMPER, world.bumper_pressed);
    board_write(BOARD_BATTERY_MV, (int32_t)world.battery_mv);
    // The robot drives a slight curve, so one wheel turns more than the other.
    board_write(BOARD_ENCODER_LEFT, (int32_t)(ticks * 1.02));
    board_write(BOARD_ENCODER_RIGHT, (int32_t)(ticks * 0.98));
}

void world_start(void)
{
    world = (World){
        .obstacle_mm = WORLD_FREE,
        .battery_mv = 28000,
        .range_sensor_works = true,
        .navigation_works = true,
    };
    ticks = 0;
    from_robot = (Parser){0};
    board_reset();
    set_inputs();
    scheduler_start();
    world_step();
}

double world_speed(void)
{
    return (board_read(BOARD_MOTOR_LEFT) + board_read(BOARD_MOTOR_RIGHT)) / 2.0;
}

void world_step(void)
{
    double before = world_speed();
    world.time_ms += 10;
    world.position_mm += before / 100;
    world.battery_mv -= fabs(before) / 40000;
    const double ticks_per_mm = (int)BOARD_TICKS_PER_M / 1000.0;
    ticks = world.position_mm * ticks_per_mm;
    set_inputs();
    if (world.navigation_works) {
        scheduler_run();
    } else {
        scheduler_run_without_navigation();
    }
    double after = world_speed();
    double gain = (fabs(after) - fabs(before)) * 100;
    if (gain > world.hardest_mm_s2) {
        world.hardest_mm_s2 = gain;
    }
    if (fabs(after) > world.fastest_mm_s) {
        world.fastest_mm_s = fabs(after);
    }
}

void world_run(uint32_t ms)
{
    for (uint32_t i = 0; i < ms / 10; i++) {
        world_step();
    }
}

void world_send(MessageType type, int32_t value)
{
    uint8_t bytes[PROTOCOL_LONGEST];
    Message message = {.type = type, .count = 1, .values = {value}};
    int count = protocol_pack(&message, bytes);
    for (int i = 0; i < count; i++) {
        board_radio_arrive(bytes[i]);
    }
}

void world_run_connected(uint32_t ms)
{
    for (uint32_t i = 0; i < ms / 10; i++) {
        if (i % 50 == 0) {
            world_send(MESSAGE_PING, 0);
        }
        world_step();
    }
}

bool world_receive(Message *message)
{
    uint8_t byte;
    while (!protocol_next(&from_robot, message)) {
        if (!board_radio_leave(&byte)) {
            return false;
        }
        protocol_take(&from_robot, byte);
    }
    return true;
}
