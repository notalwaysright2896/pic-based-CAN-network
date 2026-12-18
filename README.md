# CAN-Based Distributed Control Network

**Embedded C · PIC18F2580 · CAN 2.0A · ECAN · UART · Arduino · Embedded Systems**

A distributed embedded control network built around multiple PIC18F2580 microcontrollers communicating over a shared CAN bus.

The project demonstrates modular firmware architecture, CAN communication, sensor data acquisition, distributed control logic, UART-based gateway implementation, and host-side software simulation.

Originally developed as an academic engineering project in 2019, the repository preserves recovered firmware from the original implementation and includes subsequent engineering extensions developed to create a more complete and documented portfolio project.

---

## 1. Project Overview

The system consists of multiple embedded nodes, each responsible for a specific function. The nodes exchange messages through a shared CAN bus, while a dedicated gateway forwards network traffic to a PC for monitoring.

### System Architecture

```text
                    CAN BUS (100 kbit/s)
       ┌─────────────────────────────────────────┐
       │                                         │
 ┌─────▼─────┐ ┌───────────┐ ┌───────────┐ ┌─────▼─────┐
 │  NODE 1   │ │  NODE 2   │ │  NODE 3   │ │  NODE 4   │
 │   Motor   │ │   PT100   │ │    Fan    │ │ Lighting  │
 │           │ │  Sensor   │ │ Controller│ │           │
 └───────────┘ └───────────┘ └───────────┘ └───────────┘
       │             │             │             │
       └─────────────┴─────────────┴─────────────┘
                              │
                       ┌──────▼──────┐
                       │ Monitor PIC │
                       │ CAN Gateway │
                       └──────┬──────┘
                              │ UART
                       ┌──────▼──────┐
                       │ Arduino Mega│
                       └──────┬──────┘
                              │ USB
                       ┌──────▼──────┐
                       │ PC Monitor │
                       └─────────────┘
```

Each node operates independently and communicates using standard 11-bit CAN identifiers.

## 2. Hardware and Software

### Main Hardware

| Component | Purpose |
|---|---|
| PIC18F2580 | Main microcontroller for each network node |
| MCP2562 | CAN physical-layer transceiver |
| MAX31865 | PT100 RTD-to-digital converter |
| PT100 | Temperature measurement |
| Arduino Mega 2560 | UART-to-USB monitoring bridge |
| CAN bus | Communication between distributed nodes |

### Development and Software

- Embedded C
- Microchip PIC18F2580 ECAN peripheral
- CAN 2.0A, standard identifiers
- SPI communication
- UART communication
- Arduino framework
- Python and PySerial
- GCC-based host testing
- Make

---

## 3. Network Nodes

| Node | Function | Main Responsibilities |
|---|---|---|
| NODE1 | Motor node | Publishes motor-related telemetry |
| NODE2 | Temperature node | Acquires PT100 temperature through MAX31865 |
| NODE3 | Fan controller | Implements temperature-based hysteresis control |
| NODE4 | Lighting node | Controls two lighting outputs through CAN commands |
| Monitor PIC | CAN gateway | Receives CAN frames and forwards them over UART |
| Arduino bridge | Monitoring interface | Decodes UART records and forwards information to the PC |

### NODE1 — Motor Telemetry

The current portfolio implementation periodically publishes three CAN messages:

| CAN ID | Data |
|---|---|
| `0x300` | Motor status, current, torque and sequence |
| `0x301` | Motor temperature |
| `0x302` | RPM, vehicle speed and sequence |

Messages are transmitted every 100 ms.

**Important:** The current telemetry values are deterministic synthetic test data. They are not measurements from a physical motor or sensor.

### NODE2 — PT100 Temperature Acquisition

NODE2 reads a 3-wire PT100 RTD using a MAX31865 converter through the PIC18F2580 SPI peripheral
