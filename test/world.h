// What the tests use in place of motors, sensors and a real aisle. It only
// reads and sets the registers of the board, as the hardware would.
#ifndef WORLD_H
#define WORLD_H

#include <stdbool.h>
#include <stdint.h>

#include "../src/communication/protocol.h"

enum { WORLD_FREE = 1000000 };  // No obstacle

typedef struct {
    uint32_t time_ms;
    double position_mm;      // Where the robot really is
    double obstacle_mm;      // Where somebody stands, or WORLD_FREE
    double battery_mv;
    bool range_sensor_works;
    bool bumper_pressed;
    bool navigation_works;
    double fastest_mm_s;     // Since the start
    double hardest_mm_s2;    // Fastest gain of speed since the start
} World;

extern World world;

void world_start(void);           // A new robot at station 1, 10 ms old
void world_step(void);            // 10 ms go by
void world_run(uint32_t ms);
double world_speed(void);         // Of the motors, in mm/s

void world_send(MessageType type, int32_t value);
bool world_receive(Message *message);  // The next message from the robot
// Like `world_run`, but the operator's device stays connected.
void world_run_connected(uint32_t ms);

#endif
