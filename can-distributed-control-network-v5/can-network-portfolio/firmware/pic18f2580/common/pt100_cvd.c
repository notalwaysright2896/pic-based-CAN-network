#include "pt100_cvd.h"
#include <math.h>

uint8_t PT100_ResistanceToCentiC(float resistance,int16_t *centi_c)
{
    const float R0=100.0f;
    const float A=0.0039083f, B=-0.0000005775f, C=-0.000000000004183f;
    float t,f,df;
    uint8_t i;
    if(centi_c==0 || resistance<18.5f || resistance>221.2f) return 0u;
    if(resistance>=R0) {
        float disc=A*A-4.0f*B*(1.0f-resistance/R0);
        if(disc<0.0f) return 0u;
        t=(-A+sqrtf(disc))/(2.0f*B);
    } else {
        t=-50.0f;
        for(i=0u;i<12u;i++) {
            f=1.0f+A*t+B*t*t+C*(t-100.0f)*t*t*t-resistance/R0;
            df=A+2.0f*B*t+C*(4.0f*t*t*t-300.0f*t*t);
            if(df==0.0f) return 0u;
            t-=f/df;
        }
    }
    if(t < -200.0f || t > 327.67f) return 0u;
    *centi_c=(int16_t)(t*100.0f+(t>=0.0f?0.5f:-0.5f));
    return 1u;
}
