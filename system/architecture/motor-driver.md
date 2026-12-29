---
id: ARCH-motor-driver
level: component
part_of: ARCH-drivers
satisfies: [SR-01]
implemented_by: [src/drivers/motor_driver.*]
interfaces:
  provides: [MotorControl]
  requires: [Board]
---

# Motor Driver

Sets the speed of both wheels.
