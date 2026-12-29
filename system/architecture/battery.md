---
id: ARCH-battery
level: component
part_of: ARCH-drivers
satisfies: [SR-12, SR-13]
implemented_by: [src/drivers/battery.*]
interfaces:
  provides: [BatteryLevel]
  requires: [Board]
---

# Battery

Measures the charge of the battery.
