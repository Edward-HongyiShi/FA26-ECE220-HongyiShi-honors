# Countdown Timer Controller Simulator

A C-based countdown timer controller simulator with a finite-state machine, interactive terminal control, and file-based automated testing.

Originally developed as an individual honors project for UIUC ECE 220, this project explores how to organize and verify control logic relevant to embedded systems without physical hardware.

## Overview

The controller manages a configurable countdown and a simulated LED. Users can set a duration, start the timer, pause and resume operation, and reset the controller after completion or a fault.

The project includes two programs:

Interactive simulator: uses a real clock and terminal commands.

Test runner: reads command scripts, advances a simulated clock, and writes verification results to a report file.

Both programs share the same controller logic.

## Features

Configurable duration from 00:00 to 99:59.

Automatic countdown displayed in MM:SS format.

Five states: IDLE, RUNNING, PAUSED, DONE, and FAULT.

Validation of time settings and command availability.

Pause/resume operation that excludes paused time.

Fault injection for testing fault handling and recovery.

File-based tests with expected-versus-actual comparisons.

The LED is represented in software: it is ON only in RUNNING and OFF in all other states.

## State Machine

| State | Behavior | LED |
| --- | --- | --- |
| `IDLE` | Accept time settings and wait for START | OFF |
| `RUNNING` | Update the countdown and enable the simulated LED | ON |
| `PAUSED` | Preserve the remaining time | OFF |
| `DONE` | Indicate countdown completion at zero | OFF |
| `FAULT` | Stop timing and prevent operation until RESET | OFF |

`RESET` is accepted in PAUSED, DONE, and FAULT. It clears the timer and returns to IDLE. A new duration must be set before restarting.

`QUIT` exits the interactive program from any state.

## State Transition Diagram

![State Transition Diagram](docs/state_transition.png)


## Build and Run

### Interactive Simulator

```bash
gcc -std=c11 -D_POSIX_C_SOURCE=200809L \
    -Wall -Wextra -g \
    main.c functions.c -o timer

./timer
```

### File-Based Test Runner

```bash
gcc -std=c11 -D_POSIX_C_SOURCE=200809L \
    -Wall -Wextra -g \
    FILEIO_test_controller.c functions.c -o testFIO

mkdir -p reports

./testFIO tests/pause_resume.txt reports/pause_resume_report.txt
```

The first argument specifies the input script. The second specifies the output report, which is created or overwritten. Use distinct input and output files.

The two programs must be compiled separately because each contains its own main() function.

## Interactive Commands

Commands are case-sensitive and are submitted by pressing Enter.

| Command | Description | Allowed States |
| --- | --- | --- |
| `SET MM SS` | Set minutes and seconds | IDLE |
| `START` | Start the countdown with a positive duration | IDLE |
| `PAUSE` | Pause the countdown | RUNNING |
| `RESUME` | Resume the countdown | PAUSED |
| `RESET` | Clear the timer and return to IDLE | PAUSED, DONE, FAULT |
| `QUIT` | Exit the simulator | All states |
| `FAULTING` | Inject a simulated fault for testing | RUNNING, PAUSED |

### Example Session

```text
SET 00 15
START
PAUSE
RESUME
```

After countdown completion, enter `RESET` and set a new duration to begin another cycle.

## Demonstration

![Terminal Demonstration](docs/terminal_demo.png)

## Design

### Modular Controller

Controller stores the current state, remaining seconds, and the timestamp and duration associated with the current running segment.

Control operations are separated from terminal input and display code. Invalid operations preserve the current state.

### Real and Simulated Time

The interactive program measures elapsed time using clock_gettime() with CLOCK_MONOTONIC. It uses poll() with a finite timeout to check for input while continuing to update the countdown.

Shared functions accept supplied timestamps:

start_counter_at()

resume_counter_at()

update_time_at()

The normal timing functions supply real timestamps. The test runner supplies simulated timestamps. This allows both programs to use the same timing calculations and state-transition logic.

## Automated Testing

Test scripts support ordinary controller commands plus two additional testing commands.

| Command | Purpose | Example |
| --- | --- | --- |
| `TICK seconds` | Advance the simulated clock and update the controller | `TICK 2` |
| `CHECK state seconds ON/OFF` | Compare the actual state, remaining seconds, and LED output with expected values | `CHECK RUNNING 3 ON` |

Blank lines and lines beginning with `#` are ignored.

### Example Test Script

```text
SET 00 05
CHECK IDLE 5 OFF
START
TICK 2
CHECK RUNNING 3 ON
PAUSE
TICK 10
CHECK PAUSED 3 OFF
RESUME
TICK 3
CHECK DONE 0 OFF
RESET
CHECK IDLE 0 OFF
```

This script verifies that paused time does not reduce the countdown, resumed operation completes correctly, and RESET clears the controller.

### Report Format

```text
Line 5: PASS
Expected: RUNNING 3 ON
Actual:   RUNNING 3 ON
```

All three checked values must match for PASS. A mismatch records FAIL and testing continues. Invalid TICK or CHECK syntax records a script error and stops the script.

Test cases cover:

-Normal operation and repeated countdown cycles.

-Pause and resume behavior.

-Countdown boundaries and advancement beyond completion.

-Fault handling and recovery.

-Intentional mismatches in expected values.

-Invalid test-script syntax.

-Intentional mismatches are expected to produce FAIL entries; detecting them verifies that the test runner can identify discrepancies.

See test scripts and generated reports for examples.

## Testing Results
![Testing Results](docs/test_results.png)

## Repository Structure
```text
.
├── main.c                       Interactive simulator
├── functions.c                  Shared controller and input functions
├── functions.h                  Types and function declarations
├── FILEIO_test_controller.c     File-based test runner
├── tests/                       Test scripts
├── reports/                     Generated test reports
└── docs/                        State diagram and project images
```

## Limitations

-Pause/resume currently preserves time at whole-second precision. Fractional elapsed time before a pause is discarded, which can accumulate across repeated pauses.

-Terminal input may visually overlap countdown output while typing.

-FAULTING simulates a fault rather than detecting physical hardware failure.

-Simulated-time tests verify functional behavior; they do not establish real-time scheduling guarantees or hardware correctness.

-Unknown ordinary commands are reported by the command processor but are not currently counted as test-script errors.

## Future Work

-Preserve fractional remaining time across pause/resume operations.

-Extend automated tests to fractional-second boundaries and clock-error handling.

-Port the controller to a microcontroller using hardware timers, physical inputs, and GPIO-driven LEDs.

-Improve the terminal display and command-input layout.

## References

Linux man-pages: clock_gettime

Linux man-pages: poll

Linux man-pages: feature test macros

GNU C Library: Program Arguments
