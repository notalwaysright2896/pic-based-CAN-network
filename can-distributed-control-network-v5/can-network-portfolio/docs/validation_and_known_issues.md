# Validation status

## Host-side validation completed

- `make test`: portable command decoder tests pass.
- `make simulate`: CAN application simulation, timing arithmetic, NODE1
  periodic telemetry, PT100-to-fan hysteresis, and UART record framing pass.
- Simulation uses host GCC with `-std=c99 -Wall -Wextra -Werror -pedantic`.
- NODE1 produces 3 synthetic frames per 100 ms cycle (30 frames/s).
- UART monitor record now carries the complete CAN payload with sync, DLC,
  and XOR checksum; the Arduino parser rejects malformed length/checksum and
  resets partial records after a timeout.

## Remaining hardware/toolchain validation

1. Build every PIC image with the selected MPLAB X / XC8 release and confirm
   the exact PIC18F2580 SFR/bitfield names against its device header.
2. Confirm FOSC=16 MHz on the actual board. The code selects 4 MHz INTOSC
   with PLL x4; verify on hardware.
3. Verify 100 kbit/s with a CAN analyzer. Configured timing assumes BRP=3,
   PropSeg=5 TQ, PS1=8 TQ, PS2=6 TQ, 20 TQ/bit.
4. Verify MCP2562 supply/VIO, standby pin, CANH/CANL wiring, common ground,
   and 120-ohm termination at both bus ends.
5. Verify the PT100 analog front end, excitation current, ADC reference,
   wiring, and calibration before connecting a sensor.
6. Verify filter acceptance and RXB0 service under simultaneous traffic.
   The bring-up filter intentionally accepts all standard IDs; application
   code performs ID/DLC validation.
7. Test the monitor UART framing on the actual Arduino model. `Serial1`
   requires a board with a hardware UART such as Arduino Mega 2560.
8. Add an RX-overrun/error-counter strategy if bus traffic or interrupt load
   requires it. Current polling implementation is a simple low-rate baseline.
9. Do not connect real motor/actuator power stages until fail-safe behavior,
   electrical isolation, and driver polarity are checked.

## Historical hardware validation

See `hardware_validation_note.md`: the project owner recalls a prior LED-based
hardware check of inter-node reception in the original implementation. The
current host simulations are additional software evidence, not a new physical
CAN test.
