#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "pt100_cvd.h"
int main(void)
{
    int16_t t=0;
    assert(PT100_ResistanceToCentiC(100.0f,&t) && t==0);
    assert(PT100_ResistanceToCentiC(138.5055f,&t) && (t>=9990 && t<=10010));
    assert(PT100_ResistanceToCentiC(80.3063f,&t) && (t<=-4990 && t>=-5010));
    assert(PT100_ResistanceToCentiC(175.8560f,&t) && (t>=19990 && t<=20010));
    assert(!PT100_ResistanceToCentiC(0.0f,&t));
    puts("PASS: PT100 CVD conversion at 0, 100, -50 and 200 C; invalid resistance rejected.");
    return 0;
}
