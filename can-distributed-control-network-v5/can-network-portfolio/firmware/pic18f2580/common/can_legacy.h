#ifndef CAN_LEGACY_H
#define CAN_LEGACY_H

#include <xc.h>
#include <stdint.h>

typedef struct
{
    uint16_t id;
    uint8_t dlc;
    uint8_t data[8];
} can_frame_t;

uint8_t CAN_LegacyInit(void);
uint8_t CAN_SendStandard(uint16_t id, const uint8_t *data, uint8_t dlc,
                         uint32_t timeout_cycles);
uint8_t CAN_ReceiveRXB0(can_frame_t *frame);

#endif
