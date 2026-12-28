# RISC-V ISA Simulator in C

A lightweight RISC-V learning project written in C.

This simulator lets you step through a program one instruction at a time. Through an interactive terminal UI, you can watch the machine state—registers, the program counter, and memory—change in real time upon execution, featuring controls to step forward or restore the previous state.

> **Why build an ISA simulator?**\
> Reading about ISA (Instruction Set Architecture) code gives a good grasp of how computers work. Writing assembly gives you *X-Ray view* of high level code you write. Every assembly instruction is encoded as sequence of bits (the language that that computer speaks). Simulating the architecture takes understanding step further via making decisions about instruction formats, decoding, operands, sign extended values, memory adressing, extracting swizzled immediate values and more. This project is a practical way to turn abstracted computer archtecture into something you can inspect, debug, and extend.

## What It Does

- Simulates a 32-bit RISC-V processor with 32 integer registers.
- Provides a 64 KiB byte-addressable memory model.
- Decodes and executes core RV32I instructions and the RV32M multiplication/division instructions.
- Loads flat binary programs at address `0x00000000`.(ELF not supported)
- Displays registers, the program counter, and a memory window in an ncurses interface.
- Supports forward stepping and reverse stepping through recorded CPU states using keyboard.
- Includes assembly demos to try and test the simulator.



## Quick Start

### Prerequisites:

- **OS**: Linux (Ubuntu/Fedora) or WSL
- A C11 compiler such as GCC or Clang
- GNU `make`
- The ncurses development library
- A RISC-V GNU binutils toolchain for assembling demos

On Debian or Ubuntu, the host dependencies can usually be installed with:

```sh
sudo apt install build-essential libncurses-dev
```

**Install a RISC-V bare-metal toolchain:**

- `riscv64-unknown-elf-as`
- `riscv64-unknown-elf-ld`
- `riscv64-unknown-elf-objcopy`
>The scripts expect these tools by default

**Ubuntu / Debian:**
```sh
sudo apt update
sudo apt install binutils-riscv64-unknown-elf gcc-riscv64-unknown-elf
```

**Fedora:**
```sh
sudo dnf update
sudo dnf install binutils-riscv64-unknown-elf gcc-riscv64-unknown-elf
```
### **How to build and use:** 

**From the project root:**

```sh
make
```
The simulator is written to `bin/riscv`.


**Assemble and run in one command:**

```sh
./scripts/run-asm.sh demos/calls.s
```

This assembles the source, links it into the simulator's flat 64 KiB memory layout, writes a binary under `out/`, and launches the simulator.

**To assemble without running:**

```sh
./scripts/assemble.sh demos/calls.s
```

The output path is printed by the script, for example `out/calls.bin`.


**Then run simulator:**
```sh
./bin/riscv out/calls.bin
``` 
### Or build and run an existing binary:

```sh
make run PROGRAM="path to flat binary assembeled with ./scripts/assemble.sh [assembly file])"
```



## Controls

The simulator is controlled from the terminal:

| Key | Action |
| --- | --- |
| Right arrow | Execute the next instruction |
| Left arrow | Restore the previous state |
| Up / Down arrows | Scroll through memory |
| `s` | Jump the memory view to the stack |
| `t` | Jump the memory view to the text/program area |
| `q`, `Q`, or `Esc` | Quit |

After an instruction executes, the affected register or memory region is highlighted when possible. This makes it easier to connect a source-level instruction such as `sw`, `addi`, or `jal` with its machine-state effect.

## Example Programs

The `demos/` directory contains small assembly programs that are useful for learning and testing:

- `calls.s` demonstrates a function call, argument registers, a stack frame, and restoring saved registers.
- `nonleaf_call.s` demonstrates a non-leaf function that must preserve a return address across another call.
- `recursive_call.s` demonstrates recursive stack frames and a factorial-style calculation.

Start with `calls.s` if you are new to the project. Step through it slowly and watch `sp`, `ra`, the argument registers, and memory change during the call and return sequence.

## Architecture

The code is organized around the lifecycle of one instruction:

```text
flat binary
    |
    v
program_loader.c  ->  memory
    |
    v
cpu.c             ->  fetch and state transitions
    |
    v
decode.c         ->   extract instruction fields and immediates
    |
    v
execute.c         ->  arithmetic, memory, branches, and jumps
    |
    v
record_states.c   ->  reversible execution history
    |
    v
display.c       ->  registers, PC, memory, and controls
```

Project is sepearted to modules:

| Module | Responsibility |
| --- | --- |
| `cpu` | CPU state, instruction stepping, and system initialization |
| `decode` | RISC-V fields, opcodes, and immediate extraction |
| `execute` | Instruction behavior for R, I, S, U, B, and J formats |
| `memory` | Little-endian byte, half-word, and word access |
| `program_loader` | Loading a flat binary into simulated memory |
| `record_states` | Saving enough state to step backward |
| `display` | ncurses rendering and keyboard input |

## Toolchain Configuration

The assembler script defaults to the `riscv64-unknown-elf-` tool prefix, RV32IM architecture, and `ilp32` ABI. These can be changed without editing the script:

```sh
RISCV_PREFIX=e.g riscv32-unknown-elf- ./scripts/run-asm.sh demos/calls.s
```

Or configure each tool separately:

```sh
RISCV_AS=my-riscv-as \
RISCV_LD=my-riscv-ld \
RISCV_OBJCOPY=my-riscv-objcopy \
./scripts/assemble.sh demos/calls.s
```

The linker script places program sections into a 64 KiB RAM region beginning at `0x00000000`. Programs must fit inside that memory.

## Development Commands

```sh
make                 # Build the simulator
make run PROGRAM=... # Run a flat binary
make clean           # Remove build and binary directories
```

The compiler is configured with C11, warnings, and extra warnings enabled:

```text
-std=c11 -Wall -Wextra -Wpedantic
```

## Project Status

The simulator is intentionally an educational one rather than a full RISC-V platform emulator. For now, it is good foundation for experimenting with computer architecture. The current codebase includes instruction decoding, arithmetic and logical operations, loads and stores, branches, jumps, memory access, state history, and an interactive display. For me this work is a good outcome. A better outcome will be the ability to run ecalls to simulate some functions like printf

