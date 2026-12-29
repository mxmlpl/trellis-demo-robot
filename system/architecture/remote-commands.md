---
id: ARCH-remote-commands
level: component
part_of: ARCH-communication
satisfies: [SR-14, SR-15, SR-16]
implemented_by: [src/communication/remote_commands.*]
interfaces:
  provides: [RemoteCommands]
  requires: [Messages, Board, Mission, SafeState]
---

# Remote Commands

Carries out the operator's commands and notices a lost connection.
