---
id: ARCH-health-monitor
level: component
part_of: ARCH-safety
satisfies: [SR-11, SR-13]
implemented_by: [src/safety/health_monitor.*]
interfaces:
  provides: [Heartbeat]
  requires: [SafeState, BatteryLevel]
---

# Health Monitor

Watches the battery and whether the navigation is still running.
