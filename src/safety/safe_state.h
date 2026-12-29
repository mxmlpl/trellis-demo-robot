#ifndef SAFE_STATE_H
#define SAFE_STATE_H

#include <stdbool.h>

// The robot may not move while this is active.
typedef enum {
    CAUSE_NONE,
    CAUSE_CONTACT,
    CAUSE_RANGE_SENSOR,
    CAUSE_BATTERY,
    CAUSE_NAVIGATION,
    CAUSE_OPERATOR,
} Cause;

void safe_state_start(void);
// Says whether something is wrong right now. If it is, the safe state begins,
// and it stays when the cause is gone.
void safe_state_report(Cause cause, bool is_present);
// Does nothing while any cause is still present.
void safe_state_reset(void);
bool safe_state_active(void);
// The first cause, or none
Cause safe_state_cause(void);

#endif
