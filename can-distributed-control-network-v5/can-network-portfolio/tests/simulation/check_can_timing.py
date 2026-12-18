#!/usr/bin/env python3
FOSC = 16_000_000
BRP = 3
SYNC = 1
PROP = 5
PS1 = 8
PS2 = 6
TQ_SECONDS = 2 * (BRP + 1) / FOSC
TOTAL_TQ = SYNC + PROP + PS1 + PS2
BITRATE = 1 / (TQ_SECONDS * TOTAL_TQ)
SAMPLE_POINT = (SYNC + PROP + PS1) / TOTAL_TQ
assert abs(BITRATE - 100_000) < 1
assert abs(SAMPLE_POINT - 0.70) < 1e-9
print(f"FOSC={FOSC/1e6:.1f} MHz, TQ={TQ_SECONDS*1e6:.2f} us, total={TOTAL_TQ} TQ")
print(f"Nominal bitrate={BITRATE/1000:.1f} kbit/s, sample point={SAMPLE_POINT*100:.1f}%")
print("PASS: configured nominal CAN bit timing arithmetic")
