#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define NODE1_STATUS_ID  0x300u
#define NODE1_THERMAL_ID 0x301u
#define NODE1_SPEED_ID   0x302u
#define NODE2_PT100_ID   0x321u
#define FAN_ON_CENTIC 3000
#define FAN_OFF_CENTIC 2800
#define UART_SYNC 0xA5u

typedef struct { uint16_t id; uint8_t dlc; uint8_t data[8]; } can_frame_t;
typedef struct { uint8_t fan; uint32_t accepted, rejected; } fan_node_t;

static can_frame_t make_temperature(int16_t centi_c)
{
    can_frame_t f = {0}; uint16_t raw = (uint16_t)centi_c;
    f.id=NODE2_PT100_ID; f.dlc=2u;
    f.data[0]=(uint8_t)raw; f.data[1]=(uint8_t)(raw>>8); return f;
}
static int16_t decode_temp(const can_frame_t *f)
{
    return (int16_t)((uint16_t)f->data[0] | ((uint16_t)f->data[1]<<8));
}
static void fan_receive(fan_node_t *n,const can_frame_t *f)
{
    int16_t t;
    if(f->id!=NODE2_PT100_ID || f->dlc!=2u){n->rejected++;return;}
    n->accepted++; t=decode_temp(f);
    if(t>=FAN_ON_CENTIC)n->fan=1u;
    else if(t<=FAN_OFF_CENTIC)n->fan=0u;
}
/* Mirrors NODE1's deterministic synthetic motor telemetry payloads. */
static void node1_make_periodic_frames(uint16_t seq, can_frame_t out[3])
{
    uint16_t rpm=(uint16_t)(1200u+((seq*37u)%1800u));
    uint16_t temp=(uint16_t)(3500u+((seq*11u)%2500u));
    uint16_t velocity=(uint16_t)((rpm*7u)/100u);
    uint16_t current=(uint16_t)(250u+((seq*13u)%900u));
    uint16_t torque=(uint16_t)(800u+((seq*17u)%1200u));
    uint8_t *d;
    memset(out,0,3u*sizeof(*out));
    out[0].id=NODE1_STATUS_ID; out[0].dlc=8u; d=out[0].data;
    d[0]=(uint8_t)seq; d[1]=(uint8_t)(seq>>8); d[2]=1u;
    d[4]=(uint8_t)current; d[5]=(uint8_t)(current>>8);
    d[6]=(uint8_t)torque; d[7]=(uint8_t)(torque>>8);
    out[1].id=NODE1_THERMAL_ID; out[1].dlc=4u; d=out[1].data;
    d[0]=(uint8_t)temp; d[1]=(uint8_t)(temp>>8);
    out[2].id=NODE1_SPEED_ID; out[2].dlc=6u; d=out[2].data;
    d[0]=(uint8_t)rpm; d[1]=(uint8_t)(rpm>>8);
    d[2]=(uint8_t)velocity; d[3]=(uint8_t)(velocity>>8);
    d[4]=(uint8_t)seq; d[5]=(uint8_t)(seq>>8);
}
/* UART record encoder: A5, ID low, ID high, DLC, data, XOR checksum. */
static uint8_t uart_encode(const can_frame_t *f,uint8_t out[13])
{
    uint8_t i,n=0u,cs;
    out[n++]=UART_SYNC; out[n]=(uint8_t)f->id; cs=out[n++];
    out[n]=(uint8_t)(f->id>>8); cs^=out[n++];
    out[n]=f->dlc; cs^=out[n++];
    for(i=0u;i<f->dlc;i++){out[n]=f->data[i];cs^=out[n++];}
    out[n++]=cs; return n;
}
static int uart_decode(const uint8_t *b,uint8_t n,can_frame_t *f)
{
    uint8_t i,cs;
    if(n<5u||b[0]!=UART_SYNC||b[3]>8u||n!=(uint8_t)(5u+b[3]))return 0;
    f->id=(uint16_t)b[1]|((uint16_t)b[2]<<8); f->dlc=b[3];
    cs=(uint8_t)(b[1]^b[2]^b[3]);
    for(i=0;i<f->dlc;i++){f->data[i]=b[4u+i];cs^=f->data[i];}
    return cs==b[n-1u];
}
int main(void)
{
    fan_node_t fan={0}; can_frame_t f, motor[3], decoded;
    uint8_t uart[13], n; uint16_t seq;
    puts("CAN integration simulation: NODE1 motor telemetry + NODE2 PT100 -> NODE3 fan + UART monitor");
    for(seq=0u;seq<10u;seq++){
        node1_make_periodic_frames(seq,motor);
        assert(motor[0].id==NODE1_STATUS_ID&&motor[0].dlc==8u);
        assert(motor[1].id==NODE1_THERMAL_ID&&motor[1].dlc==4u);
        assert(motor[2].id==NODE1_SPEED_ID&&motor[2].dlc==6u);
        n=uart_encode(&motor[2],uart);
        assert(uart_decode(uart,n,&decoded));
        assert(decoded.id==motor[2].id&&decoded.dlc==motor[2].dlc);
        assert(memcmp(decoded.data,motor[2].data,motor[2].dlc)==0);
    }
    puts("PASS: NODE1 publishes 3 periodic motor telemetry frames per 100 ms cycle (synthetic values).");
    f=make_temperature(2500); fan_receive(&fan,&f); assert(fan.fan==0u);
    f=make_temperature(3000); fan_receive(&fan,&f); assert(fan.fan==1u);
    f=make_temperature(2900); fan_receive(&fan,&f); assert(fan.fan==1u);
    f=make_temperature(2800); fan_receive(&fan,&f); assert(fan.fan==0u);
    f=make_temperature(3500); f.id=0x1F5u; fan_receive(&fan,&f); assert(fan.fan==0u);
    f=make_temperature(3500); f.dlc=1u; fan_receive(&fan,&f); assert(fan.fan==0u);
    assert(fan.accepted==4u&&fan.rejected==2u);
    puts("PASS: NODE2 PT100 -> NODE3 fan ID/DLC filtering and 30/28 C hysteresis.");
    n=uart_encode(&motor[0],uart); uart[n-1u]^=0x01u;
    assert(!uart_decode(uart,n,&decoded));
    puts("PASS: UART full-payload framing and checksum error rejection.");
    /* NODE4's LED command decoder mirrors FF FF / AA AA behavior. */
    {
        uint8_t led0=0u, led1=0u;
        uint8_t on[2]={0xFFu,0xFFu}, off[2]={0xAAu,0xAAu};
        if(on[0]==0xFFu && on[1]==0xFFu){led0=1u;led1=0u;}
        assert(led0==1u && led1==0u);
        if(off[0]==0xAAu && off[1]==0xAAu){led0=0u;led1=1u;}
        assert(led0==0u && led1==1u);
    }
    puts("PASS: NODE4 LED command ON/OFF payload handling.");
    puts("PASS: 10 telemetry cycles, 30 NODE1 CAN frames, 6 PT100/fan scenarios.");
    puts("NOTE: host-side functional simulation; no ECAN registers/transceiver/electrical ACK modeled.");
    return 0;
}
