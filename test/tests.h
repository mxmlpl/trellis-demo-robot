// Every test. `make test` writes this file's list as JUnit XML, too.
#ifndef TESTS_H
#define TESTS_H

#include <stdbool.h>

#include "check.h"

// X(file, name)
#define TESTS(X) \
    X(driving, test_delivers_to_every_station) \
    X(driving, test_refuses_an_unknown_station) \
    X(driving, test_never_drives_too_fast) \
    X(driving, test_speeds_up_gently) \
    X(driving, test_measures_the_position) \
    X(safety, test_stops_in_time_for_an_obstacle) \
    X(safety, test_never_reaches_the_obstacle) \
    X(safety, test_goes_on_when_the_way_is_free) \
    X(safety, test_is_slow_near_an_obstacle) \
    X(safety, test_contact_leads_to_the_safe_state) \
    X(safety, test_a_silent_sensor_leads_to_the_safe_state) \
    X(safety, test_does_not_drive_in_the_safe_state) \
    X(safety, test_a_reset_needs_the_cause_to_be_gone) \
    X(safety, test_a_reset_does_nothing_while_a_cause_is_present) \
    X(safety, test_waits_for_a_new_job_after_a_reset) \
    X(safety, test_a_stalled_navigation_leads_to_the_safe_state) \
    X(safety, test_the_first_cause_stays) \
    X(battery, test_refuses_jobs_on_a_low_battery) \
    X(battery, test_finishes_a_job_on_a_low_battery) \
    X(battery, test_an_empty_battery_leads_to_the_safe_state) \
    X(battery, test_the_charge_is_between_0_and_100) \
    X(radio, test_a_message_survives_packing) \
    X(radio, test_ignores_every_damaged_message) \
    X(radio, test_understands_the_message_after_noise) \
    X(radio, test_the_operator_can_drive_by_hand) \
    X(radio, test_obeys_the_stop_command) \
    X(radio, test_obeys_the_stop_command_after_any_stray_byte) \
    X(radio, test_obeys_the_stop_command_after_a_message_was_cut_off) \
    X(radio, test_a_stop_ends_the_job_even_with_a_reset_right_after_it) \
    X(radio, test_ends_the_job_without_a_connection) \
    X(radio, test_reports_the_status) \
    X(radio, test_reports_the_cause_of_a_stop)

#define DECLARE(file, name) void name(void);
TESTS(DECLARE)
#undef DECLARE

#endif
