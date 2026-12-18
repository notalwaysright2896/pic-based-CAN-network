# Application protocol

## CAN frame format

The recovered application uses standard CAN identifiers (11-bit) and a two-byte payload for simple commands.

| Field | Value / meaning |
|---|---|
| Frame format | Standard (11-bit identifier) |
| DLC | 2 bytes |
| Payload byte 0 | Command pattern |
| Payload byte 1 | Repeated command pattern |

## Commands

| Payload | Meaning |
|---|---|
| `FF FF` | ON |
| `AA AA` | OFF |
| Any other value | Invalid / unsupported command |

The patterns are documented in the thesis and recovered firmware. The protocol does not contain a sequence number, checksum at the application layer, source authentication, or explicit acknowledgement at the application layer. CAN itself provides frame-level error detection and ACK signalling.

## Identifier allocation

The thesis describes several node identifiers in the `0x1F4`–`0x1F9` range. The recovered NODE1 and NODE4 source files configure their transmit identifier through individual SID register bits, and the two versions differ in one low identifier bit. Do not rely on comments alone for the final numeric ID: verify the SIDH/SIDL register mapping against the PIC18F2580 datasheet and confirm on a CAN analyzer before assigning IDs in a new implementation.

## UART monitor transport

The historical thesis describes a compact three-byte transfer. The improved
gateway implementation uses a framed transport instead:
`A5 | ID_LO | ID_HI | DLC | DATA[0..DLC-1] | XOR_CHECKSUM`.
The PIC monitor forwards the complete CAN payload. The Arduino validates the
sync byte, DLC and checksum before printing the frame. See
`gateway_implementation.md`.


## PT100 telemetry extension

The PT100 telemetry path uses standard identifier `0x321`, DLC 2, signed
16-bit temperature in centi-degrees Celsius, little-endian. NODE3 accepts only
identifier `0x321` with DLC 2. This identifier is allocated for this portfolio
implementation and is intentionally separate from the legacy identifiers.


## Current portfolio CAN identifier allocation

| CAN ID | Publisher | Meaning | DLC |
|---|---|---|---:|
| `0x300` | NODE1 | Motor status, current, torque, sequence | 8 |
| `0x301` | NODE1 | Motor temperature | 4 |
| `0x302` | NODE1 | RPM, vehicle speed, sequence | 6 |
| `0x304` | Controller/test source | NODE4 lighting command (`FF FF` / `AA AA`) | 2 |
| `0x321` | NODE2 | PT100 temperature, signed centi-degrees C | 2 |

This is the identifier map for the improved portfolio implementation. It is
not claimed to be the original 2019 network ID map.
