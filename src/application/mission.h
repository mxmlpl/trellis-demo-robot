#ifndef MISSION_H
#define MISSION_H

#include <stdbool.h>
#include <stdint.h>

typedef enum { MISSION_IDLE, MISSION_DRIVING, MISSION_ARRIVED } MissionState;

void mission_start(void);
// False if the robot refuses the job.
bool mission_go_to(int32_t station);
void mission_cancel(void);
MissionState mission_state(void);
void mission_run(void);

#endif
