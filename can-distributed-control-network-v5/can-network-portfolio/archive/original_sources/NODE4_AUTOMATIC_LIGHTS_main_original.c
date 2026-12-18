/* File:   main.c

* Author: anton

* This code belongs to and only to NODE4 (Automatic Lights)

* This NODE will accept messages from NODE2 (TEMP SENSOR) and Send RPM values to FAN(Node 3)

* Created on May 30, 2019, 11:21 PM

*/

 

// CONFIG1H

#pragma config OSC = IRCIO67    // Oscillator Selection bits (Internal oscillator block, port function on RA6 and RA7)

#pragma config FCMEN = OFF      // Fail-Safe Clock Monitor Enable bit (Fail-Safe Clock Monitor disabled)

#pragma config IESO = OFF       // Internal/External Oscillator Switchover bit (Oscillator Switchover mode disabled)

 

// CONFIG2L

#pragma config PWRT = OFF       // Power-up Timer Enable bit (PWRT disabled)

#pragma config BOREN = BOHW     // Brown-out Reset Enable bits (Brown-out Reset enabled in hardware only (SBOREN is disabled))

#pragma config BORV = 3         // Brown-out Reset Voltage bits (VBOR set to 2.1V)

 

// CONFIG2H

#pragma config WDT = OFF        // Watchdog Timer Enable bit (WDT disabled (control is placed on the SWDTEN bit))

#pragma config WDTPS = 32768    // Watchdog Timer Postscale Select bits (1:32768)

 

// CONFIG3H

#pragma config PBADEN = OFF     // PORTB A/D Enable bit (PORTB<4:0> pins are configured as digital I/O on Reset)

#pragma config LPT1OSC = OFF    // Low-Power Timer 1 Oscillator Enable bit (Timer1 configured for higher power operation)

#pragma config MCLRE = OFF      // MCLR Pin Enable bit (RE3 input pin enabled; MCLR disabled)

 

// CONFIG4L

#pragma config STVREN = ON      // Stack Full/Underflow Reset Enable bit (Stack full/underflow will cause Reset)

#pragma config LVP = OFF        // Single-Supply ICSP Enable bit (Single-Supply ICSP disabled)

#pragma config BBSIZ = 1024     // Boot Block Size Select bit (1K words (2K bytes) boot block)

#pragma config XINST = OFF      // Extended Instruction Set Enable bit (Instruction set extension and Indexed Addressing mode disabled (Legacy mode))

 

// CONFIG5L

#pragma config CP0 = OFF        // Code Protection bit (Block 0 (000800-001FFFh) not code-protected)

#pragma config CP1 = OFF        // Code Protection bit (Block 1 (002000-003FFFh) not code-protected)

#pragma config CP2 = OFF        // Code Protection bit (Block 2 (004000-005FFFh) not code-protected)

#pragma config CP3 = OFF        // Code Protection bit (Block 3 (006000-007FFFh) not code-protected)

 

// CONFIG5H

#pragma config CPB = OFF        // Boot Block Code Protection bit (Boot block (000000-0007FFh) not code-protected)

#pragma config CPD = OFF        // Data EEPROM Code Protection bit (Data EEPROM not code-protected)

 

// CONFIG6L

#pragma config WRT0 = OFF       // Write Protection bit (Block 0 (000800-001FFFh) not write-protected)

#pragma config WRT1 = OFF       // Write Protection bit (Block 1 (002000-003FFFh) not write-protected)

#pragma config WRT2 = OFF       // Write Protection bit (Block 2 (004000-005FFFh) not write-protected)

#pragma config WRT3 = OFF       // Write Protection bit (Block 3 (006000-007FFFh) not write-protected)

 

// CONFIG6H

#pragma config WRTC = OFF       // Configuration Register Write Protection bit (Configuration registers (300000-3000FFh) not write-protected)

#pragma config WRTB = OFF       // Boot Block Write Protection bit (Boot block (000000-0007FFh) not write-protected)

#pragma config WRTD = OFF       // Data EEPROM Write Protection bit (Data EEPROM not write-protected)

 

// CONFIG7L

#pragma config EBTR0 = OFF      // Table Read Protection bit (Block 0 (000800-001FFFh) not protected from table reads executed in other blocks)

#pragma config EBTR1 = OFF      // Table Read Protection bit (Block 1 (002000-003FFFh) not protected from table reads executed in other blocks)

#pragma config EBTR2 = OFF      // Table Read Protection bit (Block 2 (004000-005FFFh) not protected from table reads executed in other blocks)

