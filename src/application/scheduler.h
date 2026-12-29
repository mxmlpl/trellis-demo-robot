#ifndef SCHEDULER_H
#define SCHEDULER_H

void scheduler_start(void);
// Has to be called every 10 ms.
void scheduler_run(void);
// As if the navigation were stuck, to test that this is noticed
void scheduler_run_without_navigation(void);

#endif
