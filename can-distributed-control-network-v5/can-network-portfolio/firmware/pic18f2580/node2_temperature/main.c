/*
 * NODE2 — PT100 transmitter using MAX31865 RTD-to-digital converter.
 * Hardware: 3-wire PT100, MAX31865, RREF=430 ohm (PT100 nominal 100 ohm).
 * MAX31865 SPI: PIC18F2580 MSSP pins RC3=SCK, RC4=SDI, RC5=SDO; RA2=CS.
 * CAN: ID 0x321, signed temperature in centi-degrees C, little-endian.
 */
#include <xc.h>
#include <stdint.h>
#include <math.h>
#include "../common/can_legacy.h"
#include "../common/pt100_cvd.h"

#define _XTAL_FREQ 16000000UL
#define CAN_ID_PT100 0x321u
#define MAX31865_CS_TRIS TRISAbits.TRISA2
#define MAX31865_CS_LAT  LATAbits.LATA2
#define MAX31865_RREF_OHM 430.0f
#define PT100_R0_OHM 100.0f

#define MAX31865_CONFIG 0x00u
#define MAX31865_RTD_MSB 0x01u
#define MAX31865_FAULT 0x07u
#define MAX31865_BIAS 0x80u
#define MAX31865_AUTO 0x40u
#define MAX31865_3WIRE 0x10u
#define MAX31865_FAULT_CLEAR 0x02u
#define MAX31865_FILTER_50HZ 0x01u

static void Clock_Init16MHz(void)
{
    OSCCONbits.IDLEN=0u; OSCCONbits.IRCF0=0u;
    OSCCONbits.IRCF1=1u; OSCCONbits.IRCF2=1u;
    OSCCONbits.SCS0=0u; OSCCONbits.SCS1=1u;
    OSCTUNEbits.PLLEN=1u;
    while(OSCCONbits.IOFS==0u) { }
}

static uint8_t SPI_Transfer(uint8_t value)
{
    SSPBUF=value;
    while(SSPSTATbits.BF==0u) { }
    return SSPBUF;
}
static void MAX31865_Select(void) { MAX31865_CS_LAT=0u; }
static void MAX31865_Deselect(void) { MAX31865_CS_LAT=1u; }

static void SPI_Init(void)
{
    MAX31865_CS_TRIS=0u; MAX31865_Deselect();
    TRISCbits.TRISC3=0u; /* SCK */
    TRISCbits.TRISC4=1u; /* SDI */
    TRISCbits.TRISC5=0u; /* SDO */
    SSPSTAT=0x40u;       /* CKE=1, sample at end */
    SSPCON1=0x21u;       /* SPI master, FOSC/16, CKP=0, enable */
}
static void MAX31865_Write(uint8_t reg,uint8_t value)
{
    MAX31865_Select();
    (void)SPI_Transfer((uint8_t)(reg|0x80u));
    (void)SPI_Transfer(value);
    MAX31865_Deselect();
}
static uint8_t MAX31865_Read(uint8_t reg)
{
    uint8_t value;
    MAX31865_Select();
    (void)SPI_Transfer((uint8_t)(reg&0x7Fu));
    value=SPI_Transfer(0xFFu);
    MAX31865_Deselect();
    return value;
}
static uint16_t MAX31865_ReadRTD(void)
{
    uint16_t raw;
    MAX31865_Select();
    (void)SPI_Transfer(MAX31865_RTD_MSB);
    raw=(uint16_t)SPI_Transfer(0xFFu)<<8;
    raw|=SPI_Transfer(0xFFu);
    MAX31865_Deselect();
    return (uint16_t)(raw>>1); /* remove fault bit */
}
static void MAX31865_Init(void)
{
    /* 3-wire, bias on, auto conversion, clear faults, 50 Hz rejection. */
    MAX31865_Write(MAX31865_CONFIG,
        MAX31865_BIAS|MAX31865_AUTO|MAX31865_3WIRE|
        MAX31865_FAULT_CLEAR|MAX31865_FILTER_50HZ);
    __delay_ms(10);
}
static uint8_t PT100_ReadCentiC(int16_t *temperature)
{
    uint16_t raw;
    float resistance;
    if(temperature==0) return 0u;
    raw=MAX31865_ReadRTD();
    if((MAX31865_Read(MAX31865_FAULT)&0xFFu)!=0u) {
        MAX31865_Write(MAX31865_CONFIG,
            MAX31865_BIAS|MAX31865_AUTO|MAX31865_3WIRE|
            MAX31865_FAULT_CLEAR|MAX31865_FILTER_50HZ);
        return 0u;
    }
    resistance=((float)raw/32768.0f)*MAX31865_RREF_OHM;
    return PT100_ResistanceToCentiC(resistance,temperature);
}
static void PublishTemperature(int16_t centi_c)
{
    uint16_t raw=(uint16_t)centi_c;
    uint8_t d[2]={(uint8_t)raw,(uint8_t)(raw>>8)};
    (void)CAN_SendStandard(CAN_ID_PT100,d,2u,50000UL);
}
void main(void)
{
    int16_t temperature;
    Clock_Init16MHz(); SPI_Init(); MAX31865_Init();
    if(CAN_LegacyInit()==0u) while(1) { }
    while(1) {
        if(PT100_ReadCentiC(&temperature)) PublishTemperature(temperature);
        __delay_ms(500);
    }
}