#pragma config EBTR3 = OFF      // Table Read Protection bit (Block 3 (006000-007FFFh) not protected from table reads executed in other blocks)

 

// CONFIG7H

#pragma config EBTRB = OFF      // Boot Block Table Read Protection bit (Boot block (000000-0007FFh) not protected from table reads executed in other blocks)

 

// #pragma config statements should precede project file includes.

// Use project enums instead of #define for ON and OFF.

 

#include <xc.h>

 

#include <math.h>

 

 

 

 

#define _XTAL_FREQ 4000000

//#define __delay_ms(x) _delay((unsigned long)((x)*(_XTAL_FREQ/4000.0)))

short int contador = 0;

char switcher;

 

//unsigned FULL_DATA_BYTE[16];

float last_value;

float current_value;

float data_byte1;

float data_byte2;

int g;

float *w;

signed int SUM;

int b = 0;

int c = 1;

unsigned int ON_DATA_BYTE_1 = 0b11111111;

unsigned int ON_DATA_BYTE_2 = 0b11111111;

unsigned int OFF_DATA_BYTE_1 = 0b10101010;

unsigned int OFF_DATA_BYTE_2 = 0b10101010;

 

 

float final_decimal_value = 0;

 

//unsigned int *EESTRUCT_RXB0_D0[8];

//unsigned int *EESTRUCT_RXB0_D1[8];

//unsigned int *EESTRUCT_RXB1_D0[8];

//unsigned int *EESTRUCT_RXB1_D1[8];

//unsigned int *EESTRUCT_B0_D0[8];

//unsigned int *EESTRUCT_B0_D1[8];

 

 

                                           //this variable is equal to DATA_BYTE_1 + DATA_BYTE_2

 

 

int d;

float Binary_Base_Number = 2.0;

float exponente;

 

 

 

void Buffers_Registers_AND_MCU_SetUp(void);

void Received_Messages_Processing(void);

//void CAN_BIT_FRAME_Transmit(unsigned char *r, unsigned char *s);

void CAN_BIT_FRAME_Transmit(unsigned int *data_byte_1,unsigned int *data_byte_2); //ONLY 4 TESTING

//void ESTRUCTs_assignments(void);

 

 

 

 

void main(void)                    //**MAIN**

