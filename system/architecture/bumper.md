---
id: ARCH-bumper
level: component
part_of: ARCH-drivers
satisfies: [SR-07]
implemented_by: [src/drivers/bumper.*]
interfaces:
  provides: [Contact]
  requires: [Board]
---

# Bumper

Tells whether something touches the robot.
