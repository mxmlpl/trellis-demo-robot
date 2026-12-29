---
id: ARCH-range-sensor
level: component
part_of: ARCH-drivers
satisfies: [SR-05]
implemented_by: [src/drivers/range_sensor.*]
interfaces:
  provides: [Distance]
  requires: [Board]
---

# Range Sensor

Measures the distance to the next obstacle.