{   TRISAbits.TRISA0 = 0; 

    TRISAbits.TRISA1 = 0;

    LATAbits.LATA0 = 0;

    LATAbits.LATA1 = 0;

    TRISBbits.TRISB2 = 0;                             //PIN RA0 WILL BE AN OUTPUT 0=OUTPUT, 1=INPUT (TX)

    TRISBbits.TRISB3 = 1;                             //PIN RA0 WILL BE AN OUTPUT 0=OUTPUT, 1=INPUT (RX)

    CANCONbits.REQOP0 = 0;        //REQUEST CONFIGURATION MODE

    CANCONbits.REQOP1 = 0;        //REQUEST CONFIGURATION MODE

    CANCONbits.REQOP2 = 1;        //REQUEST CONFIGURATION MODE

    while (CANCONbits.REQOP0 != 0 && CANCONbits.REQOP1 != 0 && CANCONbits.REQOP2 != 1)

    {

       

    }

    ECANCONbits.MDSEL0 = 1;      //LEGACY MODE

    ECANCONbits.MDSEL1 = 0;

    BRGCON1bits.SJW0 = 1;

                BRGCON1bits.SJW1 = 1;

                BRGCON1bits.BRP0 = 1;

                BRGCON1bits.BRP1 = 1;

                BRGCON1bits.BRP2 = 0;

                BRGCON1bits.BRP3 = 0;

                BRGCON1bits.BRP4 = 0;

                BRGCON1bits.BRP5 = 0;

                //

    //BRGCON2 = 0xBC;               //SAMPLING BIT = ONCE PER SECOND, SEG2PTHS = FREELY PROGRAMMABLE

                BRGCON2bits.SAM = 0;

                BRGCON2bits.PRSEG0 = 0;

                BRGCON2bits.PRSEG1 = 1;

                BRGCON2bits.PRSEG2 = 0;

                BRGCON2bits.SEG1PH0 = 0;

                BRGCON2bits.SEG1PH1 = 1;

                BRGCON2bits.SEG1PH2 = 0;

                BRGCON2bits.SEG2PHTS = 1;  //FREELY PROGRAMMABKE

                BRGCON3bits.SEG2PH0 = 0;

                BRGCON3bits.SEG2PH1 = 1;

                BRGCON3bits.SEG2PH2 = 0;

         OSCCONbits.IDLEN = 0;

    OSCCONbits.IRCF0 = 0;

    OSCCONbits.IRCF1 = 1;

    OSCCONbits.IRCF2 = 1;

    OSCCONbits.SCS0 = 0;

    OSCCONbits.SCS1 = 1;

                //

                //OSCTUNE = 0x20;               //INSTRC = DISABLED, PLLEN = 1 (PLL X4 ENABLED) BIT5 = 0 (DEFAULT), TUN = 00000 (OSCILLATOR MODULE RUNNING AT CALIBRATED FREQUENCY)

    OSCTUNEbits.PLLEN = 1;

    OSCTUNEbits.TUN0 = 0;

    OSCTUNEbits.TUN1 = 0;

    OSCTUNEbits.TUN2 = 0;

    OSCTUNEbits.TUN3 = 0;

    OSCTUNEbits.TUN4 = 0;

                //CONFIG1H = 0x28;                        //IESO = OFF, FCMEN = ON, FOSC = 1000 (internal osc block ra6 and ra7)

   // TRISB = 0x08;                 //SET RB2 AS CANTX AND RB3 AD CANRX AS INPUT AND OUTPUT

   

               

               

                                    //PIN RA0 WILL BE AN OUTPUT 0=OUTPUT, 1=INPUT

    //LATAbits.LATA0 = 1;                               //DRIVE PIN RA0 TO HIGH (UPON POWERING UP MCU, MOTOR WILL BE ON)

    //RECEIVE BUFFERS CONFIGURATION START MARK *************

    //RXB0 CONFIG INIT

    //PIE3bits.RXB0IE = 0;       //enable this receive buffer interrupt

    RXFCON0bits.RXF0EN = 1;

    MSEL0bits.FIL0_0 = 0;      //Select Acceptance Mask 0 = RXM0SIDL<->RXMOSIDH

    MSEL0bits.FIL0_1 = 0;

    // RXF0SIDH = 0x3E;              //0011 1110 1F4 (NODE3 ID HYGH BYTE)

    RXF0SIDHbits.RXF0SID3 = 0;

    RXF0SIDHbits.RXF0SID4 = 1;

    RXF0SIDHbits.RXF0SID5 = 1;

    RXF0SIDHbits.RXF0SID6 = 1;

    RXF0SIDHbits.RXF0SID7 = 1;

    RXF0SIDHbits.RXF0SID8 = 1;

    RXF0SIDHbits.RXF0SID9 = 0;

    RXF0SIDHbits.RXF0SID10 = 0;

  

    // RXF0SIDL = 0x5;               //0101  1F5 (NODE3 ID LOW BYTE)

    RXF0SIDLbits.RXF0SID0 = 0;

    RXF0SIDLbits.RXF0SID1 = 0;

    RXF0SIDLbits.RXF0SID2 = 1;

    //RXM0SIDH = 0x1;   

    RXM0SIDHbits.RXM0SID3 = 1;

    RXM0SIDHbits.RXM0SID4 = 0;

    RXM0SIDHbits.RXM0SID5 = 1;

    RXM0SIDHbits.RXM0SID6 = 0;

    RXM0SIDHbits.RXM0SID7 = 0;

    RXM0SIDHbits.RXM0SID8 = 0;

    RXM0SIDHbits.RXM0SID9 = 0;

    RXM0SIDHbits.RXM0SID10 = 0;

               

               

    //RXM0SIDL = 0x7;

    RXM0SIDLbits.RXM0SID0 = 1;

    RXM0SIDLbits.RXM0SID1 = 1;

    RXM0SIDLbits.RXM0SID2 = 1;

               

    RXB0CONbits.RXB0M1 = 0;     //receive only valid messages with standard id

    RXF0SIDLbits.EXIDEN = 0;   //filter will only accept ONLY standard ID messages

    //        //RXB0 CONFIG END

    //        //...

    //        //RXB1 CONFIG INIT

    //        //PIE3bits.RXB1IE = 1;

    RXFCON0bits.RXF1EN = 1;

    MSEL0bits.FIL0_0 = 1;      //Select Acceptance Mask 0 = RXM0SIDL<->RXMOSIDH

    MSEL0bits.FIL0_1 = 1;

    //RXF1SIDH = 0x3E;              //0011 1110 1F5 (NODE2 ID HYGH BYTE)

    RXF1SIDHbits.RXF1SID3 = 0; 

    RXF1SIDHbits.RXF1SID4 = 1;

    RXF1SIDHbits.RXF1SID5 = 1;

    RXF1SIDHbits.RXF1SID6 = 1;

    RXF1SIDHbits.RXF1SID7 = 1;

    RXF1SIDHbits.RXF1SID8 = 1;

    RXF1SIDHbits.RXF1SID9 = 0;

    RXF1SIDHbits.RXF1SID10 = 0;

    //RXF1SIDL = 0x5;               //0101  1F5 (NODE2 ID LOW BYTE)

    RXF1SIDLbits.RXF1SID0 = 0;

    RXF1SIDLbits.RXF1SID1 = 0;

    RXF1SIDLbits.RXF1SID2 = 1;

    //RXM1SIDH = 0x1;

    RXM1SIDHbits.RXM1SID3 = 1;

    RXM1SIDHbits.RXM1SID4 = 0;

    RXM1SIDHbits.RXM1SID5 = 0;

    RXM1SIDHbits.RXM1SID6 = 0;

    RXM1SIDHbits.RXM1SID7 = 0;

    RXM1SIDHbits.RXM1SID8 = 0;

    RXM1SIDHbits.RXM1SID9 = 0;

    RXM1SIDHbits.RXM1SID10 = 0;             

    //RXM1SIDL = 0x7;

    RXM1SIDLbits.RXM1SID0 = 1;

    RXM1SIDLbits.RXM1SID1 = 1;

    RXM1SIDLbits.RXM1SID2 = 1;

    //        //

    RXB1CONbits.RXB1M1 = 0;     //receive only valid messages with standard id

    RXF1SIDLbits.EXIDEN = 0;   //filter will only accept ONLY standard ID messages

    //RXB1 CONFIG END

    //        //...

    // B0 BUFFER CONFIG INIT

    //BIE0.B0IE = 1;                     //enable receive buffer b0 interrupt

    RXFCON0bits.RXF7EN = 1;     //RXF7 IS ENABLED (RECEIVER FILTER)

    //RXFBCON3 = 0x2;               //0010 FILTER 7 IS ASSOCIATED WITH B0

    RXFBCON3bits.F7BP_0 = 0;

    RXFBCON3bits.F7BP_1 = 1;   //FILTER 7 IS ASSOCIATED WITH B0

    RXFBCON3bits.F7BP_2 = 0;

    RXFBCON3bits.F7BP_3 = 0;

    //        //

    BSEL0bits.B0TXEN = 0;      //buffer is configured in Receive Mode ((CHECK LIBRARY DECLARATION))

    MSEL1bits.FIL7_0 = 0;      //USE RXM0 AS MASK FOR THIS FILTER

    MSEL1bits.FIL7_1 = 0;     //USE RXM0 AS MASK FOR THIS FILTER

    B0CONbits.RXM1 = 0;       //Accept messages as per Filters and Masks

    //RXF7SIDH = 0x3E;                                       //0011 1110 1F4 (NODE2 ID HYGH BYTE)

    RXF7SIDHbits.RXF7SID3 = 0;

    RXF7SIDHbits.RXF7SID4 = 1;

    RXF7SIDHbits.RXF7SID6 = 1;

    RXF7SIDHbits.RXF7SID5 = 1;

    RXF7SIDHbits.RXF7SID6 = 1;

    RXF7SIDHbits.RXF7SID7 = 1;

    RXF7SIDHbits.RXF7SID8 = 1;

    RXF7SIDHbits.RXF7SID9 = 0;

    RXF7SIDHbits.RXF7SID10 = 0;

    //RXF7SIDL = 0x5;               //0101  1F4 (NODE2 ID LOW BYTE)

    RXF7SIDLbits.RXF7SID0 = 0;

    RXF7SIDLbits.RXF7SID1 = 0;

    RXF7SIDLbits.RXF7SID2 = 1;

               

    //BO BUFFER CONFIG END

    //RECEIVE BUFFERS CONFIGURATION END MARK***********

                                  //REQUEST CONFIG MODE

    //OSCCON = 0x6A;                //IDLEN = 0, IRCF = 110 (4 MHZ) OSTS = 1 (WAIT 1024 CYCLES FOR STABLE OSCILLATIONS) IOFS = 0 (INITIALIZE OSCILLATOR STATUS IN NOT STABLE MODE), SCS = 10 (EMPLOYING INTERNAL OSCILLATOR BLOCK)

  CANCONbits.REQOP0 = 0;        //REQUEST NORMAL MODE

    CANCONbits.REQOP1 = 0;        //REQUEST NORMAL MODE

    CANCONbits.REQOP2 = 0;        //REQUEST NORMAL MODE

   

    while (CANSTATbits.OPMODE0 == 0 && CANSTATbits.OPMODE1 == 0 && CANSTATbits.OPMODE2 == 1)

    {

      

    }

  

    while(1)

    {

    //CAN_BIT_FRAME_Transmit(&ON_DATA_BYTE_1,&ON_DATA_BYTE_2);

   

    if (RXB0CONbits.RXB0FUL || RXB1CONbits.RXB1FUL || B0CONbits.B0RXFUL)

    {

           Received_Messages_Processing();

    }                                         

                while (LATAbits.LA0 == 1)

                {

                                if (RXB0CONbits.RXB0FUL || RXB1CONbits.RXB1FUL || B0CONbits.B0RXFUL)

                                {

                                   Received_Messages_Processing();

                                }

        

                               

        //CAN_BIT_FRAME_Transmit(&OFF_DATA_BYTE_1,&OFF_DATA_BYTE_2);                               

__delay_ms(100);

                }

    }

}

 

