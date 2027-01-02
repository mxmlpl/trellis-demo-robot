#ifndef REMOTE_COMMANDS_H
#define REMOTE_COMMANDS_H

#include <stdint.h>

void remote_commands_start(void);
void remote_commands_run(uint32_t now_ms);
// Drives by hand, without waiting for the rest of the robot.
void remote_commands_drive(void);

#endif
