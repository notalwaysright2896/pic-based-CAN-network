# Node firmware overview

## NODE1 — motor telemetry publisher

Publishes three synthetic CAN telemetry frames every 100 ms (10 Hz):
- `0x300`: motor state, current, torque, sequence number.
- `0x301`: motor temperature.
- `0x302`: RPM, vehicle speed, sequence number.

All values are deterministic dummy data for network traffic and gateway
validation. They are not measurements from physical sensors.

## NODE2 — PT100 temperature transmitter

- Samples AN0 with the PIC18F2580 10-bit ADC every 500 ms.
- Analog front-end assumption: 1.000 mA PT100 excitation; amplifier output
  0.500 V at 100.00 ohm and changes by 10 mV/ohm; ADC reference assumed 5.000 V.
- Converts resistance to temperature using IEC 60751 Callendar–Van Dusen equation for positive and negative
  temperatures; supported range is approximately -200..850 °C.
- Sends signed centi-degrees Celsius in a 2-byte little-endian payload on ID
  `0x321`.

The PT100 requires controlled excitation and signal conditioning; do not
connect it directly to AN0. Verify the actual analog front end, ADC reference,
wiring and calibration before connecting hardware.

## NODE3 — fan controller

- Receives NODE2 ID `0x321`, DLC 2.
- Enables the assumed active-high fan driver on RC2 at 30.00 °C and disables
  it at 28.00 °C (2 °C hysteresis).
- Thresholds, output pin and driver polarity are implementation choices.

## NODE4 — lighting / LED indicator

- Receives standard CAN ID `0x304`, DLC 2.
- `FF FF` sets RA0 high and RA1 low; `AA AA` sets RA0 low and RA1 high.
- Outputs are intended for LED/logic-level indicators.

## Monitor node and Arduino bridge

- Monitor receives CAN through RXB0 and forwards complete payloads over UART.
- UART record: `A5 | ID_LO | ID_HI | DLC | DATA[0..DLC-1] | XOR_CHECKSUM`.
- UART configured at approximately 9615 baud for FOSC=16 MHz.
- Arduino parser handles complete payloads, validates DLC/checksum and times
  out partial records.
- `Serial1` requires an Arduino board with a hardware UART, e.g. Mega 2560.

## Clock and CAN timing

All active PIC nodes use 4 MHz internal oscillator with PLL x4 (assumed
FOSC=16 MHz). ECAN timing is configured for 100 kbit/s:
BRP=3, PropSeg=5 TQ, PS1=8 TQ, PS2=6 TQ, total 20 TQ, sample point 70%.
Verify the actual oscillator and bitrate on hardware.
