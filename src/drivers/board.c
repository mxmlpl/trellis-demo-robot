#include "board.h"

#include <string.h>

enum { QUEUE_SIZE = 1024 };

typedef struct {
    uint8_t bytes[QUEUE_SIZE];
    unsigned first;
    unsigned count;
} Queue;

static int32_t registers[BOARD_REGISTERS];
static Queue incoming;
static Queue outgoing;

static bool push(Queue *queue, uint8_t byte)
{
    if (queue->count == QUEUE_SIZE) {
        return false;
    }
    queue->bytes[(queue->first + queue->count) % QUEUE_SIZE] = byte;
    queue->count++;
    return true;
}

static bool pop(Queue *queue, uint8_t *byte)
{
    if (queue->count == 0) {
        return false;
    }
    *byte = queue->bytes[queue->first];
    queue->first = (queue->first + 1) % QUEUE_SIZE;
    queue->count--;
    return true;
}

void board_reset(void)
{
    memset(registers, 0, sizeof registers);
    incoming = (Queue){0};
    outgoing = (Queue){0};
}

int32_t board_read(Register reg)
{
    return registers[reg];
}

void board_write(Register reg, int32_t value)
{
    registers[reg] = value;
}

uint32_t board_time_ms(void)
{
    return (uint32_t)registers[BOARD_CLOCK_MS];
}

bool board_radio_read(uint8_t *byte)
{
    return pop(&incoming, byte);
}

bool board_radio_write(uint8_t byte)
{
    return push(&outgoing, byte);
}

bool board_radio_arrive(uint8_t byte)
{
    return push(&incoming, byte);
}

bool board_radio_leave(uint8_t *byte)
{
    return pop(&outgoing, byte);
}
