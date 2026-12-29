---
id: ARCH-odometry
level: component
part_of: ARCH-drivers
satisfies: [SR-04]
implemented_by: [src/drivers/odometry.*]
interfaces:
  provides: [Position]
  requires: [Board]
---

# Odometry

Measures the position by counting the turns of the wheels.
