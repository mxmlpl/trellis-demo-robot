---
id: ARCH-protocol
level: component
part_of: ARCH-communication
satisfies: [SR-14]
implemented_by: [src/communication/protocol.*]
interfaces:
  provides: [Messages]
---

# Protocol

Packs and unpacks messages, with a checksum.
