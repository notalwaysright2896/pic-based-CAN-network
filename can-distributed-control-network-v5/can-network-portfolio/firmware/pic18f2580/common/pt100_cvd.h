#ifndef PT100_CVD_H
#define PT100_CVD_H
#include <stdint.h>
/* Signed centi-degrees C, -200.00..+327.67 C due to int16 wire format. */
uint8_t PT100_ResistanceToCentiC(float resistance_ohm, int16_t *centi_c);
#endif
