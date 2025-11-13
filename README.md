# Pattern Detector (PIC18F) — Overview

This repository contains a PIC18F-based pattern detector implemented in C. The main source is [Pattern_Detector_1011.c](Pattern_Detector_1011.c).

## Project purpose
The firmware implements a small finite-state machine (FSM) that samples a serial binary input T and raises an output Z when a specific bit pattern is detected. The target pattern is 1011 (serial bitstream). Each detection increments a counter shown on an attached LCD.

## Files
- [Pattern_Detector_1011.c](Pattern_Detector_1011.c) — main firmware implementing initialization, FSM, ISR and I/O functions.

Key symbols (all defined in [Pattern_Detector_1011.c](Pattern_Detector_1011.c)):
- Initialization and main loop: [`init_system`](Pattern_Detector_1011.c), [`main`](Pattern_Detector_1011.c)
- FSM logic: [`state_logic`](Pattern_Detector_1011.c), [`output_logic`](Pattern_Detector_1011.c)
- Interrupt service routine: [`ISR`](Pattern_Detector_1011.c)
- I/O helpers: [`read_inputs`](Pattern_Detector_1011.c), [`write_outputs`](Pattern_Detector_1011.c)
- Important variables: [`Var_T`](Pattern_Detector_1011.c) (input T), [`Var_Z`](Pattern_Detector_1011.c) (output Z), [`Var_CLK_Flag`](Pattern_Detector_1011.c), [`Var_LCD_Flag`](Pattern_Detector_1011.c), [`current_state`](Pattern_Detector_1011.c)

## How it works (concise)
- Timer2 generates 1 ms ticks. A software counter (`aux`) in the ISR makes a sampling tick every 200 ms and sets [`Var_CLK_Flag`](Pattern_Detector_1011.c).
- On each sampling tick the FSM (`state_logic`) reads the input via [`read_inputs`](Pattern_Detector_1011.c) and transitions between states:
  - `Zero_Bits`, `One_bit`, `Two_Bits`, `Three_Bits`, `Pattern_Detected`
- When in `Pattern_Detected` the code sets [`Var_Z`](Pattern_Detector_1011.c) = 1 and updates the LCD counter (via [`Var_LCD_Flag`](Pattern_Detector_1011.c) and LCD helpers in the file).
- Output pin mapping:
  - Input T is read from RB6 (`TRISB = 0b01000000` and `Var_T = (PORTB & 0b01000000) >> 6`) — see [`read_inputs`](Pattern_Detector_1011.c).
  - Output Z is driven on RC7 (`PORTC = (Var_Z & 0x01) << 7`) — see [`write_outputs`](Pattern_Detector_1011.c).

## Build / Flash
- This code is written for the XC8 compiler and PIC18F family (configuration bits set in the source).
- Typical workflow:
  1. Open the project in MPLAB X or use XC8 command line.
  2. Add the LCD support library that provides `lcd.h` and its implementation (the project expects an LCD driver).
  3. Compile and program the PIC18F4520 (or compatible) target.

Example (MPLAB X):
- Create a new project, add [Pattern_Detector_1011.c](Pattern_Detector_1011.c), add the LCD driver files, select XC8 toolchain and device, then build and program.

## Testing and simulation
- In MPLAB X simulator or Proteus:
  - Drive RB6 with a test bitstream (respecting the sampling period ~200 ms).
  - Inspect internal variables (`Var_T`, `current_state`, `n`) in the debugger/watch window.
  - The LCD output will display the detection count when `Pattern_Detected` occurs.

## Notes & pointers
- LCD driver required: the source includes `#include "lcd.h"`. Provide a compatible LCD implementation.
- Timer2 is configured in `init_system` to produce 1 ms interrupts; adjust prescaler/PR2 values if your oscillator differs.
- The FSM logic and I/O mapping are all in [Pattern_Detector_1011.c](Pattern_Detector_1011.c). See functions [`state_logic`](Pattern_Detector_1011.c) and [`output_logic`](Pattern_Detector_1011.c) for the behavior.

## Documentation and results
Technical documentation, circuit schematics, Proteus project files, simulation screenshots and test result photos are provided in the Documentation/ folder at the repository root. See Documentation/ for:
- design notes and FSM diagrams
- wiring and pin mapping schematics
- Proteus project files and simulation screenshots
- hardware photos and measured test results

## Files
- More information in the Documentation folder
