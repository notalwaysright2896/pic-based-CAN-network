# Reference bill of materials

| Qty | Item | Purpose / selection note |
|---:|---|---|
| 5 | PIC18F2580 | Four application nodes plus monitor gateway |
| 5 | MCP2562 (DIP-8/SOIC-8 as appropriate) | One CAN transceiver per PIC |
| 5 | 100 nF ceramic | Local VDD/VSS decoupling at each MCP2562 |
| 5 | 100 nF ceramic | Local PIC supply decoupling; follow PIC layout guidance |
| 2 | 120 Ω, 1%, 0.25 W | CAN bus end termination only |
| 1 | MAX31865 PT100 breakout, 430 Ω RREF | PT100 measurement; choose board with 5-V-compatible SPI or external level shifters |
| 1 | 3-wire PT100, Class A preferred | Temperature sensor |
| 1 | Arduino Mega 2560 | UART gateway display / USB bridge |
| 1 | 5 V regulated supply | PIC and MCP2562 logic supply; size for all nodes |
| 1 | Logic-level N-MOSFET + 100 Ω gate resistor + 100 kΩ pulldown | Fan low-side switch; select for actual fan current |
| 1 | Flyback diode | Across inductive DC fan/load, rated for load current |
| 2 | LED + 1 kΩ resistor | NODE4 output indicators |
| 1 | Twisted-pair CAN cable | CANH/CANL trunk |
| 1 | CAN TVS protection array | Select for expected bus voltage/transient environment |

This is a conceptual BOM. The exact PIC package, MCP2562 package, MAX31865
breakout, power budget, connector and protection parts must be selected for
the actual mechanical and electrical environment. Do not populate more than
two 120 Ω terminators.
