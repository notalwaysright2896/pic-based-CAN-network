/*
 * NODE3 — fan controller
 * Receives signed centi-degrees C from NODE2 and applies hysteresis.
 * Hardware assumptions: active-high fan-driver enable on RC2.
 */
#include <xc.h>
#include <stdint.h>
#include "../common/can_legacy.h"

#define _XTAL_FREQ 16000000UL
#define CAN_ID_NODE2 0x321u /* Must match NODE2 PT100 telemetry ID. */
#define FAN_ENABLE_TRIS TRISCbits.TRISC2
#define FAN_ENABLE_LAT LATCbits.LATC2
#define FAN_ON_CENTIC  3000 /* 30.00 C */
#define FAN_OFF_CENTIC 2800 /* 28.00 C */

static void FanHardwareInit(void)
{
    FAN_ENABLE_TRIS = 0u;
    FAN_ENABLE_LAT = 0u;
}

static int16_t DecodeTemperatureCentiC(const can_frame_t *frame)
{
    uint16_t raw = (uint16_t)frame->data[0] |
                   ((uint16_t)frame->data[1] << 8);
    return (int16_t)raw;
}

/* Match the original PIC18F2580 clock setup: internal 4 MHz oscillator + PLL x4. */
static void Clock_Init16MHz(void)
{
    OSCCONbits.IDLEN = 0u;
    OSCCONbits.IRCF0 = 0u;
    OSCCONbits.IRCF1 = 1u;
    OSCCONbits.IRCF2 = 1u; /* 4 MHz INTOSC */
    OSCCONbits.SCS0 = 0u;
    OSCCONbits.SCS1 = 1u;  /* Internal oscillator block */
    OSCTUNEbits.PLLEN = 1u; /* 4x PLL -> nominal 16 MHz */
    while (OSCCONbits.IOFS == 0u) { }
}

void main(void)
{
    can_frame_t rx;
    int16_t temperature_centi_c;
    uint8_t fan_enabled = 0u;
    Clock_Init16MHz();
    FanHardwareInit();
    if (CAN_LegacyInit() == 0u) { while (1) { } }
    while (1)
    {
        if ((CAN_ReceiveRXB0(&rx) != 0u) &&
            (rx.id == CAN_ID_NODE2) && (rx.dlc == 2u))
        {
            temperature_centi_c = DecodeTemperatureCentiC(&rx);
            if ((temperature_centi_c >= FAN_ON_CENTIC) && !fan_enabled)
            {
                FAN_ENABLE_LAT = 1u;
                fan_enabled = 1u;
            }
            else if ((temperature_centi_c <= FAN_OFF_CENTIC) && fan_enabled)
            {
                FAN_ENABLE_LAT = 0u;
                fan_enabled = 0u;
            }
        }
    }
}
