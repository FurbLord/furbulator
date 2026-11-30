# furbulator ROM Creator

`furbulator-creator` is a separate app for modding a Furby Connect ROM pack (`.fcrom`). It edits the eye
art, sprite layouts, palettes, sounds, firmware and NAND files. A built-in test emulator boots the edited
ROM. Each test runs for a capped time (30–600 s, default 120 s) and then returns you to editing.

```
furbulator-creator [PACK.fcrom]            # or drop a .fcrom on the window
  --test           start a test session at once
  --selftest       run the editor self-tests on the pack and exit
  --windows 5,6    open editor windows (1 palettes, 2 sound, 3 firmware, 4 files, 5 composer,
                   6 cel sheet, 7 restore points, 8 analyze, 9 options, 10 help)
```

## DLC Creator (firmware DLCs)

The same app makes **firmware DLCs**: the kind the Furby installs over Bluetooth, like `fu001680.dlc`.

```
furbulator-creator --dlc [PACK.fcrom]                       # the DLC Creator window
furbulator-creator PACK.fcrom --export-dlc OUT.dlc [--tag NAME=TEXT]   # no window: build and exit
```

- Work as in the ROM Creator: open a pack (the stock one is fine), change the firmware in the Firmware
  window (F7: patches, C mods), and test it with F5. In DLC mode that window opens by itself.
