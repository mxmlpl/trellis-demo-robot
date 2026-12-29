---
id: ARCH-scheduler
level: component
part_of: ARCH-application
implemented_by: [src/application/scheduler.*]
interfaces:
  requires: [Mission, Navigation, DriveRequest, ObstacleWatch, Heartbeat, SafeState, RemoteCommands, Telemetry, Board]
---

# Scheduler

Runs every part of the robot once in 10 ms, always in the same order.
