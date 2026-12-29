---
id: ARCH-telemetry
level: component
part_of: ARCH-communication
satisfies: [SR-17, SR-18]
implemented_by: [src/communication/telemetry.*]
interfaces:
  provides: [Telemetry]
  requires: [Messages, Board, Mission, Position, BatteryLevel, SafeState]
---

# Telemetry

Sends the status of the robot.
