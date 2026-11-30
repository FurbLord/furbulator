# Decompiled firmware (GameCode.bin)

C-like source for all 1,656 functions of the stock Furby Connect firmware. It was made by
`tools/unsp_decompile.py`, which lifts every instruction exactly. No names, types or behaviour are guessed:
each statement is what the instructions compute.

| File | Contents |
|---|---|
| `seg_05.c` … `seg_09.c` | functions by address (0x05xxxx … 0x09xxxx) |
| `index.tsv` | per function: entry, seed, blocks, instructions, register inputs, registers it may write |
| `verify_mismatches.txt` | the basic blocks whose decompiled statements did not reproduce the original |

## How it is checked

The lifter (`tools/unsp_lift.py`) is compared with the emulator's CPU core (`emu/tools/unsp_step`) by
`tools/unsp_lift_check.py`. It ran 266,016 random cases over all 8,314 instruction forms in the firmware,
with 0 differences.

Every decompiled basic block is then replayed: the original instructions and the decompiled statements run
from the same random states. Registers, flags, stack and memory writes must all agree.

| Item | Count |
|---|---|
| Blocks | 14,924 |
| Replays compared | 59,588 |
| Blocks with a mismatch | 38 (listed in `verify_mismatches.txt`) |

The ROM Creator marks functions that contain a mismatching block. For those blocks, the disassembly
(`../listing.asm`) is the authority.

## Reading it

| Name | Meaning |
|---|---|
| `g_XXXX` | an internal RAM word |
| `io_XXXX` / register names | I/O registers (`emu/include/furby/gpl_regs.inc`) |
| `local_N` / `arg_N` | stack slots |
| `R1`–`R4`, `flag_*` | CPU registers and flags |

Other conventions:

- `mem[...]` is a word at a computed address. Far data uses `mem[0xBASE + (s16)i]`.
- A computed jump stays a `goto *(...)`.
- An operation with no C form stays a call to its exact semantic helper, for example `lsft_lsr`.
- `cond_XXXXXX = ...;` captures a block's branch condition before the block's last register updates, because
  the condition is about the values from before them. Earlier versions printed the `if` after the updates,
  which misread about 260 loops such as the `strlen` at `F_091DB5`. The verified IR was always right; only
  the printed C was off.
- `register inputs` now include registers a function saves and restores but also reads, for example the R1
  and R2 that `F_0731C2` takes. They used to be dropped along with the save.

`../recompiled/` has the same functions as C that the ROM Creator's compiler builds, each checked against
the machine code.

## Regenerating

```
furbyemu boot --nand datasets/furbhax/firmware/extracted/NANDmainFLASH.BIN \
  --spi-from-image extracted/nand/fs/GameCode.bin --steps 120000000 --dump-sram sram.bin
python3 tools/unsp_decompile.py extracted/nand/fs/GameCode.bin extracted/firmware/decompiled --sram sram.bin \
  --table 0x09A3C7:30 --table 0x09A403:239 --table 0x09A5E1:157
```
