# A delivery robot, checked by Trellis

[![Test](https://github.com/mxmlpl/trellis-demo-robot/actions/workflows/test.yml/badge.svg?branch=main)](https://github.com/mxmlpl/trellis-demo-robot/actions/workflows/test.yml?query=branch%3Amain)

**All tests pass. The robot still drives into a person.** This small project shows how that happens, and how [Trellis](#what-is-trellis) notices it before anybody gets hurt.

The robot carries goods between three stations in a warehouse. It slows down near people, stops in front of them, and enters a safe state when something is wrong. It is written in C and drives through a simulated warehouse, so you need no hardware.

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/images/overview-dark.png">
    <img src="docs/images/overview-light.png" width="520" alt="The architecture of the robot: Application, Communication, Safety and Drivers, with 16 blocks and the calls between them">
  </picture>
  <br>
  <em>Trellis draws this picture from the architecture files and the calls it finds in the code.</em>
</p>

## The change that looks fine

An operator wants to drive the robot by hand. Somebody adds a command for it. To make it react faster, it sets the speed of the motors directly:

```c
void remote_commands_drive(void)
{
    if (jog_mm_s != 0) {
        motor_driver_set_speed(jog_mm_s);
    }
}
```

The change has a test, and all 32 tests pass. But the part that stops the robot for people is the drive gate, and this call goes around it:

```text
 2.8 s   1000 mm/s    210 mm to the person
 3.0 s   1000 mm/s     10 mm to the person
 3.2 s   1000 mm/s      0 mm to the person

The robot has hit the person.
```

No test failed, because nobody thought of testing the new command with a person in the way. Trellis doesn't need to guess that. [The architecture](system/architecture/drive-gate.md) says that only the drive gate may use the motors, and the code no longer does what the architecture says:

```text
Drift:
  ARCH-remote-commands uses ARCH-motor-driver — not declared (1 call)
    motor_driver_set_speed  1 call at src/communication/remote_commands.c:49

FAIL: 1 drift
```

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/images/drift-dark.png">
    <img src="docs/images/drift-light.png" width="520" alt="The same picture after the change: a red dashed arrow leads from Communication to Drivers, past Safety">
  </picture>
  <br>
  <em>The red arrow goes around Safety.</em>
</p>

**See it on GitHub:** in [pull request 1](https://github.com/mxmlpl/trellis-demo-robot/pull/1), the tests pass and the Trellis check fails.

## The requirement that nobody tested

The second change adds a requirement: creep in a narrow aisle. It is written down and assigned to the drive gate, but nobody wrote the code or a test. Again, all tests pass, and Trellis says:

```text
Gaps:
  SR-19  creep in a narrow aisle — no verifying test

FAIL: 1 gap
```

**See it on GitHub:** [pull request 2](https://github.com/mxmlpl/trellis-demo-robot/pull/2).

## Try it in two minutes

You need Git, `make` and a C compiler, on Linux or macOS.

```bash
git clone https://github.com/mxmlpl/trellis-demo-robot
cd trellis-demo-robot
```

Watch the robot deliver, wait for a person, and stop after a bump:

```bash
make run
```

Run the 31 tests:

```bash
make test
```

Now make the change that looks fine, and run the tests again. All 32 pass:

```bash
git apply demos/1-drive-by-hand.patch
make test
```

Then drive by hand towards a person. `make` reports an error, because the robot hits them:

```bash
make by-hand
```

Take the change back:

```bash
git apply -R demos/1-drive-by-hand.patch
```

The second change is in `demos/2-forgotten-test.patch`. Both pull requests stay open on purpose.

## How it fits together

Everything is in plain files, next to the code:

| What | Where | Example |
| --- | --- | --- |
| 18 requirements | [`system/requirements.yml`](system/requirements.yml) | SR-05: stop within 200 ms of an obstacle coming closer than 500 mm |
| 16 blocks in 4 groups | [`system/architecture/`](system/architecture) | [Drive Gate](system/architecture/drive-gate.md): the only way to the motors |
| Code | [`src/`](src) | [`drive_gate.c`](src/safety/drive_gate.c) |
| 31 tests | [`test/`](test) | [`test_stops_in_time_for_an_obstacle`](test/test_safety.c) |
| The simulated warehouse | [`sim/`](sim) | [`world.c`](sim/world.c) |

A block names the requirements it satisfies, its files, and what it needs from other blocks:

```yaml
id: ARCH-drive-gate
level: component
part_of: ARCH-safety
satisfies: [SR-02, SR-03, SR-05, SR-06, SR-09]
implemented_by: [src/safety/drive_gate.*]
interfaces:
  provides: [DriveRequest]
  requires: [MotorControl, SafeState]
```

A test names the requirements it verifies:

```c
// trellis: verifies SR-05
void test_stops_in_time_for_an_obstacle(void)
```

With these links, Trellis answers three questions after every change:

1. Does every requirement have a block that satisfies it and a test that has passed?
2. Does the code only make the calls that the architecture allows?
3. Is there code that belongs to no block?

## What is Trellis?

Trellis is a command-line program that keeps requirements, architecture, code and tests of embedded software together. The same files always give the same answer: it follows fixed rules, uses no AI to decide, and needs no network.

**Trellis is not public yet.** You can run the robot and both changes yourself, but not the Trellis check. GitHub runs it on `main` and on both pull requests, and the results there are open to everybody. The [page that Trellis wrote for this project](docs/index.html) is included, too: open `docs/index.html` in a browser after cloning, and click the blocks to see their requirements, tests and code.

## Good to know

This is a demonstration. The requirements are realistic but simplified, and the code is not meant for a real robot.

[Apache License 2.0](LICENSE)
