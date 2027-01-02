#include "tests.h"

#include <math.h>
#include <string.h>

#include "world.h"
#include "../src/application/mission.h"
#include "../src/drivers/board.h"
#include "../src/safety/safe_state.h"

void test_a_message_survives_packing(void)
{
    Message sent = {.type = MESSAGE_STATUS, .count = 4, .values = {-1, 2147483647, 0, 77}};
    uint8_t bytes[PROTOCOL_LONGEST];
    int count = protocol_pack(&sent, bytes);
    Parser parser = {0};
    Message received;
    for (int i = 0; i < count; i++) {
        CHECK(!protocol_next(&parser, &received));
        protocol_take(&parser, bytes[i]);
    }
    CHECK(protocol_next(&parser, &received));
    CHECK(!protocol_next(&parser, &sent));
    CHECK(received.type == sent.type && received.count == sent.count);
    CHECK(memcmp(received.values, sent.values, sizeof sent.values) == 0);
}

// trellis: verifies SR-14
void test_ignores_every_damaged_message(void)
{
    Message go = {.type = MESSAGE_GO, .count = 1, .values = {2}};
    uint8_t bytes[PROTOCOL_LONGEST];
    int count = protocol_pack(&go, bytes);
    for (int bit = 0; bit < 8 * count; bit++) {
        world_start();
        for (int i = 0; i < count; i++) {
            int damage = i == bit / 8 ? 1 << bit % 8 : 0;
            board_radio_arrive((uint8_t)(bytes[i] ^ damage));
        }
        world_run(100);
        CHECK(mission_state() == MISSION_IDLE);
    }
}

// trellis: verifies SR-14
void test_understands_the_message_after_noise(void)
{
    world_start();
    const uint8_t noise[] = {0x00, 0xa5, 0xff, 0x13, 0xa5, 0x01, 0x09};
    for (size_t i = 0; i < sizeof noise; i++) {
        board_radio_arrive(noise[i]);
    }
    world_send(MESSAGE_GO, 2);
    world_run(100);
    CHECK(mission_state() == MISSION_DRIVING);
}

void test_the_operator_can_drive_by_hand(void)
{
    world_start();
    world_send(MESSAGE_JOG, 500);
    world_run_connected(1000);
    CHECK(world_speed() == 500);
    world_send(MESSAGE_JOG, 0);
    world_run_connected(100);
    CHECK(world_speed() == 0);
}

// trellis: verifies SR-15
void test_obeys_the_stop_command(void)
{
    world_start();
    world_send(MESSAGE_GO, 3);
    world_run_connected(2000);
    world_send(MESSAGE_STOP, 0);
    world_step();
    CHECK(safe_state_active());
    CHECK(safe_state_cause() == CAUSE_OPERATOR);
    CHECK(world_speed() == 0);
}

// trellis: verifies SR-15
void test_obeys_the_stop_command_after_any_stray_byte(void)
{
    for (int stray = 0; stray < 256; stray++) {
        world_start();
        board_radio_arrive((uint8_t)stray);
        world_send(MESSAGE_STOP, 0);
        world_step();
        CHECK(safe_state_active());
    }
}

// trellis: verifies SR-15
void test_obeys_the_stop_command_after_a_message_was_cut_off(void)
{
    Message go = {.type = MESSAGE_GO, .count = 1, .values = {2}};
    uint8_t bytes[PROTOCOL_LONGEST];
    int count = protocol_pack(&go, bytes);
    for (int cut = 1; cut < count; cut++) {
        world_start();
        for (int i = 0; i < cut; i++) {
            board_radio_arrive(bytes[i]);
        }
        world_send(MESSAGE_STOP, 0);
        world_step();
        CHECK(safe_state_active());
    }
}

// trellis: verifies SR-15
void test_a_stop_ends_the_job_even_with_a_reset_right_after_it(void)
{
    world_start();
    world_send(MESSAGE_GO, 3);
    world_run_connected(2000);
    world_send(MESSAGE_STOP, 0);
    world_send(MESSAGE_RESET, 0);
    world_step();
    CHECK(mission_state() == MISSION_IDLE);
    CHECK(world_speed() == 0);
}

// trellis: verifies SR-16
void test_ends_the_job_without_a_connection(void)
{
    world_start();
    world_send(MESSAGE_GO, 3);
    world_run(2000);
    CHECK(mission_state() == MISSION_DRIVING);
    world_run(20);
    CHECK(mission_state() == MISSION_IDLE);
    CHECK(world_speed() == 0);
}

// trellis: verifies SR-17
void test_reports_the_status(void)
{
    world_start();
    world_send(MESSAGE_GO, 3);
    Message message;
    while (world_receive(&message)) {
    }
    int count = 0;
    for (int i = 0; i < 300; i++) {
        world_step();
        while (world_receive(&message)) {
            CHECK(message.type == MESSAGE_STATUS);
            count++;
            if (count == 3) {
                CHECK(fabs(message.values[STATUS_POSITION] - world.position_mm) <= 2);
                CHECK(message.values[STATUS_BATTERY] > 70);
                CHECK(message.values[STATUS_JOB] == MISSION_DRIVING);
                CHECK(message.values[STATUS_CAUSE] == CAUSE_NONE);
            }
        }
    }
    CHECK(count == 6);
}

// trellis: verifies SR-18
void test_reports_the_cause_of_a_stop(void)
{
    world_start();
    world.bumper_pressed = true;
    world_run_connected(1000);
    Message message, last = {0};
    while (world_receive(&message)) {
        last = message;
    }
    CHECK(last.values[STATUS_CAUSE] == CAUSE_CONTACT);
}
