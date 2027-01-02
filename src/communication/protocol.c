#include "protocol.h"

#include <string.h>

enum { START = 0xa5, HEADER = 3 };

// CRC-8 with the polynomial 0x07
static uint8_t checksum(const uint8_t *bytes, int count)
{
    unsigned crc = 0xff;
    for (int i = 0; i < count; i++) {
        crc ^= bytes[i];
        for (int bit = 0; bit < 8; bit++) {
            crc = crc & 0x80 ? (crc << 1 ^ 0x07) & 0xff : crc << 1;
        }
    }
    return (uint8_t)crc;
}

int protocol_pack(const Message *message, uint8_t *bytes)
{
    int count = 0;
    bytes[count++] = START;
    bytes[count++] = (uint8_t)message->type;
    bytes[count++] = (uint8_t)message->count;
    for (int i = 0; i < message->count; i++) {
        uint32_t value = (uint32_t)message->values[i];
        for (int shift = 0; shift < 32; shift += 8) {
            bytes[count++] = (uint8_t)(value >> shift);
        }
    }
    bytes[count] = checksum(bytes + 1, count - 1);
    return count + 1;
}

static void drop(Parser *parser, int count)
{
    parser->count -= count;
    memmove(parser->bytes, parser->bytes + count, (size_t)parser->count);
}

// Below zero for an unknown type
static int values_of(uint8_t type)
{
    switch (type) {
    case MESSAGE_PING:
    case MESSAGE_GO:
    case MESSAGE_STOP:
    case MESSAGE_RESET:
    case MESSAGE_JOG:
        return 1;
    case MESSAGE_STATUS:
        return STATUS_VALUES;
    default:
        return -1;
    }
}

void protocol_take(Parser *parser, uint8_t byte)
{
    if (parser->count == PROTOCOL_LONGEST) {
        drop(parser, 1);
    }
    parser->bytes[parser->count++] = byte;
}

bool protocol_next(Parser *parser, Message *message)
{
    const uint8_t *bytes = parser->bytes;
    // Whatever is no message costs only its first byte, because a real message
    // may start right behind it.
    for (; parser->count > 0; drop(parser, 1)) {
        if (bytes[0] != START) {
            continue;
        }
        if (parser->count < HEADER) {
            return false;
        }
        int values = values_of(bytes[1]);
        if (values != bytes[2]) {
            continue;
        }
        int length = HEADER + 4 * values + 1;
        if (parser->count < length) {
            return false;
        }
        if (checksum(bytes + 1, length - 2) != bytes[length - 1]) {
            continue;
        }
        *message = (Message){.type = (MessageType)bytes[1], .count = values};
        for (int i = 0; i < values; i++) {
            uint32_t value = 0;
            for (int part = 0; part < 4; part++) {
                value |= (uint32_t)bytes[HEADER + 4 * i + part] << (8 * part);
            }
            message->values[i] = (int32_t)value;
        }
        drop(parser, length);
        return true;
    }
    return false;
}
