# System architecture

## Topology

The network uses one PIC18F2580 per functional node. Each PIC's integrated
ECAN controller connects to the differential CAN bus through a Microchip
MCP2562 high-speed CAN transceiver. A fifth PIC18F2580 acts as the monitor
gateway: it receives CAN frames and forwards complete records over UART to
an Arduino Mega 2560, which prints decoded frames to the PC over USB serial.

```text
NODE1 Motor ─┐
NODE2 PT100 ─┤
NODE3 Fan ───┼── CANH/CANL trunk, 100 kbit/s ── Monitor PIC gateway
NODE4 LEDs ──┘                                      │ UART 9600
                                                   ▼
                                            Arduino Mega 2560
                                                   │ USB
                                                   ▼
                                                PC terminal
```

See `../hardware/can_network_reference_schematic.svg` for the reference
wiring drawing and `../hardware/system_requirements.md` for the connection
table and electrical assumptions.

## Gateway firmware path

`firmware/pic18f2580/monitor_node/main.c` is the actual gateway application.
It initializes the PIC clock, ECAN and UART, polls RXB0, and forwards each
received standard CAN frame as:

`A5 | ID_LO | ID_HI | DLC | DATA[0..DLC-1] | XOR_CHECKSUM`

The Arduino Mega sketch in `firmware/arduino_bridge/arduino_bridge.ino`
implements a non-blocking parser with sync search, DLC validation, checksum
validation and a partial-frame timeout. Valid records are printed as ID, DLC
and all payload bytes.

## Node responsibilities

- NODE1: emits synthetic motor status/current/torque, motor temperature,
  RPM and vehicle speed frames every 100 ms.
- NODE2: reads a 3-wire PT100 through MAX31865 over SPI and publishes
  temperature in centi-degrees C on ID `0x321` every 500 ms.
- NODE3: consumes ID `0x321`, controls the assumed fan driver with
  30/28 °C hysteresis.
- NODE4: consumes ID `0x304` commands and drives two LED/logic outputs.
- Monitor PIC: forwards all accepted CAN frames to the Arduino.

## CAN identifier allocation

| ID | Publisher | Meaning |
|---|---|---|
| 0x300 | NODE1 | Motor state/current/torque/sequence |
| 0x301 | NODE1 | Motor temperature |
| 0x302 | NODE1 | RPM/vehicle speed/sequence |
| 0x304 | Controller/test source | NODE4 lighting command |
| 0x321 | NODE2 | PT100 temperature |

## Design assumptions

This is a coherent reference implementation, not a claim that the original
2019 hardware used these exact components. MCP2562, MAX31865, Arduino Mega
2560, 3-wire PT100 wiring and the output-driver circuits are selected design
choices. Verify the precise package pinouts, component variants, oscillator
frequency, termination, grounding and power design before fabrication.
