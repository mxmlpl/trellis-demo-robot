---
id: ARCH-obstacle-monitor
level: component
part_of: ARCH-safety
satisfies: [SR-05, SR-06, SR-07, SR-08]
implemented_by: [src/safety/obstacle_monitor.*]
interfaces:
  provides: [ObstacleWatch]
  requires: [DriveRequest, SafeState, Distance, Contact]
---

# Obstacle Monitor

Watches the distance and the bumper, and lowers the allowed speed.