void Received_Messages_Processing(void)

{

if (RXB0CONbits.RXB0FUL)

{

    if (RXB0D0 == 0b11111111 && RXB0D1 == 0b11111111)

    {

        LATAbits.LA0 = 1;

        LATAbits.LA1 = 0;

    }

    else if (RXB0D0 == 0b10101010 && RXB0D1 == 0b10101010)

    {

        LATAbits.LA1 = 1;

        LATAbits.LA0 = 0;

    }

    RXB0CONbits.RXB0FUL = 0;

}

   

else if (RXB1CONbits.RXB1FUL)

{

    if (RXB1D0 == 0b11111111 && RXB1D1 == 0b11111111)

    {

        LATAbits.LA0 = 1;

        LATAbits.LA1 = 0;

    }

    else if (RXB1D0 == 0b10101010 && RXB1D1 == 0b10101010)

    {

        LATAbits.LA1 = 1;

        LATAbits.LA0 = 0;

    }

    RXB1CONbits.RXB1FUL = 0;

    }

else if (B0CONbits.B0RXFUL)

    {

        if (B1D0 == 0b11111111 && B1D1 == 0b11111111)

    {

        LATAbits.LA0 = 1;

        LATAbits.LA1 = 0;

    }

    else if (B1D0 == 0b10101010 && B1D1 == 0b10101010)

    {

        LATAbits.LA1 = 1;

        LATAbits.LA0 = 0;

    }

        B0CONbits.B0RXFUL = 0;

    }

   

return;

}

 

 

