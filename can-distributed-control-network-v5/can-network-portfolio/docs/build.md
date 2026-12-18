# Build and recovery notes

## Legacy PIC firmware

The recovered source targets the PIC18F2580 and was originally written for the Microchip XC8 toolchain.

1. Install MPLAB X IDE and a compatible XC8 compiler.
2. Create a standalone PIC18F2580 project.
3. Add either `firmware/pic18f2580/node1_motor/main.c` **or** `firmware/pic18f2580/node4_lighting/main.c`.
4. Do not add both files to the same build: each defines `main()`.
5. Configure the correct oscillator and device configuration bits for the target board.
6. Review compiler diagnostics and device-header register names.
7. Validate CAN bit timing and receive filters on a bench network before connecting actuators.

The historical sources include their configuration pragmas and peripheral setup inline. The common portable protocol module is not yet integrated into those legacy mains.

## Arduino bridge

Open `firmware/arduino_bridge/arduino_bridge.ino` in Arduino IDE and select the board that matches the actual hardware. The sketch implements the serial forwarding path; verify its framing against the monitor-node UART output before integration.

## Why no project file is included

The exact MPLAB X project metadata, compiler version, board configuration and all original source dependencies were not present in the recovered material. A hand-generated `.X` project could imply a level of validation that has not happened yet.
