---
id: ARCH-drive-gate
level: component
part_of: ARCH-safety
satisfies: [SR-02, SR-03, SR-05, SR-06, SR-09, SR-19]
implemented_by: [src/safety/drive_gate.*]
interfaces:
  provides: [DriveRequest]
  requires: [MotorControl, SafeState]
---

# Drive Gate

The only way to the motors: limits speed and acceleration, and stops in the safe state.

Nothing else in the architecture may require `MotorControl`. That is what makes every other safety function work.
