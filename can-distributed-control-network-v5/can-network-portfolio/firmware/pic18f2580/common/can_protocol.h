#ifndef CAN_PROTOCOL_H
#define CAN_PROTOCOL_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define CAN_COMMAND_PAYLOAD_LENGTH 2u

typedef enum
{
    CAN_COMMAND_INVALID = 0,
    CAN_COMMAND_ON,
    CAN_COMMAND_OFF
} can_command_t;

/* Legacy application payloads documented in the thesis. */
can_command_t can_decode_command(const uint8_t payload[CAN_COMMAND_PAYLOAD_LENGTH]);

#ifdef __cplusplus
}
#endif

#endif
