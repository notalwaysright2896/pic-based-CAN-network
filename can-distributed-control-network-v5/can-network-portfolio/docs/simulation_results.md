# CAN communication simulation results

## Scope

The host-side C integration simulation exercises:
- NODE1's three periodic synthetic motor telemetry messages.
- NODE2 PT100 payload encoding and NODE3 fan-control hysteresis.
- Identifier and DLC rejection.
- Monitor UART record encoding/decoding with complete payload and checksum.
- NODE4 LED command ON/OFF payload handling.

The simulation does not model CAN electrical signaling, arbitration, ACK slots,
bit stuffing, error confinement, transceiver delays, or PIC ECAN register
behavior. It is not a hardware test.

## Bus timing

Assuming FOSC = 16 MHz:
- BRP = 3; TQ = 2 x (BRP+1)/FOSC = 0.5 us.
- Sync=1, PropSeg=5, PS1=8, PS2=6 TQ.
- Total=20 TQ; bit time=10 us; bitrate=100 kbit/s.
- Sample point=(1+5+8)/20=70%.

The original source selects 4 MHz INTOSC and PLL x4, supporting the 16 MHz
assumption. Verify the actual oscillator on the board.

## Simulation outcomes

- 10 NODE1 telemetry cycles generated 30 valid standard CAN frames.
- NODE2 -> NODE3: 25 °C OFF, 30 °C ON, 29 °C remains ON, 28 °C OFF.
- Wrong identifier and wrong DLC rejected.
- UART full-payload record round-trip passed; checksum corruption rejected.
- NODE4 `FF FF` / `AA AA` LED command behavior passed.
- Timing arithmetic passed.

## Reproduction

Run:
- `make test`
- `make simulate`

Compiler flags: `-std=c99 -Wall -Wextra -Werror -pedantic`.

## Result

All host-side tests pass. XC8 compilation, physical CAN ACK, MCP2562 electrical
operation, and actual board-level reception still require hardware/toolchain
validation.
