---
id: ARCH-navigation
level: component
part_of: ARCH-application
satisfies: [SR-01]
implemented_by: [src/application/navigation.*]
interfaces:
  provides: [Navigation]
  requires: [Position, DriveRequest, Heartbeat]
---

# Navigation

Drives to a position on the aisle.

It asks the drive gate for a speed and never talks to the motors itself.
