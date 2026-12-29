---
id: ARCH-mission
level: component
part_of: ARCH-application
satisfies: [SR-01, SR-12]
implemented_by: [src/application/mission.*]
interfaces:
  provides: [Mission]
  requires: [Navigation, BatteryLevel, SafeState]
---

# Mission

Accepts jobs, follows them and ends them.
