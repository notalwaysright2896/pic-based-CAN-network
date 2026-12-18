# Hardware design and wiring reference

## Selected parts

- Controller on each node: PIC18F2580, 5 V operation.
- CAN physical layer: MCP2562 high-speed CAN transceiver, one per PIC node.
- Temperature interface: MAX31865 RTD-to-digital converter with 430 Ω reference
  resistor and 3-wire PT100.
- Monitor display: Arduino Mega 2560, using `Serial1` for the gateway and USB
  `Serial` for the PC.
- Fan output: logic-level N-MOSFET low-side driver with gate resistor and
  gate pulldown; select the MOSFET and flyback protection for the actual fan.
- LED indicators: each PIC output drives an LED through a 1 kΩ resistor.

## PIC18F2580 ↔ MCP2562 (each node)

MCP2562 pin functions (confirm package pin numbering against the exact
manufacturer datasheet/footprint):

| MCP2562 signal | Connection |
|---|---|
| TXD | PIC RB2 / CANTX |
| RXD | PIC RB3 / CANRX |
| VDD | regulated +5 V |
| VIO | +5 V logic rail |
| VSS | logic ground |
| STBY | GND for normal mode (or GPIO held low) |
| CANH | CANH trunk |
| CANL | CANL trunk |

Place 100 nF ceramic decoupling directly across VDD/VSS and another local
100 nF across VIO/VSS. Keep transceiver supply return and MCU ground common.
Use a suitable TVS array for the bus environment if this is more than a bench
prototype. Add a 120 Ω resistor across CANH/CANL at the two physical ends of
the trunk only. Do not terminate every node. Use twisted pair and short stubs.

## NODE2 PIC18F2580 ↔ MAX31865

| MAX31865 signal | PIC18F2580 |
|---|---|
| SCLK | RC3 / SCK |
| SDO (MAX output) | RC4 / SDI |
| SDI (MAX input) | RC5 / SDO |
| CS | RA2 |
| VDD | breakout supply as specified; use a 5-V-tolerant/level-shifted SPI module |
| GND | common logic ground |

Use a MAX31865 breakout populated with RREF=430 Ω for a PT100 and with
on-board 5-V-compatible SPI level shifting (or add external level translators).
The MAX31865 IC itself is a low-voltage device; do not connect 5-V PIC SPI
signals directly to a bare 3.3-V MAX31865. Configure the converter for
3-wire RTD and 50 Hz rejection. Connect the three RTD leads to
the board's 3-wire terminals exactly as marked by the breakout manufacturer;
do not infer terminal order from wire color. The converter handles RTD
excitation and ratiometric measurement. The firmware reads the 15-bit RTD
code over SPI, checks the fault register, converts resistance to temperature,
and publishes ID `0x321`.

This replaces the earlier assumed discrete current-source/amplifier/ADC
front end. It is a much more reproducible reference design, but the selected
MAX31865 breakout's RREF value and terminal labeling must be inspected.

## Monitor PIC gateway ↔ Arduino Mega 2560

| PIC monitor gateway | Arduino Mega 2560 |
|---|---|
| RC6 / TX | RX1, digital pin 19 |
| RC7 / RX | TX1, digital pin 18 (optional; unused by current one-way protocol) |
| GND | GND |

Both sides use 9600 baud, 8 data bits, no parity, 1 stop bit. The PIC sends
complete records; the Arduino prints decoded lines through USB Serial at
115200 baud so the textual output does not become a bottleneck.

## NODE3 fan driver (conceptual)

PIC RC2 -> 100 Ω gate resistor -> logic-level N-MOSFET gate.
Gate -> 100 kΩ pulldown -> GND. MOSFET source -> GND. MOSFET drain -> fan
negative. Fan positive -> appropriately rated motor supply. Add a flyback
diode across a brushed DC fan/load (cathode to positive supply, anode to
MOSFET drain), sized for the load. Join logic and power grounds at a planned
point. Do not power the fan from the PIC regulator.

## NODE4 LED outputs

RA0 and RA1 each drive a separate LED in series with 1 kΩ to GND (for active
high outputs). Confirm LED current and PIC pin current limits.

## Power and layout

Use regulated 5 V for PIC and MCP2562 VDD/VIO. MAX31865 supply must follow
the exact module specification. Use local decoupling at every IC. Keep CANH
and CANL as a differential twisted pair, route away from switching motor
currents, and keep stubs short. Provide a common reference conductor or
carefully designed isolated CAN power/ground strategy. Fit termination only
at the two bus ends.

## Safety and verification

This is a theoretically coherent reference design, not a released PCB. Before
power-up, verify exact package pin numbers, module pin labels, oscillator
configuration, current limits, fan-driver ratings, PT100 wiring, connector
polarity, supply sequencing and termination with a meter. Bring up the CAN
network first with low-current bench supplies and no motor/fan load connected.


## Component references

- PIC18F2580 ECAN datasheet: Microchip DS39637D,
  https://www.microchip.com/content/dam/mchp/documents/OTH/ProductDocuments/DataSheets/39637d.pdf
- MCP2562 transceiver datasheet: Microchip DS20005167,
  https://www.microchip.com/content/dam/mchp/documents/OTH/ProductDocuments/DataSheets/20005167C.pdf
- MAX31865 RTD converter datasheet:
  https://www.analog.com/media/en/technical-documentation/data-sheets/MAX31865.pdf
