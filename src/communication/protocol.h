#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <stdbool.h>
#include <stdint.h>

// A message is: start byte, type, number of values, values, checksum.
typedef enum {
    MESSAGE_PING,    // To the robot: still connected
    MESSAGE_GO,      // To the robot, with the number of a station
    MESSAGE_STOP,    // To the robot: enter the safe state
    MESSAGE_RESET,   // To the robot: leave the safe state
    MESSAGE_STATUS,  // From the robot
    MESSAGE_JOG,     // To the robot, with a speed: drive by hand
} MessageType;

// The values of a status message
enum { STATUS_POSITION, STATUS_BATTERY, STATUS_JOB, STATUS_CAUSE, STATUS_VALUES };

enum { PROTOCOL_VALUES = 4, PROTOCOL_LONGEST = 4 + 4 * PROTOCOL_VALUES };

typedef struct {
    MessageType type;
    int count;
    int32_t values[PROTOCOL_VALUES];
} Message;

typedef struct {
    uint8_t bytes[PROTOCOL_LONGEST];
    int count;
} Parser;

// Returns the number of bytes, at most PROTOCOL_LONGEST.
int protocol_pack(const Message *message, uint8_t *bytes);
// Takes the next byte. After each one, call `protocol_next` until it is false.
void protocol_take(Parser *parser, uint8_t byte);
// The next valid message, if one is complete
bool protocol_next(Parser *parser, Message *message);

#endif
