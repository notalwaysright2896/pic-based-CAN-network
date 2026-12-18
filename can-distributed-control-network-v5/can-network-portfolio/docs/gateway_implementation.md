# Monitor gateway implementation

## Hardware blocks

1. Monitor PIC18F2580 receives standard CAN frames through its ECAN controller.
2. MCP2562 translates PIC TXD/RXD logic to CANH/CANL.
3. PIC USART TX (RC6) sends framed bytes to Arduino Mega 2560 RX1 (pin 19).
4. Arduino validates and prints decoded CAN frames over USB serial.

## Firmware

- PIC application: `firmware/pic18f2580/monitor_node/main.c`
- Shared ECAN driver: `firmware/pic18f2580/common/can_legacy.c`
- Arduino parser/display: `firmware/arduino_bridge/arduino_bridge.ino`
- PC terminal helper: `tools/serial_monitor.py`

## UART binary frame

`0xA5 | ID_LO | ID_HI[2:0] | DLC | DATA[0..DLC-1] | XOR`

The XOR checksum is the XOR of ID_LO, ID_HI, DLC and every payload byte.
Maximum record length is 13 bytes. The Arduino parser:
- searches for the sync byte;
- validates DLC <= 8;
- waits for the full record without blocking the main loop;
- validates the checksum;
- drops partial records after 100 ms;
- prints only validated frames.

This framing is for a trusted point-to-point UART cable, not a security protocol.
It has no cryptographic authentication.

## Bring-up

1. Build and program the monitor PIC with XC8.
2. Connect MCP2562 and CAN trunk with two end terminators (120 Ω each).
3. Connect PIC RC6 to Mega RX1 pin 19 and connect grounds.
4. Upload the Arduino sketch to a Mega 2560.
5. Open USB serial at 115200 baud.
6. Start the CAN nodes. Expected output resembles:
   `ID=0x300 DLC=8 DATA=...`
7. Check the PIC gateway LED on RA0 toggles for every forwarded CAN frame.

`Serial1` is available on Mega 2560. Do not use an Uno without changing the
serial interface implementation (the Uno has no hardware Serial1).
