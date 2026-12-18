#include "can_protocol.h"

can_command_t can_decode_command(const uint8_t payload[CAN_COMMAND_PAYLOAD_LENGTH])
{
    if (payload == 0)
    {
        return CAN_COMMAND_INVALID;
    }

    if ((payload[0] == 0xFFu) && (payload[1] == 0xFFu))
    {
        return CAN_COMMAND_ON;
    }

    if ((payload[0] == 0xAAu) && (payload[1] == 0xAAu))
    {
        return CAN_COMMAND_OFF;
    }

    return CAN_COMMAND_INVALID;
}
