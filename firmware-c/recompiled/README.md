# Firmware functions as compilable C

Each `F_XXXXXX.c` is one firmware function as C that the ROM Creator's compiler (`emu/src/fcc.cpp`)
builds. Change it, build it, and it replaces the original function in the ROM. These files were made by
`tools/unsp_recompile.py` from the decompiler's exact IR (`../decompiled/`), at the level of the
firmware's calling convention:

- functions with arguments (`arg_N`, stack words) and a result (R1, or R1:R2 as `u32`, only when callers
  use it);
- stack slots as variables (`s_N`), and calls with the argument slots the callee reads;
- 16-bit arithmetic where the decompiler's width analysis proves it exact, and `s32` where values grow
  wider (carries, 22-bit addresses, products);
- far memory through `far_read` / `far_write`; RAM and I/O words as `g_XXXX` / `io_XXXX`.

## Coverage and checking

872 of the 1,656 functions can be written this way. `index.tsv` gives the reason for each of the others:

- register inputs (assembly routines);
- stack addresses used as data (pointers into a frame);
- the shift buffer;
- special instructions (`muls`, `lsft`, `exp`, FR bits);
- results wider than 32 bits (the 64-bit float routines);
- results passed through from the caller;
- computed jumps.

`emu/tools/fcc_recompile_check` (built with the emulator) compiles every file. It then runs the original
machine code and the compiled function on the CPU core from identical states (the firmware image, an
SRAM snapshot, random arguments; the callees are the real firmware code) and compares:

- the result registers the C returns;
- every memory word written outside the stack.

It uses 8 trials per function. The `check` column of `index.tsv` holds the outcome:

| outcome | functions |
|---|---|
| equivalent | 665 |
| inconclusive: the original never returns on the bare CPU (it waits for hardware), or random pointers wrote over the test code | 176 |
| original reads uninitialized stack: its result changes with stack garbage, so no rewrite can match it | 31 |
| different | 0 |

Regenerate:

```
python3 tools/unsp_recompile.py extracted/nand/fs/GameCode.bin extracted/firmware/recompiled --sram sram.bin \
  --table 0x09A3C7:30 --table 0x09A403:239 --table 0x09A5E1:157
emu/build/fcc_recompile_check extracted/nand/fs/GameCode.bin sram.bin extracted/firmware/recompiled 8
```
