# Mod ROM: static glitch guard

`furby-connect-sgguard.fcrom` is the Furby Connect firmware with a small patch that catches the
static glitch. It tries to correct the problem so the Furby carries on normally. If correcting
fails, it stops and shows an error code on a white screen.

Build it with:

```
tools/make_mod_rom.py                      # furby-connect.fcrom -> furby-connect-sgguard.fcrom
tools/make_mod_rom.py --listing patch.lst  # also write the patch disassembly
```

Run it like any pack: `furbulator furby-connect-sgguard.fcrom`.

## What it does

The static glitch starts when the app asks for name number 129 or higher (`13 00 21 .. .. N`, N > 128).
The firmware plays a wrong clip, then stores a junk "script pointer" (`0x4E38`) and walks it forever.
The patch adds three steps:

1. **Detect.** Both places that store a name's script pointer (`F_06FDA3`, `F_06FE21`) now check
   it first. A real pointer's high word is at most `0x03FF`; a junk one isn't.
2. **Correct.** A junk pointer is replaced by a one-word script, `F001`. That is the word every
   name script ends with: "back to the parent script". The Furby continues as if it had said a name,
   and `SequenceEnded` (`20 0E`) is sent. This is error **SG-01**: it is counted and not shown.
3. **Stop.** A second check runs before every step of the sequence player, whatever put the pointer
   there. It tries the same correction 3 times. On the 4th it stops:
   - sound off;
   - the eye animation layers off;
   - the error screen on both eyes;
   - halt.

   This is error **SG-02**.

![SG-02 error screen](mod-rom-error-screen.png)

The error screen reuses the firmware's own text page, the one the LCD debug menu and factory test
mode ("TM A01") draw on. The patch changes three things:
- it fills the page with a blank tile;
- it sets the page's background colour to white and the text to black;
- it prints the code and the bad pointer.

While halted it keeps calling the firmware's per-frame eye routine, so both panels keep receiving the
picture. Only a reboot leaves the halt.

| Code | Meaning | What you see |
|---|---|---|
| SG-01 | Junk name-script pointer caught and corrected | Nothing unusual; the out-of-range clip still plays once |
| SG-02 | Junk script pointer still there after 3 corrections | White screen: `ERROR`, `SG-02`, the pointer, `HALTED`; silence |

furbulator recognises the mod ROM and handles it differently from the stock ROM:
- it reports SG-01 and SG-02 in the Bluetooth window and as notices;
- the **Firmware State** window shows the counters;
- the static glitch warning before sending is skipped, because the command is now safe.

`furbyemu` prints the same events.

## Where things are

| Address | Content |
|---|---|
| `06FE07`, `06FE7E` | pointer stores → `call FIX` (+ 2 `nop`) |
| `06F9E2` | `call F_06F9D8` at the top of the sequence player → `call GUARD` |
| `0C0000` | `"SGGD"`, version 1, error code, SG-01 count, guard count, last junk pointer |
| `0C000A` | the `F001` stub script |
| `0C000C`– | FIX, GUARD, STOP and the text strings (347 words in all) |

The patch is appended after the end of `GameCode.bin` (`0x0BFEF7`), in the next 64K-word segment:
- The boot loader's copy length (`0xD70` sectors) already covers that area.
- An SDRAM dump after 75 s of normal use plus a static glitch showed the firmware never writes there.

`make_mod_rom.py` assembles the patch with a small built-in assembler. Every instruction form it uses
was checked by decoding it with `tools/unsp_disasm.py`. Before patching, it also checks that the
original instructions are where it expects them.

## Tested (in the emulator)

| Test | Stock ROM | Mod ROM |
|---|---|---|
| `13 00 21 00 00 9F` at 40 s | Pointer `F0000250`, `F0000251`, … walks forever | SG-01 (`F000024F`); `20 0E` sent; pointer back to the parent script (`0009CAC8`) |
| Valid name 47 at 50 s | Ignored (still stuck) | Played; `20 0E` at 50.8 s |
| Pointer path afterwards | – | Identical to the stock ROM saying a valid name |
| Junk pointer and junk parent pointer poked into RAM | – | 3 corrections, then SG-02: error screen on both eyes, refreshed ~30 times a second; audio peak 20/32767 (silent) |
| Unit tests | 454 pass | 454 pass |

## Limits

- **Not tried on a real Furby.** The emulator boots `GameCode.bin` from a synthesized SPI flash. On
  the toy, where the code really lives and whether anything checks or rewrites it is not known.
- **The wrong clip still plays.** It plays before the pointer is looked up. The patch only stops what
  comes after.
- **SG-02 halts until a reboot.** The Furby doesn't fall asleep or power off by itself while halted.

