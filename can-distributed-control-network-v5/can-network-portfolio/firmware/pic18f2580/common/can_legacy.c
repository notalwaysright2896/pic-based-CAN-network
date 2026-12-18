#include "can_legacy.h"

/*
 * PIC18F2580 ECAN helper based on the register setup in the recovered
 * 2019 firmware. The BRG values are preserved as a starting point only.
 * Verify FOSC and 100 kbit/s timing against the exact board before use.
 */

static uint8_t CAN_RequestMode(uint8_t mode)
{
    uint32_t timeout = 100000UL;
    CANCONbits.REQOP0 = (mode & 0x01u);
    CANCONbits.REQOP1 = ((mode >> 1) & 0x01u);
    CANCONbits.REQOP2 = ((mode >> 2) & 0x01u);
    while (((((uint8_t)CANSTATbits.OPMODE0) |
             ((uint8_t)CANSTATbits.OPMODE1 << 1) |
             ((uint8_t)CANSTATbits.OPMODE2 << 2)) != mode) &&
           (timeout > 0UL))
    {
        --timeout;
    }
    return (timeout > 0UL) ? 1u : 0u;
}

uint8_t CAN_LegacyInit(void)
{
    /* Internal oscillator 4 MHz with PLL x4 = 16 MHz, as inferred from
       the original configuration. Every node must use the same FOSC. */
    OSCCONbits.IDLEN = 0u;
    OSCCONbits.IRCF0 = 0u;
    OSCCONbits.IRCF1 = 1u;
    OSCCONbits.IRCF2 = 1u;
    OSCCONbits.SCS0 = 0u;
    OSCCONbits.SCS1 = 1u;
    OSCTUNEbits.PLLEN = 1u;

    /* ECAN pins: RB2/CANTX and RB3/CANRX on PIC18F2580. */
    TRISBbits.TRISB2 = 0u;
    TRISBbits.TRISB3 = 1u;

    if (CAN_RequestMode(0b100u) == 0u)
    {
        return 0u; /* Caller must not assume CAN is initialized. */
    }
    ECANCONbits.MDSEL0 = 0u; /* Mode 0: Legacy ECAN */
    ECANCONbits.MDSEL1 = 0u;

    /* 100 kbit/s at FOSC=16 MHz:
       TQ = 2*(BRP+1)/FOSC = 0.5 us (BRP=3)
       Bit = Sync(1) + Prop(5) + PS1(8) + PS2(6) = 20 TQ = 10 us.
       Sample point = 14/20 = 70%. SJW = 1 TQ.
       Recalculate if the actual oscillator frequency differs. */
    BRGCON1bits.SJW0 = 0u;
    BRGCON1bits.SJW1 = 0u;
    BRGCON1bits.BRP0 = 1u;
    BRGCON1bits.BRP1 = 1u;
    BRGCON1bits.BRP2 = 0u;
    BRGCON1bits.BRP3 = 0u;
    BRGCON1bits.BRP4 = 0u;
    BRGCON1bits.BRP5 = 0u;

    BRGCON2bits.SAM = 0u;
    BRGCON2bits.PRSEG0 = 0u;
    BRGCON2bits.PRSEG1 = 0u;
    BRGCON2bits.PRSEG2 = 1u; /* PropSeg = 5 TQ */
    BRGCON2bits.SEG1PH0 = 1u;
    BRGCON2bits.SEG1PH1 = 1u;
    BRGCON2bits.SEG1PH2 = 1u; /* PS1 = 8 TQ */
    BRGCON2bits.SEG2PHTS = 1u;

    BRGCON3bits.SEG2PH0 = 1u;
    BRGCON3bits.SEG2PH1 = 0u;
    BRGCON3bits.SEG2PH2 = 1u; /* PS2 = 6 TQ */

    /* Mode 0 RXB0 acceptance mode 01: accept all valid standard-ID frames.
       Application code validates IDs and DLC. RXB1 remains unused here. */
    RXB0CONbits.RXM1 = 0u;
    RXB0CONbits.RXM0 = 1u;
    if (CAN_RequestMode(0b000u) == 0u)
    {
        return 0u;
    }
    return 1u;
}

uint8_t CAN_SendStandard(uint16_t id, const uint8_t *data, uint8_t dlc,
                         uint32_t timeout_cycles)
{
    uint8_t i;
    uint8_t sid_low;

    if ((data == 0) || (dlc > 8u) || (id > 0x7FFu))
    {
        return 0u;
    }

    if (TXB0CONbits.TXREQ != 0u)
    {
        return 0u;
    }

    TXB0SIDH = (uint8_t)(id >> 3);
    sid_low = (uint8_t)((id & 0x07u) << 5);
    TXB0SIDL = sid_low; /* EXIDE=0: standard 11-bit frame */
    TXB0DLC = dlc;

    for (i = 0u; i < dlc; ++i)
    {
        switch (i)
        {
            case 0u: TXB0D0 = data[i]; break;
            case 1u: TXB0D1 = data[i]; break;
            case 2u: TXB0D2 = data[i]; break;
            case 3u: TXB0D3 = data[i]; break;
            case 4u: TXB0D4 = data[i]; break;
            case 5u: TXB0D5 = data[i]; break;
            case 6u: TXB0D6 = data[i]; break;
            case 7u: TXB0D7 = data[i]; break;
            default: return 0u;
        }
    }

    TXB0CONbits.TXREQ = 1u;
    while ((TXB0CONbits.TXREQ != 0u) && (timeout_cycles > 0u))
    {
        --timeout_cycles;
    }

    if (TXB0CONbits.TXREQ != 0u)
    {
        TXB0CONbits.TXREQ = 0u; /* request abort after timeout */
        return 0u;
    }
    return 1u;
}

uint8_t CAN_ReceiveRXB0(can_frame_t *frame)
{
    uint8_t i;

    if ((frame == 0) || (RXB0CONbits.RXFUL == 0u))
    {
        return 0u;
    }

    frame->id = (uint16_t)(((uint16_t)RXB0SIDH << 3) |
                           ((RXB0SIDL >> 5) & 0x07u));
    frame->dlc = RXB0DLC & 0x0Fu;
    if (frame->dlc > 8u)
    {
        frame->dlc = 8u;
    }

    for (i = 0u; i < frame->dlc; ++i)
    {
        switch (i)
        {
            case 0u: frame->data[i] = RXB0D0; break;
            case 1u: frame->data[i] = RXB0D1; break;
            case 2u: frame->data[i] = RXB0D2; break;
            case 3u: frame->data[i] = RXB0D3; break;
            case 4u: frame->data[i] = RXB0D4; break;
            case 5u: frame->data[i] = RXB0D5; break;
            case 6u: frame->data[i] = RXB0D6; break;
            case 7u: frame->data[i] = RXB0D7; break;
            default: frame->data[i] = 0u; break;
        }
    }

    RXB0CONbits.RXFUL = 0u;
    return 1u;
}
