#include "remote_commands.h"

#include "../application/mission.h"
#include "../drivers/board.h"
#include "../safety/safe_state.h"
#include "protocol.h"

enum { LONGEST_SILENCE_MS = 2000 };

static Parser parser;
static uint32_t last_message_ms;

void remote_commands_start(void)
{
    parser = (Parser){0};
    last_message_ms = 0;
}

static void carry_out(const Message *message)
{
    switch (message->type) {
    case MESSAGE_GO:
        mission_go_to(message->values[0]);
        break;
    case MESSAGE_STOP:
        mission_cancel();
        safe_state_report(CAUSE_OPERATOR, true);
        // Nothing is broken, so a reset may follow at any time.
        safe_state_report(CAUSE_OPERATOR, false);
        break;
    case MESSAGE_RESET:
        safe_state_reset();
        break;
    case MESSAGE_PING:
    case MESSAGE_STATUS:
        break;
    }
}

void remote_commands_run(uint32_t now_ms)
{
    uint8_t byte;
    Message message;
    while (board_radio_read(&byte)) {
        protocol_take(&parser, byte);
        while (protocol_next(&parser, &message)) {
            last_message_ms = now_ms;
            carry_out(&message);
        }
    }
    if (mission_state() == MISSION_DRIVING && now_ms - last_message_ms > LONGEST_SILENCE_MS) {
        mission_cancel();
    }
}
