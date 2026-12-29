#ifndef BOARD_H
#define BOARD_H

#include <stdbool.h>
#include <stdint.h>

// The registers of the circuit board. On a PC they are plain memory, and the
// simulated warehouse in `sim/` plays the hardware.
typedef enum {
    BOARD_CLOCK_MS,
    BOARD_MOTOR_LEFT,    // mm/s
    BOARD_MOTOR_RIGHT,
    BOARD_ENCODER_LEFT,  // Ticks since the start
    BOARD_ENCODER_RIGHT,
    BOARD_RANGE_MM,
    BOARD_RANGE_VALID,
    BOARD_BUMPER,
    BOARD_BATTERY_MV,
    BOARD_REGISTERS,
} Register;

enum { BOARD_TICKS_PER_M = 2000 };

void board_reset(void);
int32_t board_read(Register reg);
void board_write(Register reg, int32_t value);
uint32_t board_time_ms(void);

// False if there is no byte or no room.
bool board_radio_read(uint8_t *byte);
bool board_radio_write(uint8_t byte);

// The other end of the radio, for the simulated warehouse
bool board_radio_arrive(uint8_t byte);
bool board_radio_leave(uint8_t *byte);

#endif
