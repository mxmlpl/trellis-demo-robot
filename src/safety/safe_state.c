#include "safe_state.h"

static Cause first_cause;
static unsigned present;  // One bit for each cause

void safe_state_start(void)
{
    first_cause = CAUSE_NONE;
    present = 0;
}

void safe_state_report(Cause cause, bool is_present)
{
    if (!is_present) {
        present &= ~(1u << cause);
        return;
    }
    present |= 1u << cause;
    if (first_cause == CAUSE_NONE) {
        first_cause = cause;
    }
}

void safe_state_reset(void)
{
    if (present == 0) {
        first_cause = CAUSE_NONE;
    }
}

bool safe_state_active(void)
{
    return first_cause != CAUSE_NONE;
}

Cause safe_state_cause(void)
{
    return first_cause;
}
