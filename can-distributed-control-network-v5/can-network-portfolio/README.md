# CAN-Based Distributed Control Network

**Embedded C | PIC18F2580 | ECAN | CAN 2.0A | UART | Arduino**

A distributed embedded control project developed as an academic engineering project in 2019 and subsequently organized and extended as a technical portfolio. The system uses PIC18F2580 nodes, the integrated ECAN controller, an external CAN physical-layer transceiver, and an Arduino-based serial monitoring path.

## System overview

The network is organized as multiple dedicated nodes sharing a CAN bus:

| Node | Function | Implementation |
|---|---|---|
| NODE1 | Motor node | Historical PIC18F2580 firmware source (2019) |
| NODE2 | PT100 temperature transmitter | PT100 measurement and CAN application implementation |
| NODE3 | Fan controller | Temperature-based control with hysteresis |
| NODE4 | Automatic lighting | Historical PIC18F2580 firmware source (2019) |
| Monitor node | CAN-to-UART gateway | CAN frame monitoring and serial forwarding |
| Arduino bridge | PC monitoring interface | Serial data forwarding |

The 2019 source listings for NODE1 and NODE4 are retained in `archive/original_sources`. The repository also contains the associated node-level application implementations and supporting modules used to present a complete, understandable system architecture. Where the original circuit details or source listings are unavailable, the implementation assumptions are documented rather than presented as measured historical facts.

## Main technical elements

- PIC18F2580 integrated ECAN peripheral in legacy mode.
- Standard 11-bit CAN identifiers and application payload handling.
- Mode 0 RXB0 acceptance of valid standard-ID frames, with application-level ID/DLC validation.
- Distributed node architecture for motor, temperature, fan and lighting functions.
- PT100 resistance-to-temperature conversion using IEC 60751 Callendar–Van Dusen coefficients.
- Temperature-based fan control with hysteresis.
- UART link between the CAN monitor node and Arduino bridge.
- PC-side serial monitoring path.

## Repository layout

```text
.
├── firmware/
│   ├── pic18f2580/
│   │   ├── node1_motor/main.c
│   │   ├── node2_temperature/main.c
│   │   ├── node3_fan/main.c
│   │   ├── node4_lighting/main.c
│   │   ├── monitor_node/main.c
│   │   └── common/
│   └── arduino_bridge/
├── docs/
├── hardware/
├── tests/
└── archive/
    ├── original_sources/
    └── thesis_figures/
```

## Hardware platform

- MCU: Microchip PIC18F2580 (integrated ECAN controller).
- CAN transceiver: Microchip MCP2562 high-speed CAN transceiver (selected interface component).
- CAN physical bus: CANH/CANL twisted pair, with 120 Ω termination at the two physical ends.
- Temperature input: PT100 RTD with an external excitation and analog signal-conditioning circuit before the PIC ADC.
- Host interface: Arduino board with suitable serial interfaces.

The MCP2562 is a physical-layer transceiver; it does not replace the PIC's ECAN controller. Its TxD/RxD pins connect to the PIC's CANTX/CANRX signals. See `hardware/system_requirements.md` for power, standby, termination and wiring notes. The MCP2562 is a selected compatible design component; the recovered 2019 material does not identify the exact transceiver fitted to the original hardware.

## Clock and CAN timing

The 16 MHz clock is used as the current firmware configuration assumption. The historical source contains oscillator setup details that should be verified against the actual configuration bits and measured clock. CAN bit timing must be recalculated from the confirmed oscillator frequency and checked with a CAN analyzer; do not assume the thesis bitrate and the legacy BRG values agree.

## Tests and validation

Run the portable protocol unit tests with:

```sh
make test
```

These tests cover the portable protocol decoder only. They do not constitute a successful XC8 build or hardware validation of ECAN, the PT100 analog front end, UART framing or actuator drivers. See `docs/validation_and_known_issues.md` before bench use.

## Historical project dates

The original source comments and correspondence identify 2019 dates for the recovered NODE1 and NODE4 firmware. Those dates are preserved in the archived source listings. Later portfolio documentation and engineering additions are not backdated.

## Author

Antonio Estupiñán — Embedded Systems / Firmware Engineering portfolio project.


## CAN communication verification

The PT100 telemetry route uses standard CAN ID `0x321` and a two-byte signed
temperature value in centi-degrees Celsius. NODE3 validates both identifier
and DLC before applying 30/28 C fan hysteresis. The shared ECAN configuration
sets nominal 100 kbit/s timing for an assumed 16 MHz oscillator.

Run `make test` and `make simulate` to execute host-side checks. The simulation
report is in `docs/simulation_results.md`. These checks validate application
software behavior, not physical CAN signaling or PIC hardware.


## Portfolio extension — periodic motor telemetry

The active NODE1 firmware now publishes three synthetic telemetry frames
every 100 ms: motor status/current/torque (`0x300`), motor temperature
(`0x301`), and RPM/vehicle speed (`0x302`). These values are explicitly
simulated test data, not physical measurements. NODE2 publishes PT100
temperature on `0x321`; NODE3 applies fan hysteresis. NODE4 uses `0x304`
for two-byte LED/lighting commands (`FF FF` ON, `AA AA` OFF).

The monitor gateway now forwards complete CAN payloads using a framed UART
record with sync byte, identifier, DLC, payload, and XOR checksum.

See `docs/node1_motor_telemetry.md`, `docs/hardware_validation_note.md`,
and `docs/simulation_results.md`.


## Gateway and reference wiring

The monitor gateway is implemented in both halves:
- PIC18F2580 ECAN-to-UART firmware: `firmware/pic18f2580/monitor_node/main.c`
- Arduino Mega 2560 UART parser/USB console: `firmware/arduino_bridge/arduino_bridge.ino`
- PC serial terminal helper: `tools/serial_monitor.py`

The PT100 front end uses a MAX31865 RTD converter rather than a guessed
discrete analog amplifier. The hardware reference drawing is
`hardware/can_network_reference_schematic.svg`. Use a MAX31865 breakout with
5-V-compatible SPI level shifting, or add external level translators.
