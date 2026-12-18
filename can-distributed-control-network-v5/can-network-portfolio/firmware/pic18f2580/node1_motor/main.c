/*
 * NODE1 — Motor telemetry publisher
 * PIC18F2580 / ECAN / MCP2562
 *
 * Publishes synthetic motor telemetry periodically for network integration
 * and bus-load testing. Values are deterministic test data, not sensor
 * measurements and not a motor-control safety function.
 */
#include <xc.h>
#include <stdint.h>
#include "../common/can_legacy.h"

#define _XTAL_FREQ 16000000UL
#define NODE1_PERIOD_MS 100u

#define CAN_ID_MOTOR_STATUS  0x300u
#define CAN_ID_MOTOR_THERMAL 0x301u
#define CAN_ID_MOTOR_SPEED   0x302u

static uint16_t sequence_number;

static void Clock_Init16MHz(void)
{
    OSCCONbits.IDLEN = 0u;
    OSCCONbits.IRCF0 = 0u;
    OSCCONbits.IRCF1 = 1u;
    OSCCONbits.IRCF2 = 1u; /* 4 MHz INTOSC */
    OSCCONbits.SCS0 = 0u;
    OSCCONbits.SCS1 = 1u;  /* Internal oscillator */
    OSCTUNEbits.PLLEN = 1u; /* 4 MHz x 4 = 16 MHz */
}

static uint8_t SendFrame(uint16_t id, const uint8_t *data, uint8_t dlc)
{
    return CAN_SendStandard(id, data, dlc, 50000UL);
}

static void PublishMotorTelemetry(void)
{
    uint8_t status[8];
    uint8_t thermal[4];
    uint8_t speed[6];

    /* Deterministic changing dummy values for CAN traffic validation. */
    uint16_t rpm = (uint16_t)(1200u + ((sequence_number * 37u) % 1800u));
    uint16_t motor_temp_centi = (uint16_t)(3500u + ((sequence_number * 11u) % 2500u));
    uint16_t velocity_centi_kmh = (uint16_t)((rpm * 7u) / 100u);
    uint16_t current_centi_a = (uint16_t)(250u + ((sequence_number * 13u) % 900u));
    uint16_t torque_centi_nm = (uint16_t)(800u + ((sequence_number * 17u) % 1200u));

    status[0] = (uint8_t)(sequence_number & 0xFFu);
    status[1] = (uint8_t)(sequence_number >> 8);
    status[2] = 1u; /* Motor state: 1 = running (simulated) */
    status[3] = 0u;
    status[4] = (uint8_t)(current_centi_a & 0xFFu);
    status[5] = (uint8_t)(current_centi_a >> 8);
    status[6] = (uint8_t)(torque_centi_nm & 0xFFu);
    status[7] = (uint8_t)(torque_centi_nm >> 8);

    thermal[0] = (uint8_t)(motor_temp_centi & 0xFFu);
    thermal[1] = (uint8_t)(motor_temp_centi >> 8);
    thermal[2] = 0u; /* reserved */
    thermal[3] = 0u;

    speed[0] = (uint8_t)(rpm & 0xFFu);
    speed[1] = (uint8_t)(rpm >> 8);
    speed[2] = (uint8_t)(velocity_centi_kmh & 0xFFu);
    speed[3] = (uint8_t)(velocity_centi_kmh >> 8);
    speed[4] = (uint8_t)(sequence_number & 0xFFu);
    speed[5] = (uint8_t)(sequence_number >> 8);

    (void)SendFrame(CAN_ID_MOTOR_STATUS, status, 8u);
    (void)SendFrame(CAN_ID_MOTOR_THERMAL, thermal, 4u);
    (void)SendFrame(CAN_ID_MOTOR_SPEED, speed, 6u);

    ++sequence_number;
}

void main(void)
{
    Clock_Init16MHz();
    if (CAN_LegacyInit() == 0u) { while (1) { } }
    sequence_number = 0u;

    while (1)
    {
        PublishMotorTelemetry();
        __delay_ms(NODE1_PERIOD_MS);
    }
}
