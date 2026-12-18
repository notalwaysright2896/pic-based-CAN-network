/*
 * Monitor gateway firmware — PIC18F2580 ECAN -> UART -> Arduino Mega.
 * UART frame: 0xA5, ID_LO, ID_HI, DLC, DATA[0..DLC-1], XOR checksum.
 * UART: 9600 baud nominal (SPBRG=103 gives ~9615 at FOSC=16 MHz).
 */
#include <xc.h>
#include <stdint.h>
#include "../common/can_legacy.h"

#define _XTAL_FREQ 16000000UL
#define UART_SPBRG_VALUE 103u
#define GATEWAY_LED_TRIS TRISAbits.TRISA0
#define GATEWAY_LED_LAT  LATAbits.LATA0

static void Clock_Init16MHz(void)
{
    OSCCONbits.IDLEN=0u; OSCCONbits.IRCF0=0u;
    OSCCONbits.IRCF1=1u; OSCCONbits.IRCF2=1u;
    OSCCONbits.SCS0=0u; OSCCONbits.SCS1=1u;
    OSCTUNEbits.PLLEN=1u;
    while(OSCCONbits.IOFS==0u) { }
}
static void UART_Init(void)
{
    TRISCbits.TRISC6=0u; TRISCbits.TRISC7=1u;
    BAUDCONbits.BRG16=0u; TXSTAbits.BRGH=1u;
    TXSTAbits.SYNC=0u; TXSTAbits.TX9=0u;
    RCSTAbits.SPEN=1u; TXSTAbits.TXEN=1u; RCSTAbits.CREN=1u;
    SPBRG=UART_SPBRG_VALUE;
}
static void UART_Recover(void)
{
    if(RCSTAbits.OERR) {
        RCSTAbits.CREN=0u;
        RCSTAbits.CREN=1u;
    }
}
static void UART_SendByte(uint8_t value)
{
    while(PIR1bits.TXIF==0u) { }
    TXREG=value;
}
static void UART_SendFrame(const can_frame_t *f)
{
    uint8_t i,lo,hi,checksum;
    if(f==0 || f->id>0x7FFu || f->dlc>8u) return;
    lo=(uint8_t)f->id; hi=(uint8_t)((f->id>>8)&0x07u);
    checksum=(uint8_t)(lo^hi^f->dlc);
    UART_SendByte(0xA5u); UART_SendByte(lo);
    UART_SendByte(hi); UART_SendByte(f->dlc);
    for(i=0u;i<f->dlc;i++) {
        UART_SendByte(f->data[i]); checksum^=f->data[i];
    }
    UART_SendByte(checksum);
    GATEWAY_LED_LAT^=1u;
}
void main(void)
{
    can_frame_t frame;
    Clock_Init16MHz();
    GATEWAY_LED_TRIS=0u; GATEWAY_LED_LAT=0u;
    UART_Init();
    if(CAN_LegacyInit()==0u) {
        while(1) { GATEWAY_LED_LAT=1u; __delay_ms(100); GATEWAY_LED_LAT=0u; __delay_ms(100); }
    }
    while(1) {
        UART_Recover();
        if(CAN_ReceiveRXB0(&frame)) UART_SendFrame(&frame);
    }
}
