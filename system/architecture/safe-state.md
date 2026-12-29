---
id: ARCH-safe-state
level: component
part_of: ARCH-safety
satisfies: [SR-09, SR-10, SR-18]
implemented_by: [src/safety/safe_state.*]
interfaces:
  provides: [SafeState]
---

# Safe State

Remembers that something is wrong, and why, until the operator resets it.