---

# Mod ROM: no visual glitch

`furby-connect-novisglitch.fcrom` is the Furby Connect firmware with the speech decoder's frame length
bounded. The eye static can no longer happen: the eyes stay correct whatever the junk script plays.

```
tools/make_novisglitch_rom.py                  # furby-connect.fcrom -> furby-connect-novisglitch.fcrom
tools/make_novisglitch_rom.py --with-sgguard   # also the guard above -> furby-connect-novisglitch-sgguard.fcrom
tools/make_novisglitch_rom.py --listing patch.lst
```

## Why the static guard alone isn't enough

The static glitch guard ends the junk script, but the wrong clip still plays first (see Limits above),
and §6.3 of `static-glitch.md` shows that the eye static comes from that clip, not from the script:

1. the decoder set-up (`0x056280`) takes the clip's first stream word as the bit rate, with no upper or
   lower bound, and computes the frame length `[0x1047] = (rate × 0x051F) >> 20` words (signed multiply);
2. the frame copy (`0x05624E`) copies `[0x1047]` words into the fixed buffer at RAM `0x1235` with no bound.

A negative rate (`0xDDA2` → 4,085 words) runs over the flash translation tables at `0x1600` / `0x17BF`,
and every later eye-art read lands on the wrong flash block. Found in this review: a rate of 0–799 gives a
length of **0**, and the copy loop (`sub R1,#1` / `jne`) then copies **65,536** words, all of RAM.

`0x1047` has exactly one writer (`0x0562A5`) and one reader (`0x05624F`) in the image, and `0x103E` one
writer (`0x056286`), found by scanning the whole image for direct accesses.

## What it changes

| Hook | Original | Now |
|---|---|---|
| `056286` (set-up) | `st R1, [0x103E]` | `call RATE`: a rate outside 800–16000 (signed) becomes 16000 (`0x3E80`) before anything is computed from it, so frames are 1–20 words |
| `05624F` (frame copy) | `ld R1, [0x1047]` | `call LEN`: a length of 0 or over 20 is copied as 20 words, whatever wrote it |

All **11,474** real clips in the 8 `.AMF` files on the flash were checked: every one says 16000, so
real speech never takes either correction. A junk clip still decodes, into the decoder's own buffer, so
it is still heard as garbled sound. The junk script itself is not touched: on its own, this ROM still
jams actions until a reboot (use `--with-sgguard` for that).

| Address | Content |
|---|---|
| `0C0000` (`0C0200` with the guard) | `"VGRD"`, version 1, bad rates replaced, bad lengths clamped, last bad rate, last bad length |
| `0C0009` | RATE (23 words) |
| `0C0020` | LEN (18 words) |

The two routines are 50 words in all, built with the guard's assembler (`make_mod_rom.py`), and checked
by decoding them with `tools/unsp_disasm.py`. The patcher checks the original words at both hooks first.
`call` pushes SR and `retf` restores it, so the data-segment change used for the counters doesn't leak;
`[A16]` stores always address segment 0.

## Tested (in the emulator)

| Test | Stock ROM | This ROM |
|---|---|---|
| Name 157 junk pointer at 20 s | Overflow (4,085 words) at 21.0 s; flash map destroyed at 21.25 s (511 entries) | Bad rate `DDA2` replaced at 20.84 s; flash map intact |
| Forced visual static (`--force-glitch 20:157:direct:visual`, length 4,085 written directly) | Static by 24 s, scrambled tiles from 36 s | Every forced frame clamped (51 in the first second); eyes normal |
| Forced visual static at 6 s (`furby_tests`) | Flash map destroyed within 2 s | 191 copies clamped in 4 s; map intact; no overflow reported |
| Names 129 (45 s), 131 (30 s), 157 (45 s), 159 (40 s) | – | Junk script / player halted only; 129 had a bad rate `6EC7` replaced |
| Boot to sleep (powered off at 107.8 s), valid name 10 at 60 s | – | 0 corrections, no glitch stage; name 10 ran to `SequenceEnded` (`20 0E`) |
| Combined with the guard, forced visual | – | Guard corrects the pointer (SG-01); the clamp holds the forced frames |
| Unit tests | 703 pass | |

![Eyes, stock (top) vs this ROM (bottom), after name 157 plus a forced overflow at 20 s](mod-rom-novisglitch-eyes.png)

## Limits

- **Not tried on a real Furby** (as for the guard).
- **It removes the visual static that comes from the decoder overflow, the only cause traced so far.**
  The "natural" low-battery glitches (`static-glitch.md` §9) are not traced; if they have another cause,
  this patch doesn't cover it.
- The sound of a junk clip is unchanged (garbled), and without the guard the Furby still jams.
