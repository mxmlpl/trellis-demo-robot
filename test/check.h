// A tiny test tool: a failed check ends the test and says where.
#ifndef CHECK_H
#define CHECK_H

#include <stdio.h>

extern int check_failed;

#define CHECK(condition)                                                    \
    do {                                                                    \
        if (!(condition)) {                                                 \
            printf("  %s:%d: not true: %s\n", __FILE__, __LINE__, #condition); \
            check_failed = 1;                                               \
            return;                                                         \
        }                                                                   \
    } while (0)

#endif
