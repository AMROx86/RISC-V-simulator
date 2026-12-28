# RISC-V ISA Simulator in C

A lightweight RISC-V learning project written in C.

This simulator lets you step through a program one instruction at a time. Through an interactive terminal UI, you can watch the machine state registers, the program counter, and memory—change in real time upon execution, featuring controls to step forward or restore the previous state.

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
### Demo:
![Demo of my RISC-V simulator](assets/demo.gif)


## Quick Start

###  Prerequisites:

- OS: Linux (Ubuntu/Fedora) or WSL
- A C11 compiler GCC or Clang
- GNU `make`
- The ncurses development library
- A RISC-V GNU binutils toolchain for assembling demos

1) On Debian or Ubuntu, the build utilities and dependencies can be installed with:

```sh
sudo apt install build-essential libncurses-dev
```

2) Install a RISC-V bare-metal toolchain:

- `riscv64-unknown-elf-as`
- `riscv64-unknown-elf-ld`
- `riscv64-unknown-elf-objcopy`
>The scripts expect these tools by default

- Ubuntu / Debian:
```sh
sudo apt update
sudo apt install binutils-riscv64-unknown-elf gcc-riscv64-unknown-elf
```

- Fedora:
```sh
sudo dnf update
sudo dnf install binutils-riscv64-unknown-elf gcc-riscv64-unknown-elf
```


### How to build: 

- From the project root:

```sh
make
```
The simulator is written to `bin/riscv`.

- For a clean build:

```sh 
make clean && make
```


### How to use:

- Assemble and run in one command:

```sh
./scripts/run-asm.sh demos/example.s
```

This assembles the source, links it into the simulator's flat 64 KiB memory layout, writes a binary under `out/`, and launches the simulator.

- To assemble without running:

```sh
./scripts/assemble.sh demos/example.s
```

The output path is printed by the script, for example `out/example.bin`.

- Then run simulator:
```sh
./bin/riscv out/calls.bin
``` 
### Build and run an existing binary:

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

- `print_string.s` demonstrates console output with the print-string and print-integer syscalls.
- `recursive_call.s` demonstrates recursive stack frames, multiplication, and a factorial-style calculation while printing its input and result.

Start with `print_string.s` if you are new to the project. Step through it slowly and watch the console output, `a0`, `a7`, and the program counter change. Then try `recursive_call.s` to inspect stack frames and saved return addresses.

Programs use the following syscall convention:

| `a7` | Action | Argument in `a0` |
| --- | --- | --- |
| `1` | Print signed integer | Integer value |
| `4` | Print string | Address of a null-terminated string |
| `10` | Exit | None |
| `11` | Print character | Character value |
| `34` | Print integer in hexadecimal | Integer value |
| `93` | Exit with code | Exit code is currently ignored |

## Architecture

The simulator is organized around the lifecycle of one instruction:

```text
flat binary -> program_loader -> 64 KiB memory
                                  |
                                  v
                         cpu fetches an instruction
                                  |
                                  v
                    decode extracts fields and immediates
                                  |
                                  v
                   execute updates registers, PC, or memory
                       |                         |
                       v                         v
              trap_handler handles ecall     exec_history records
              and console output              reversible state
                                  |
                                  v
                         TUI renders CPU state,
                         memory, and console
```

Project is separated into modules:

| Module | Responsibility |
| --- | --- |
| `cpu` | CPU state, instruction fetch, stepping, and system initialization |
| `decode` | RISC-V fields, opcodes, and immediate extraction |
| `execute` | RV32I/RV32M instruction behavior for R, I, S, U, B, and J formats, including `ecall` dispatch |
| `memory` | Little-endian byte, half-word, and word access |
| `program_loader` | Loading a flat binary into simulated memory |
| `trap_handler` | Handling supported environment calls and halting the CPU |
| `console` | Buffering simulator output for display and reverse stepping |
| `exec_history` | Saving register, memory, PC, and console state for backward stepping |
| `TUI` | ncurses rendering, keyboard input, register highlighting, memory navigation, and console output |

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

