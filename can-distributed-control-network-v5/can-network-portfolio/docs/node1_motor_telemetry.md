# NODE1 motor telemetry publisher

NODE1 periodically publishes three standard CAN frames every 100 ms
(30 frames/s) to exercise network traffic and the monitoring path.

| CAN ID | Signal group | DLC | Payload |
|---|---|---:|---|
| `0x300` | Motor status | 8 | Sequence, run state, current (0.01 A), torque (0.01 Nm) |
| `0x301` | Motor thermal | 4 | Motor temperature (0.01 °C), reserved bytes |
| `0x302` | Motor speed | 6 | RPM, vehicle speed (0.01 km/h), sequence |

All multi-byte values are little-endian unsigned integers. The values are
synthetic deterministic test values generated from a sequence counter. They
are not connected to physical sensors, motor feedback, or a real actuator.
This traffic is for CAN integration, gateway, and bus-load exercises only.
The PT100 temperature channel remains NODE2 ID `0x321`, consumed by NODE3.
