/*
 * NODE4 — Automatic lighting / LED indicator node
 * Standard CAN command: ID 0x304, DLC 2.
 * FF FF = outputs ON; AA AA = outputs OFF.
 * The GPIO outputs are intended for LED/logic-level indicators only.
 */
#include <xc.h>
#include <stdint.h>
#include "../common/can_legacy.h"

#define _XTAL_FREQ 16000000UL
#define CAN_ID_LIGHTING_COMMAND 0x304u

static void Lighting_Init(void)
{
    TRISAbits.TRISA0 = 0u;
    TRISAbits.TRISA1 = 0u;
    LATAbits.LATA0 = 0u;
    LATAbits.LATA1 = 0u;
}

void main(void)
{
    can_frame_t rx;
    Lighting_Init();
    if (CAN_LegacyInit() == 0u) { while (1) { } }

    while (1)
    {
        if (CAN_ReceiveRXB0(&rx) != 0u)
        {
            if ((rx.id == CAN_ID_LIGHTING_COMMAND) && (rx.dlc == 2u))
            {
                if ((rx.data[0] == 0xFFu) && (rx.data[1] == 0xFFu))
                {
                    LATAbits.LATA0 = 1u;
                    LATAbits.LATA1 = 0u;
                }
                else if ((rx.data[0] == 0xAAu) && (rx.data[1] == 0xAAu))
                {
                    LATAbits.LATA0 = 0u;
                    LATAbits.LATA1 = 1u;
                }
            }
        }
    }
}
