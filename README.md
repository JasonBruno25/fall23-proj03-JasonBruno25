# fall23-proj03-JasonBruno25

# Flight Plan Language (FPL) Interpreter – ECE 2514 Computational Engineering

**Project 3** – Parse and execute a custom assembly‑like language to control virtual (SFML) and real (Tello) drones.

This project implements a complete **Flight Plan Language (FPL)** processor. It reads a text file containing FPL instructions, builds tables for integer variables, labels, drone commands, and a linear instruction table, then executes the program with optional tracing. Execution can drive a **graphical drone simulator** (using SFML) and/or a **real Tello drone** (via UDP).

---

## Table of Contents

- [Overview](#overview)
- [File Structure](#file-structure)
- [Flight Plan Language (FPL)](#flight-plan-language-fpl)
  - [Instruction Set](#instruction-set)
  - [Example Program](#example-program)
- [Building the Project](#building-the-project)
  - [Dependencies](#dependencies)
  - [Compilation (Windows with MinGW or MSVC)](#compilation-windows-with-mingw-or-msvc)
  - [Compilation on Linux/macOS (limited simulator support)](#compilation-on-linuxmacos-limited-simulator-support)
- [Running the Interpreter](#running-the-interpreter)
- [Program Structure and Classes](#program-structure-and-classes)
  - [Tables](#tables)
  - [Parsing](#parsing)
  - [Execution](#execution)
  - [Drone Interfaces](#drone-interfaces)
- [Trace and Drone Modes](#trace-and-drone-modes)
- [Known Limitations](#known-limitations)
- [Acknowledgments](#acknowledgments)

---

## Overview

The Flight Plan Language is a low‑level, assembly‑style language designed to control a drone (either a simulated 2D drone or a real DJI Tello). The interpreter:

1. **Parses** an FPL source file (`.txt`) using a deterministic finite automaton (DFA) to recognise labels, opcodes, integer constants, identifiers, and drone commands (`<...>`).
2. **Builds** four symbol tables:
   - Integer variable table (names and current values)
   - Label table (branch targets)
   - Drone command table (unique command strings)
   - Instruction table (linear sequence of operations)
3. **Executes** the instruction stream, optionally tracing each instruction.
4. **Controls** one or both drones:
   - `DroneSimulator` – SFML‑based 2D window showing flight path and altitude.
   - `Tello` – real Tello drone using UDP (Wi‑Fi connection).

The project was developed for **ECE 2514 – Computational Engineering** at Virginia Tech and demonstrates:
- Finite‑state machine parsing
- Table‑driven interpretation
- Multi‑threading (rendering thread, receive thread)
- Hardware and simulator abstraction

---

## File Structure

```text
fall23-proj03-JasonBruno25/
├── DroneCommandTable.h/.cpp # Stores unique drone command strings (<...>)
├── DroneSimulatorApi.h/.cpp # SFML graphics and rendering thread
├── FlightPlanParse.h/.cpp # Parses FPL source, builds tables
├── FlightPlanExecute.h/.cpp # Executes instruction table, controls drones
├── FlightPlanTello.cpp # (unused; duplicate of FlightPlanParse.cpp – keep only one)
├── InstructionTable.h/.cpp # Linear array of InstructionEntry
├── IntVariableTable.h/.cpp # Integer variable table (name, value)
├── LabelTable.h/.cpp # Label table (name → instruction index)
├── Opcodes.h/.cpp # Opcode enumeration and string conversions
├── TelloApi.h/.cpp # Winsock UDP communication with Tello drone
├── Tokens.h/.cpp # Token type predicates (identifier, constant, etc.)
├── main.cpp # Program entry: reads file, parses, executes
├── README.md # This file
└── (any .txt flight plan files)
```


> **Note:** `FlightPlanTello.cpp` appears to be a duplicate of `FlightPlanParse.cpp`. You should **remove** it from your build to avoid duplicate symbols.

---

## Flight Plan Language (FPL)

FPL is case‑sensitive, white‑space separated, and supports comments from `#` to end of line.

### Instruction Set

| Opcode | Syntax                                  | Description |
|--------|-----------------------------------------|-------------|
| `int`  | `int var const`                         | Declare integer variable with initial value (constant). |
| `add`  | `add var src`                           | `var = var + src` (src can be variable or constant) |
| `sub`  | `sub var src`                           | `var = var - src` |
| `mul`  | `mul var src`                           | `var = var * src` |
| `div`  | `div var src`                           | `var = var / src` (division by zero terminates) |
| `set`  | `set var src`                           | `var = src` |
| `cmp`  | `cmp var src`                           | Compare `var` and `src`, sets internal flag for `beq`/`bne`. |
| `beq`  | `beq label`                             | Branch to label if last `cmp` was equal. |
| `bne`  | `bne label`                             | Branch to label if last `cmp` was not equal. |
| `bra`  | `bra label`                             | Unconditional branch. |
| `cmd`  | `cmd <drone_command>`                   | Send a drone command (e.g., `<move 10 0 0>`, `<land>`). |
| `nop`  | `nop seconds`                           | Wait until `seconds` (since program start). |
| `end`  | `end`                                   | Terminate program. |

**Labels** – A line consisting of an identifier followed by a colon (`:`). May appear before any instruction.

**Drone commands** – Enclosed in angle brackets, e.g.:

- `<takeoff>`
- `<land>`
- `<move x y z>` – relative movement (x right, y up, z altitude)
- `<up z>`, `<down z>`, `<left x>`, `<right x>`, `<forward y>`, `<back y>`
- `<cw deg>`, `<ccw deg>` – rotate clockwise/counter‑clockwise
- `<flip>` – flip in any direction

Commands may contain **variable references** using `%varname`, e.g. `<move %x %y %z>`. The interpreter replaces `%varname` with the variable’s current value.

### Example Program

 **Simple loop: Move forward three times**
 
  ```text
  int count 0
  int step 50
  
  loop:
  cmp count 3
  beq done
  cmd <forward %step>
  add count 1
  bra loop
  done:
  cmd <land>
  end
  ```

---

## Building the Project

### Dependencies

- **SFML 2.5+** – Required for `DroneSimulatorApi`.  
  - Windows: download from [SFML](https://www.sfml-dev.org/download.php) and link libraries.
  - Linux: `sudo apt install libsfml-dev`
- **Windows Sockets 2 (Winsock2)** – For Tello communication (Windows only).  
- **C++ compiler** with C++11 support (MinGW‑g++ or MSVC).

### Compilation (Windows with MinGW)

Adjust paths to SFML (assume installed in `C:/SFML-2.5.1`). Compile all `.cpp` files **except** `FlightPlanTello.cpp`.

```bash
g++ -std=c++11 -c DroneCommandTable.cpp DroneSimulatorApi.cpp FlightPlanParse.cpp FlightPlanExecute.cpp InstructionTable.cpp IntVariableTable.cpp LabelTable.cpp Opcodes.cpp TelloApi.cpp Tokens.cpp main.cpp -IC:/SFML-2.5.1/include

g++ -o fpl.exe *.o -LC:/SFML-2.5.1/lib -lsfml-graphics -lsfml-window -lsfml-system -lws2_32
```
If you are using MSVC, create a Visual Studio project and add the SFML and Winsock2 libraries.

### Compilation on Linux/macOS (limited simulator support)
`TelloApi.cpp` uses Windows‑specific `winsock2.h`. For Linux you can comment out or exclude `TelloApi.cpp` and use only the simulator. Also `Sleep()` (from `windows.h`) should be replaced with `std::this_thread::sleep_for`. The provided code is Windows‑centric; adapt as needed.

---

## Running the Interpreter

### 1. Place your flight plan file (e.g., `myflight.txt`) in the same directory as the executable (or give full path).

### 2. Run the program:
  ```bash
  fpl.exe
  ```

### 3. Enter the filename without `.txt` suffix:

```text
Enter the FPL file name without the .txt suffix: myflight
```

### 4. The program will:
- Parse the file, display all tables (variable, label, drone command, reconstructed instructions)
- Execute the program with trace mode `ALL_OPCODES` and drone mode `BOTH` (simulator + Tello)
- After execution, wait for a key press to exit

You can change the execution modes inside `main.cpp` (calls `executeProgram(DroneMode::BOTH, TraceMode::ALL_OPCODES)`). Modify to `DroneMode::SIMULATOR` or `DroneMode::TELLO` as needed.

**Important for Tello:**
- Your computer must be connected to the Tello’s Wi‑Fi network (`TELLO-XXXXXX`).
- The Tello SDK expects UDP on port 8889. The class automatically sends the initial `command` command to enter SDK mode.

---

## Program Structure and Classes

### Tables
- `IntVariableTable` – stores variable names and current integer values. Provides lookup, define, get/set
- `LabelTable` – stores label names and the instruction index they refer to (forward references allowed)
- `DroneCommandTable` – stores unique command strings (with `<` and `>`). Used to deduplicate identical commands
- `InstructionTable` – linear array of `InstructionEntry` (opcode, operand1, operand2, constant flag)

### Parsing
`FlightPlanParse` implements a **DFA** (states: `WHITE_SPACE`, `COMMENT`, `DRONE_COMMAND`, `OTHER_TOKEN`) to tokenise each line. It then calls `addLabelOrInstruction()` which:
- Checks for a label definition (trailing colon)
- Otherwise matches opcode and validates operand counts/types
- Adds entries to the appropriate tables

Errors are printed but parsing continues; `parseSuccess()` indicates if any error occurred.

### Execution
`FlightPlanExecute:`
- Holds references to the four tables.
- `executeProgram()` sets up initial state and runs a loop calling `executeNextInstruction()`.
- Each instruction handler (e.g., `executeAddInstruction`) fetches operands, performs the operation, updates the variable table, and advances the program counter.
- Drone commands: `executeCmdInstruction()` calls either `executeSimulatorCommand()` or `executeTelloCommand()` (or both). The actual communication is delegated to `DroneSimulator::sendCommand()` and `Tello::sendCommand()`.
- `insertVariableValues()` replaces `%var` placeholders in drone commands with the variable’s current value.

### Drone Interfaces
- `DroneSimulator` – Starts a detached thread that runs an SFML render loop. Commands are sent via `sendCommand()` (protected by a mutex). The simulator processes `move`, `up`, `down`, etc., draws a flight path, waypoints, and altitude.
- `Tello` – Initialises Winsock, creates a UDP socket, binds to port 8889, and starts a receive thread. `sendCommand()` sends a command string and waits up to 5 seconds for an `"ok"` response.

Both classes are designed to be used without modifying the core FPL execution.

---

## Trace and Drone Modes

The `executeProgram()` method accepts:
- **DroneMode:**
  - `NONE` – no drone commands are sent.
  - `SIMULATOR` – only the SFML simulator.
  - `TELLO` – only the real Tello drone.
  - `BOTH` – commands sent to both.
- TraceMode:
  - `OFF` – no tracing.
  - `CMD_NOP_OPCODES` – print only cmd and nop instructions.
  - `ALL_OPCODES` – print every instruction before execution.

In the current `main.cpp`, `DroneMode::BOTH` and `TraceMode::ALL_OPCODES` are used.

---

## Known Limitations
- The code is Windows‑only due to `windows.h` (for `Sleep()`) and `winsock2.h`. Porting to Linux would require replacing `Sleep()` with `std::this_thread::sleep_for` and using POSIX sockets.
- The `DroneSimulator` requires `arial.ttf` in the working directory. If missing, the simulator will not start and a message is printed.
- The `Tello` class does not handle all possible error conditions (e.g., battery low, out‑of‑range commands). Always follow Tello safety guidelines.
- The parser expects a trailing space on every line (the `parseLine()` call adds one). That is satisfied by the provided code but may cause issues with certain input files.

---

## Acknowledgments
- SFML – Simple and Fast Multimedia Library for graphics.
- DJI Tello – SDK for educational drone control.
- This project was developed as part of **ECE 2514 – Computational Engineering** at Virginia Tech.

Author: Jason Bruno Terceros  
Course: ECE 2514 (Fall 2023)