- **Starting points: File > New firmware DLC** (also buttons on the DLC Creator's start screen). Each one
  opens the stock pack fresh, puts a template's C into the Firmware window's C source tab and builds it.
  Then you edit, test (F5) and export (Ctrl+E, marker section `MYMOD.TAG` ticked):
  - **Blank:** the stock firmware plus two empty hooks. One runs once per boot, before main; the other runs
    every eye frame, from the firmware's main loop. The Furby behaves exactly as stock until you add code.
  - **Take over:** the mod owns the Furby from its first eye frame. Sound is off and the eyes are dark; each
    tongue press toggles the backlight. Tongue and tail held ~2 s hand it back: the mod deactivates itself
    with the firmware's own handler and the Furby resets into its normal firmware. It keeps Bluetooth
    running (so the app's deactivate always works), and after 10 minutes without a press it powers off.
  - The templates are plain C files in `templates/firmware-dlc/`. Add your own `.c` there and it appears in
    the menu. Their header comments list the firmware calls and addresses they use.
  - Without the window: `furbulator-creator PACK.fcrom --template templates/firmware-dlc/blank.c
    --export-dlc OUT.dlc --tag "MYMOD.TAG=MYMOD v1"`.
- **File > Export firmware DLC** (Ctrl+E, in either mode) rebuilds the firmware and wraps it as the DLC's
  `DLCCode.bin` section.
- **Checks before anything is written:**
  - the firmware must build;
  - it must fit the 1 MiB boot flash;
  - it must start with the `GPspispisp` boot header.
- **Marker section:** an optional extra section, which a mod can use to find its own slot (furbyrip and
  furbyprank do this).
- **The report:** size, Adler-32 (what the Furby reports for the slot), and the upload name.
- **Only the firmware goes into a firmware DLC.** Eye art, sounds and NAND file edits stay in the pack. The
  export dialog says so when the pack has any.
- Save still writes the pack, which keeps your work to come back to.
- Checked: the stock pack exports byte-identical to `fu001680.dlc`. The glitch-guard pack's export installs
  in the emulator, and its code runs after the reset.
- How a real Furby applies a firmware DLC isn't known (see [dlc-injection.md](dlc-injection.md)). Test in
  the emulator first.

## Design

The layout and conventions follow Lunar Magic (FuSoYa's SNES level editor), as its own help file
describes them (v3.71, `Lunar Magic.chm`). Lunar Magic is built around:

- a main point-and-click view, under a menu bar and an icon toolbar, with a status bar;
- floating editor windows: a 16×16 "Map16" tile composer, an 8×8 tile editor and a palette editor;
- one mouse grammar everywhere: left click selects, right click pastes, double-click opens the item in its
  editor, and Ctrl+click copies to the clipboard;
- restore points that record every save, so the ROM can go back to any earlier state;
- IPS patches made against the unmodified ROM, for sharing a hack;
- running the ROM in an emulator, exporting images, and analyzing resources.

Furby Connect eye art has the same structure. A `.SPR` frame is four 64×64 cels in a 2×2 block, each with
its own X/Y flip, much like a Map16 tile is four 8×8 tiles. So the pieces map across:

| Lunar Magic | ROM Creator |
|---|---|
| main level view | main view: the eye frame as the firmware draws it, with pixel tools |
| Open next/previous level (Page Up/Down) | next/previous sprite (Page Up/Down), frames with `,` `.` |
| 16×16 Tile Map editor: 4 tile numbers, flip X/Y, palette, Remap dialog | Sprite Composer: 4 cel numbers, flip X/Y, sprite palette, Remap dialog |
| 8×8 tile editor: tile pages, palette on Page Up/Down, FG/BG colours, flip, rotate, colour map | Cel Sheet: cel pages, palette on Page Up/Down, FG/BG colours, flip, rotate 90°, colour map |
| palette editor: click to edit, middle/F2 hex, Ctrl-click copy/paste, Alt-right gradients, undo, import/export | Palette Editor: the same gestures, over every palette in the `.PAL` |
| restore points (`sysLMRestore`) | restore points (`PACK.frestore` next to the pack) |
| Create / Apply IPS | Create / Apply `.fcpatch` (IPS can't address a 27 MB file) |
| Run ROM in emulator | Test ROM (F5), the capped test emulator |
| Export level to image | Export frame / sprite sheet as PNG |
| Analyze resources | Analyze Resources: unused cels, most-shared cels, unused palettes, sounds |
| Animation (view) | Animate frames (Space), at a preview rate set in Options |

## Main window

**File menu**

- Open (Ctrl+O), with a Recent list.
- Save (Ctrl+S) and Save as (Ctrl+Shift+S). Save never overwrites the stock pack you started from.
- Test ROM (F5).
- Restore points, and Create/Apply patch.
- PNG export.

**Edit menu.** Undo (Ctrl+Z) and Redo (Ctrl+Y) work across every editor: unwritten drawing first, then ROM
changes made anywhere. Undo and Redo labels name what they act on. The menu also has write/revert for the
drawing and copy/paste of a frame's layout.

**Toolbar:** open, save, test, undo/redo, previous/next sprite, animate, one button per editor window,
restore points, patch, analyze and grid. Every button has a tooltip.

**Main view.** It shows the sprite (frame and palette as the firmware uses them) or raw cels.

- Pixel tools: pencil, eraser, fill, line, rect and picker (keys B E G L R I), brush 1–3, mirror, zoom.
- **Write to ROM** (F9) stores the drawing. Each quadrant is flipped back and written into its own cel.
- The status bar shows what's under the mouse and whether the pack has unsaved changes.

## Sprite Composer

This window edits the animations: which cels make each frame, the frames of each sprite, and the sprites
themselves (the `.SPR` table).

- **Sprite list:** ID, frame count and palette of every sprite; click one to open it.
- **Frame strip:** every frame of the sprite; click one to show it.
- **Frame view:** shown at 2×, with the four quadrants.
  - Left click selects a quadrant (Ctrl adds to the selection).
  - Right click puts the Cel Sheet's selected cel there.
  - Double-click shows that cel in the Cel Sheet.
- **Per quadrant:** a cel number, plus flip X and flip Y.
- **Sprite palette:** which `.PAL` palette the sprite loads (record word 3).
- **Remap cels…:** rewrites cel numbers with rules (`12,40`, `12-15,+100`, `12-15,-3`, `12-15,M200`). Rules can
  apply to the selected quadrants, the frame, the sprite or every sprite. Sources always mean the cels
  before remapping, so `100,25,25,100` swaps two cels. The last rule that matches wins.
- **Layout and reload:** copy/paste a frame's layout (Ctrl+C / Ctrl+V). **Reload sprite table** goes back to
  the table as opened; Undo still reaches your changes.
- **Animation, frames:** Copy before, Copy after, Blank after (four of cel 0), Delete frame, and move left/right.
- **Animation, sprites:**
  - **New sprite** adds a blank one at the end; **Duplicate** copies the current one there.
  - **Swap with ID** exchanges two sprites' contents.
  - **Delete sprite…** removes the last ID outright. For any other ID it asks: deleting moves every later
    sprite down one ID, while **Clear** keeps the IDs and leaves one blank frame.

The firmware plays sprites by ID, so an animation only shows on the Furby when something asks for its ID.
The table that decides what plays when isn't decoded yet. In the meantime, a new animation goes on the Furby
by editing a sprite it already plays, or by swapping the new one into that ID.

The trace below shows a few of those played sprites. It reads each eye layer's current frame address
(`0x28C2 + layer×10`, words 3–4) during boot:
- Layer 0 plays sprite 8 and layer 1 plays sprite 9 at about 5.5–6.5 s and 11–12 s.
- Sprites 16/17 play at 2.5–5 s.
- Sprites 328–331 play at 6.75–10.75 s.

The edited table is rebuilt from scratch on each change. That is safe because all seven stock `.SPR`
files rebuild byte for byte. The space below shows under the buttons:

| Limit | Size |
|---|---|
| RAM region the firmware copies Base.SPR into | 460,000 words (898 KB) |
| RAM region for each personality table | 345,000 words |
| Free space on the NAND filesystem (shared by every file) | about 206 KB |

For scale, a frame costs 22 bytes and a cel 3 KB.

**Check in the emulator:** a new cel appended to Base.CEL, plus a new first frame in sprite 8 that uses it,
plus an extra sprite (which shifts every offset in the table). The firmware played the new frame (layer
trace: sprite 8 frame 0 at 5.5 s), and the eye showed the new cel: up to 4,186 pixels of its colour against
110 on the stock ROM.

## Cel Sheet

Every cel of the graphics set, 32 per page.

- **Navigation:** Page Up/Down changes the viewing palette; Up/Down changes the page. Cyan outlines mark
  the main view's frame.
- **Mouse on the sheet:**
  - Left click selects a cel. Double-click edits it in the main view.
  - Right click copies the selected cel's pixels onto the clicked cel.
  - Ctrl+click copies a cel to the clipboard; Ctrl+right-click pastes it.
- **Selected cel, zoomed:**
  - Left/right paint the FG/BG colour, and Ctrl+click picks.
  - The colour bar sets FG (left) and BG (right).
  - Flip X/Y, Rotate 90°, Clear.
  - Shift+arrows shifts the cel by a pixel.
- **Add cels / Remove last cel:** new cels go at the end of the `.CEL`, all transparent, ready to draw on.
  Only the last cel can be removed, and only when no sprite shows it, because removing one in the middle
  would renumber every later cel. The free space allows about 68 new cels in total.
  - **Map colours…** sets a colour→colour table, and **Do map** applies it.
- **Tooltips:** how often a cel is shown and where it first appears.

## Palette Editor

All palettes of the `.PAL`, 64 colours each; `>` marks the main view's palette.

- **Editing:** left click opens a colour picker with a transparency switch. Middle click or F2 lets you type
  `#RRGGBB`, or `$XXXX` for the native 15-bit value (bit 15 means transparent).
- **Copy and paste:** Ctrl+click copies a colour (also to the system clipboard as `$XXXX`), and
  Ctrl+right-click pastes it. Adding Alt does the same for a whole palette.
- **Gradients:** Alt+right-click two colours to fill a gradient between them. Use two colours in one
  palette, or Shift with the same colour index to run down the palettes.
- **Buttons:** Reload (back to the palettes as opened), Undo/Redo, and palette export/import as JASC-PAL
  text or a 128-byte `.bin`. A hue/saturation/brightness section adjusts one palette or all of them.

## Sound Editor

This window lists every clip in an `.AMF` sound file: Base has 2,112 clips, 63.7 minutes.

- **Play / Stop** (double-click a row also plays), with a waveform and play position.
- **Export WAV** saves 16 kHz mono 16-bit audio.
- **Import WAV into this clip** takes PCM 8/16/24/32-bit or float32 WAV at any rate and channel count. The
  audio is mixed to mono, resampled to 16 kHz, optionally normalized and scaled by **Volume**, then
  encoded. The clip keeps its length, so every offset in the file stays valid: longer audio is cut and
  shorter audio is padded with silence.
- **Silence this clip** and **Revert clip** (back to the original bytes) are also here.
- **Identify sound** (Tools menu, during a test) lists the clips the Furby reads in 3 s. The firmware also
  reads ahead, so the list can include clips it didn't play.

The codec is G.722.1 at 16 kbit/s (GeneralPlus "A1800"), using the ITU reference code in
`emu/third_party/g7221`.

- **Decoder check:** decoding Base clip 1509 with it matches the emulated firmware's own decoder output
  (correlation 1.0000, residual 0.25% after the volume gain).
- **End-to-end check:** a 440 Hz tone written into that clip, saved and booted, came out of the emulated
  DAC as a 98.5%+ pure 440 Hz tone for the clip's 11 s.

## Firmware

The Firmware window (F7) edits the firmware in **C** (the default) or in **assembly (legacy)**. Choose in its
Settings tab. Every change becomes patch-script text, so it survives rebuilds, travels in `.fcpatch` files
and is covered by restore points.

### C

**Functions as C.** In the Code tab, each function shows its compilable C beside the disassembly when it has
one: 872 of the 1,656 do. The function list marks them:

- `C=`: checked equivalent to the machine code;
- `C`: has C;
- `[yours]`: in your C source.

For the others, the pane says why there's no C and shows the decompiled C as a reference. The C comes from
`extracted/firmware/recompiled/` (its README explains how it's made).

**Edit this function in C** copies the function into the **C source** tab. Change it and Build: the
function's entry becomes a jump to your version, so every caller gets it. A function named `F_XXXXXX`, or
named after one of your labels, always replaces that firmware function.

**Hook in C here** (toolbar or right-click on a line) adds a template:

```c
__hook(0x06D996) void hook_06D996(u16* regs)
{
    g_6790 = g_6790 + 1;      // regs[0..5] = R1 R2 R3 R4 BP SR at that point; changes are kept
}
```

At that address the firmware jumps to a stub that does the following:

1. saves R1–R4, BP and SR (so flags too);
2. calls your function;
3. restores them;
4. runs the instructions the jump displaced;
5. continues.

The same placement rules apply as for assembly hooks.

**The language** (`emu/src/fcc.cpp`, a compiler written for this CPU) is C with 16-bit words:

| Area | What's supported |
|---|---|
| types | `u16` / `s16` (also `int`, `unsigned`, `short`, `char`: all 16-bit), `u32` / `s32` (`long`), pointers, 1-D arrays, `const` tables in code space |
| statements | `if` `while` `do` `for` `switch` `break` `continue` `return` `goto`, and `asm("...")` |
| expressions | every integer operator, casts, `?:`, compound assignment, `++` / `--` |
| firmware names | `g_XXXX` (RAM word), `io_XXXX` (I/O word), `F_XXXXXX(...)` (call the firmware), your labels |
| intrinsics | `far_read(u32 addr)` / `far_write(u32 addr, v)` for any 22-bit address |
| RAM globals | allocated from `0x6780`; they start as whatever RAM holds (0 in the measured free area), and may not have initializers |
| not supported | floats, structs, function pointers, 32-bit division |

Functions use the firmware's own calling convention, so C calls the firmware and the firmware calls C. The
source is kept inside the patch script (`;;c` lines), and the generated assembly is shown under **Generated
assembly**.

**How it was checked**

- **Compiler (`fcc`):**
  - unit tests compile 4,000 random expressions and run each on the emulator's CPU core with 8 inputs, then
    compare with a host evaluation of the same 16-bit C. Every operator and signedness rule is covered,
    with 0 differences;
  - 24 programs cover loops, recursion, arrays, pointers, switch, 32-bit math, far memory, `goto` and
    tables.
- **Recompiled C:** `emu/tools/fcc_recompile_check` runs each of the 872 functions against the machine
  code. 665 are equivalent, 0 differ, 176 can't be compared on a bare CPU, and 31 originals read
  uninitialized stack.
- **In the emulator:** the palette loader `F_0791CD` was replaced by its C. The boot gave the same 88 eye
  frames and an identical palette RAM; a C hook on it counted 941 calls; and a one-line edit to the C
  (every colour red) changed the palette RAM while the animations ran on.

### Assembly (legacy)

Code view, Edit selection, Hook here, the Patch script tab and the other tabs, as described below.

### Code

- **Functions:** all functions of the firmware as built (stock code plus your patches), with a filter.
  The list comes from a C++ port of the disassembler's analysis. On the stock image it finds the same
  1,656 functions and 138,413 instructions as `extracted/firmware/listing.asm` (a unit test checks this).
  Interrupt handlers come from the far-goto block the boot code copies to the SRAM vectors (`0x05008E`).
- **Disassembly:**
  - Shows the selected function with its labels and comments. Words you changed show in orange, and
    hovering one shows the stock instruction.
  - Click selects a line; Shift+click extends the selection. Double-click follows a call or jump. The
    back/forward arrows move through your history, and **go to** takes a hex address or a label.
  - Right-click a line to go to its target, edit, hook, set a breakpoint, run to it, or copy its address.
- **Decompiled C:** the function from `extracted/firmware/decompiled/`. This is the stock firmware, as a
  reference: your edits aren't in it. Functions containing an unverified block are marked `*` and say so.
- **Cross-references:** what calls or jumps to the function or the selected line, and what the function
  calls. Click one to go there.
- **Label / comment…:** name an address (letters, digits, `_`) or add a note. Both are saved in the pack.
  Labels work everywhere: in the listing, in **go to**, and in the patch script (`call play_sound`).
- **Edit selection…:** reassemble the selected instructions in place. The new code must fit in the same
  words; any words left over become `nop`.
- **Hook here…:** runs new code at an instruction without rewriting the function.
  - The first 2 words at that spot become `goto hook_ADDR`, which jumps to your code in the free area.
  - Your code ends with the moved instructions (or starts with them, if you choose) and `goto` back to the
    next instruction. Using `goto` rather than `call` leaves the stack and the flags exactly as the
    firmware had them.
  - A hook is refused if a moved instruction branches, jumps or returns, uses PC, or is the target of a
    jump from elsewhere.
  - The template counts calls in RAM word `0x6780`. In emulation, `0x6771–0x68F2` was never touched: it is
    above every variable the firmware names and below its deepest stack (`0x68F3`, over 90 s with pads
    pressed). That makes `0x6780–0x67FF` a reasonable place for mod variables, though it's measured, not
    proven.
  - **Check in the emulator:** a hook on the palette loader `F_0791CD` with that counter ran 941 times in
    14 s. The eye animations were unchanged (the same 88 frames on layer 0) and nothing trapped.

### Other tabs

- **Search:** instruction text (`call F_08FE15`, `io_703A`, `BP+5`), or a constant / RAM address in hex.
  Click a hit to open it in Code.
- **Data:** the firmware as words, 8 per row with text. Click a word to change it (`.org` + `.dw`).
- **Strings:** every text string (one character per word, 0-terminated), editable in place up to its
  length (`.org` + `.text`).
- **Patch script:** everything above as text, which you can also edit directly, with a list of the places
  it patches. The syntax:

  ```
  ; comment
  .org 0x06F021          place the following words here (patch an instruction or data)
  .cave                  continue in the free area after GameCode (0x0C4000–0x0CFEF0)
  label:                 define a label (branch/call/goto targets, {label} / {label:hi} in immediates)
  .dw 0x0028, 5          raw words
  .text "HELLO"          one character per word, 0-terminated (no escapes: A:\Path stays as written)
  ld R1 = R1, [0x6780]   any instruction in the disassembler's syntax (extracted/firmware/listing.asm)
  ```

- **Settings:** static glitch guard ([mod-rom.md](mod-rom.md)), sleep timeout (both idle compares,
  `06EFF8` and `06F020`), and how much of the firmware differs from stock.
- **Debug** (while a test runs):
  - Run/Pause, Step, Step over (runs a call to its return), Show PC, and Run to here (right-click menu in
    Code). The test-length clock stops while the Furby is paused.
  - Registers: R1–R4, SP, BP, SR with DS and the N Z S C flags, R8–R15, and FR.
  - Breakpoints. Emulation runs instruction by instruction while any are set.
  - RAM watches, and a live, editable view of internal RAM.

## NAND Files

This window lists the NAND files, for export, or for import of a same-size replacement.

## Restore points and patches

**Restore points.** Every write to a NAND file is recorded with the bytes before and after it. A restore
point is a position in that record plus the firmware settings at that moment.

- **When points are made:** one when a pack is opened, one on each save (switchable in Options), and any
  you create from the File menu.
- **Restoring:** **Restore ROM to previous state** goes back to any point. It first makes a point of the
  current state, so a restore can itself be undone.
- **Storage:** points and their records are saved next to the pack as `PACK.frestore`. A later session can
  still go back to the stock ROM you started from. The file is ignored if the pack was changed by
  something else since.

**Patches.**

- **Create patch** compares your ROM with an unmodified pack and writes a `.fcpatch`. It records the changed
  byte runs of each file, a CRC-32 of each base file, and the firmware settings if they differ.
- **Apply patch** checks every base file's size and CRC first, so a patch only goes onto the ROM it was
  made for. There is an override for applying it anyway. It is one undo step, and a restore point is made
  before it.
- **Why not IPS:** IPS offsets are 24-bit (16 MB), and `Base.CEL` alone is 27 MB.
- **Resized files:** a patch also carries file size changes (`FCPATCH2`).

**Growing files.** Files grow into free clusters of the Furby's FAT32 filesystem: 512-byte clusters,
about 206 KB free. The editor updates both FAT copies, the directory entry and FSInfo. Only clusters with
NAND pages behind them are used.

The filesystem itself can't grow. Making room would mean writing new NAND blocks into GeneralPlus's
flash-translation layer, and its write-side rules (allocation, table updates) aren't known. Every
structural change is journaled, so Undo, restore points and patches cover it too.

## Formats (as the firmware reads them)

**`.SPR` sprite tables.** They come from the decompiled firmware: `F_06D8D3` reads frames, `F_06D996`
loads palettes, and `F_06DCEC` builds the hardware sprites. One 7-word record per sprite ID, then the
frame data, then the frame-pointer lists:

| word | meaning |
|---|---|
| w0 | frame count |
| w1, w2 | word offset of the frame-pointer list, `w1 | w2<<16`; 2 words per frame (low, high) |
| w3 | palette word offset in the `.PAL` (palette = w3/64) |
| w4 | palette RAM slot, in 16-colour units (0, 4, 8, 12) |
| w5 | colour count (64 in every file) |
| w6 | not read by those functions (0 in 98% of records) |

A frame is up to four `[cel, attr]` pairs (`0xFFFF` ends it early), then `0xFFFF`.

- **Positions:** the quadrants sit at (0,0), (64,0), (0,64), (64,64) plus the eye layer's position.
- **Attribute:** only `attr & 0x000C` is used: bit 2 flips horizontally, bit 3 vertically. The rest of the
  hardware attribute (64×64, 6 bpp, priority, palette bank) comes from the eye layer.
- **Bands:** sprite IDs are banded by `F_0641E9`/`F_07EB8A`. Below 0x2000 is Base. 0x2000, 0x3000,
  0x4000 and 0x5000 and up are four more tables the firmware loads at run time; personality tables and
  DLC most likely fill them, though this is not checked.
- **Record counts:** Base 1,256, Cat 72, DJ 80, Ninja 64, Pirate 120, PopStar 80, Princess 72. Every
  file's largest cel reference is its own `.CEL` count minus 1.

**`.AMF` sound files.** A u32 offset table: entries from 1 on point at clips. Entry 0 points at a second
index, whose layout differs between files; the editor doesn't use it. The clips follow, chained:
`[u32 len][u16 16000][(len-2)/40 frames]`. Each frame is 20 little-endian words of G.722.1 (20 ms, 320
samples at 16 kHz).
