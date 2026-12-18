#include <assert.h>
#include <stdint.h>
#include "../firmware/pic18f2580/common/can_protocol.h"

int main(void)
{
    const uint8_t on_payload[2] = {0xFFu, 0xFFu};
    const uint8_t off_payload[2] = {0xAAu, 0xAAu};
    const uint8_t invalid_payload[2] = {0xFFu, 0xAAu};

    assert(can_decode_command(on_payload) == CAN_COMMAND_ON);
    assert(can_decode_command(off_payload) == CAN_COMMAND_OFF);
    assert(can_decode_command(invalid_payload) == CAN_COMMAND_INVALID);
    assert(can_decode_command(0) == CAN_COMMAND_INVALID);
    return 0;
}