void CAN_BIT_FRAME_Transmit(unsigned int *data_byte_1,unsigned int *data_byte_2)

{

if (!TXB0REQ)

{

    TXB0SIDLbits.EXIDE = 0;

    TXB0DLCbits.DLC0 = 0;

    TXB0DLCbits.DLC1 = 1;

    TXB0DLCbits.DLC2 = 0;

    TXB0DLCbits.DLC3 = 0;

    TXB0SIDHbits.TXB0SID3 = 0;

    TXB0SIDHbits.TXB0SID4 = 1;

    TXB0SIDHbits.TXB0SID5 = 1;

    TXB0SIDHbits.TXB0SID6 = 1;

    TXB0SIDHbits.TXB0SID7 = 1;

    TXB0SIDHbits.TXB0SID8 = 1;

    TXB0SIDHbits.TXB0SID9 = 0;

    TXB0SIDHbits.TXB0SID10 = 0;

       // TXB0SIDL = 0x4; 

    TXB0SIDLbits.TXB0SID2 = 1;

    TXB0SIDLbits.TXB0SID1 = 1;

    TXB0SIDLbits.TXB0SID0 = 1;        //MESSAGE IDENTIFIER LOW BYTE

    TXB0D0 = *data_byte_1;

    TXB0D1 = *data_byte_2;

    TXB0REQ = 1;                      //SEND MESSAGE TO CAN BUS! (AS LONG AS BUS IS AVAILABLE)

                                while (TXB0REQ != 0)  //WAIT FOR MESSAGE TO BE SUCCESSFULLY SENT AND ACKNOWLEDGED BY OTHER NODES 0 = BUFFER IS EMPTY, 1 = BUFFER IS BUSY

                                {

                                 

                                }

                }

                return; 

}
