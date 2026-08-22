# 6502sim
Participating in the series with Bare Metal Studio on YouTube

A MOS 6502 CPU emulator core written in C, built around a cycle-table-driven
instruction dispatch model: each opcode maps to an addressing-mode function
and an instruction function, matching the layout of the
[6502 instruction reference](https://www.masswerk.at/6502/6502_instruction_set.html).

## Status

**CPU core: complete.** All 56 official 6502 instructions are implemented
across all 13 addressing modes, including cycle-accurate timing (page-cross
and branch-taken penalties) and the well-known `JMP ($xxFF)` indirect
page-wrap hardware bug.

**System: CPU only — no peripherals yet.** This is currently a bare CPU
core exercised against a flat 64K RAM test harness in `main.c`. It is not
yet a runnable "computer" — see [Limitations](#limitations) below.

## Features

- Full official instruction set: load/store, transfers, stack ops,
  logical/arithmetic (`ADC`/`SBC`/`AND`/`EOR`/`ORA`/`BIT`/`CMP`/`CPX`/`CPY`),
  inc/dec, shifts/rotates, all 8 branches, `JMP`/`JSR`/`RTS`/`RTI`, and flag
  instructions.
- All 13 addressing modes (Implied, Accumulator, Immediate, Zero Page,
  Zero Page,X/Y, Relative, Absolute, Absolute,X/Y, Indirect,
  (Indirect,X), (Indirect),Y).
- Cycle-accurate base timing plus dynamic bonus cycles: +1 on page-crossing
  reads, +1/+2 on taken branches.
- Faithful reproduction of the indirect-JMP page-boundary bug.
- Pluggable bus: the CPU talks to memory only through `bus_read_fn` /
  `bus_write_fn` function pointers, so swapping in a real memory map
  (ROM, RAM, memory-mapped I/O) later doesn't touch CPU code.

## Project layout

```
6502sim/
├── CMakeLists.txt
└── src/
    ├── main.c              # entry point; flat 64K RAM bus + demo programs
    └── core/
        ├── cpu.h           # cpu6502_t struct, status flags, bus/stack helpers
        ├── exec.h/.c       # cpu_reset / cpu_step / cpu_run (fetch-decode-execute)
        └── instruction.h/.c # addressing modes, instruction implementations,
                              # and the 256-entry opcode dispatch table
```

## Building

```sh
mkdir build && cd build
cmake ..
cmake --build .
```

Or directly with GCC/Clang, matching the flags in `CMakeLists.txt`:

```sh
gcc -std=c11 -fsanitize=address -Wall -Wextra -Wpedantic \
    -Isrc -o 6502sim src/main.c src/core/exec.c src/core/instruction.c
```

## Running

```sh
./6502sim
```

`main.c` currently runs two small hand-assembled demo programs against the
flat RAM bus and prints resulting register/memory state — there's no
loader for external `.bin`/`.hex` ROM images yet.

## Limitations

This is a CPU instruction-set emulator, not yet a full system emulator.
Notably missing:

- **No HID (input).** There's no keyboard, joystick, or any input device
  abstraction. Nothing on the bus can be written to *by* a user in real
  time — programs are hard-coded into RAM before `cpu_run()` starts.
- **No display.** No video/graphics output of any kind — no framebuffer,
  no text-mode terminal emulation, no memory-mapped character/tile display.
  There's nothing analogous to a VIC-II, PPU, or even a dumb serial console.
- **No sound.** No audio chip emulation (no SID-style PSG, no APU, no PWM
  audio output) and no bus-mapped registers that would drive one.

Also incomplete, but closer to "CPU core" territory than "peripherals":

- **No interrupt handling.** `BRK` sets the B flag and halts the run loop
  as a stand-in; it does not push PC/status and jump through the
  `$FFFE`/`$FFFF` IRQ/BRK vector. `RTI` can pull status/PC correctly, but
  nothing currently triggers a real IRQ or NMI. There's no reset-vector
  read at `$FFFC`/`$FFFD` either — `main.c` sets `cpu.pc` directly.
- **No illegal/undocumented opcodes.** Only the 56 official instructions
  are implemented. The ~105 undocumented opcodes (`LAX`, `SAX`, `DCP`,
  etc.) all fall through to the default handler, which halts the CPU —
  useful for catching bugs during development, but it means ROMs or test
  suites that rely on illegal-opcode behavior won't run.
- **No BCD (decimal) mode.** `ADC`/`SBC` always do binary arithmetic;
  setting the `D` flag has no effect on the math, only on its own stored
  state. This mirrors how some real-world 6502 derivatives (e.g. the
  NES's 2A03) behave, but it's a simplification, not a faithful decimal
  implementation.

## Roadmap

Rough order of what would make this a runnable system rather than just a
CPU core, loosely by how much they unblock:

1. **Reset/interrupt vectors** — read `$FFFC`/`$FFFD` on reset, wire up
   real `IRQ`/`NMI`/`BRK` handling through `$FFFE`/`$FFFF` (and `$FFFA`/
   `$FFFB` for NMI).
2. **ROM/RAM memory map + program loader** — load a `.bin` image at a
   configurable base address instead of hand-assembling bytes in `main.c`.
3. **Display** — even a minimal memory-mapped text-mode output (e.g. an
   Apple I / 6551-style ACIA-driven terminal) would make the CPU core
   demonstrably useful before tackling anything bitmap-graphics-based.
4. **HID** — a memory-mapped keyboard input register/buffer feeding off
   the same bus interface.
5. **Sound** — lowest priority; would need a defined target chip
   (SID, AY-3-8910, etc.) to emulate meaningfully rather than a generic
   "beep" register.
6. **Illegal opcodes**, if compatibility with existing 6502 test ROMs
   (e.g. [Klaus Dormann's functional test suite](https://github.com/Klaus2m5/6502_65C02_functional_tests)) becomes a goal.

## References

- [6502 Instruction Reference (obelisk.me.uk)](http://www.6502.org/users/obelisk/6502/reference.html)
- [Masswerk 6502 Instruction Set](https://www.masswerk.at/6502/6502_instruction_set.html)
- [NMOS 6502 Opcodes (undocumented opcode reference)](http://www.oxyron.de/html/opcodes02.html)
