# DLC injection: putting your own content on a Furby over Bluetooth

A DLC is the file the Furby Connect World app sends over Bluetooth LE. A **content DLC** holds eye
art, sounds and their action scripts. A **firmware DLC** (`fu001680.dlc`, the one known sample)
holds a whole firmware image. furbulator can build both kinds from your own files and inject them
into the emulated Furby automatically. Injecting means uploading, making room, checking, loading and
activating.

Everything below was traced on the emulated Furby, which runs the real firmware. File and function
names refer to `extracted/firmware/`.

## Quick start

**GUI (`furbulator`).** Open *Tools → Bluetooth → DLC*:

- *Inject* takes a `.dlc` path and does every step. Dropping a `.dlc` on the window does the same.
  When a content DLC is done, *Play DLC (input 75)* plays it.
- **A content DLC doesn't take over the Furby.** It adds actions that play through action input 75
  (the Furby also picks them now and then). A trigger sent while the Furby is talking is refused with
  `20 07`, so try again when it's quiet. A firmware DLC replaces the firmware after the reset.
- *Build a DLC* makes a `.dlc` from a stock one plus your edits, or wraps a firmware. *Build & inject*
  then sends it.

**Command line (`furbyemu`):**

```sh
# what's in a DLC: sections, sound clips with their lengths, cels, palettes, checksum
furbyemu dlc tu003410.dlc

# your sound as clip 5 and your art as cel 10 (colours matched to palette 0)
furbyemu dlc-build MYMOD001.dlc --base tu003410.dlc --clip 5=hello.wav --cel 10=eye.png@0

# a firmware DLC from an edited ROM pack (or --firmware GameCode.bin)
furbyemu dlc-build MYFW.dlc --firmware my-mod.fcrom

# inject it into the emulated Furby 8 s after power-on
furbyemu boot --pack furby-connect.fcrom --dlc-inject 8:MYMOD001.dlc
```

`--dlc-inject` takes options: `:slow` (the app's pace, ~4 kB/s), `:noactivate` (upload and check
only) and `:keep` (don't deactivate or delete anything).

## Building a DLC

| Edit | What it does |
|---|---|
| `clip N=file.wav` | Encodes the WAV as G.722.1 into sound clip N of the `.AMF` section. Any sample rate or channel count is accepted (it's resampled to 16 kHz mono). The clip keeps its length: longer audio is cut and shorter audio is padded with silence. The tool tells you which. |
| `cel N=file.png@P` | Replaces 64×64 cel N of the `.CEL` section. Each pixel becomes the nearest colour of palette P in the `.PAL` section, and alpha below 128 is transparent. |
| `section NAME=file` | Replaces a whole section with any file, of any size. The section table is updated. |
| `firmware=file` | Builds a firmware DLC from a `GameCode.bin`, or from a `.fcrom` (the pack's built GameCode, as the ROM Creator saves it). |

Notes:
- Reading and writing a DLC is lossless. All 104 sample DLCs in `datasets/` come back byte for byte.
- A firmware DLC made from the stock GameCode is byte-identical to `fu001680.dlc`.
- Clips can't change length. Their offsets also appear in a second index inside the `.AMF` (table
  entry 0) whose layout isn't decoded yet. bluefluff's `inject_binary.py` has the same limit.
- Which clip plays for which action (`75.index.subindex.specific`) isn't mapped. `furbyemu dlc` lists
  the clips with their lengths to help you pick one.

## What the Furby does with a DLC

1. **Upload.** `50 00 size[3] 02 name[12] 00 00` goes to GeneralPlusWrite. After `24 02` the file goes
   through FileWrite in 20-byte packets, and `24 05` confirms it. The firmware picks the slot. The
   slots are the `A:\Slots` files:

   | Slots | File | Size |
   |---|---|---|
   | 0–1 | `T2000k` | 2 MB |
   | 2–7 | `A1000k` | 1 MB |
   | 8–13 | `A500k` | 512 KB |

   `Slots.STB` records the name, size and state.
2. **Slot table.** `72` returns bitmaps: bytes 3–4 are filled slots, bytes 7–8 active slots. `73 NN`
   returns the name (8 characters), the length and an Adler-32 the firmware computes itself.
3. **Load.** `60 NN` (reply `DC NN 01`) copies the sections into `A:\Downloads`:
   - a content DLC becomes `TOY.CEL`, `TOY.AMF` and so on;
   - a firmware DLC becomes `DLCCode.bin`.

   This needs free space on the Furby's FAT volume. The stock volume has only 412 free clusters
   (206 KB). A load that doesn't fit fills the disk and leaves an empty file. Deactivating the active
   DLC (`62 NN`) deletes its `Downloads` files. For the factory DLC in slot 7 that frees 864 KB. The
   injector does this first.

   **The load reply doesn't mean the copy worked.** The stock load handler answers `DC NN 01` even
   when the copy ran out of space. Activating after that would stage a short or empty
   `DLCCode.bin`. In the emulator the injector now checks the staged file's size after "loaded" and
   stops before `61` if it's short. Tested with the factory DLC left active: "loaded", a 0-byte file,
   and no activation, so the Furby stayed on stock. A real Bluetooth link can't see the Furby's
   files, so a client there should make room first and can't confirm the copy.

   **Size limit.** The builder and the injector refuse a firmware image larger than the 1 MiB boot
   flash, or one without a boot header, before anything is sent.
4. **Activate.** `61`, reply `DC NN 02`:
   - A content DLC's actions then play through action input 75.
   - A firmware DLC is different. `F_06652F` writes `A:\Downloads\Flags.bin` (one byte, `P`), then
     writes `0x8000` to the watchdog control and `0xA000` to its clear register. That's a deliberate
     reset: the wrong clear value resets the CPU, and the still-running watchdog resets the whole
     system 2 s later. The Furby then boots normally.

The firmware decides a DLC's type by its magic number, not its name: a firmware DLC uploaded as
`FW_FROM_.DLC` behaves the same. There's no integrity check. A DLC with a changed byte loads and
activates normally.

## The open question: applying a firmware DLC

After that reset, nothing in GameCode uses the staged update:
- it never opens `Flags.bin` or `DLCCode.bin`;
- it never reads the reset flags;
- it never writes the boot flash on these paths.

The emulator traced every file call that takes a path (`--trace-files`) and counted boot-flash erase
and program commands (none). The step that applies the update must live in the real SPI boot flash,
and the only dump of that chip is a bad read.

**What the emulator does about it (a model, inferred):** activating writes `Flags.bin` and resets,
and deactivating deletes `Flags.bin` and also resets (`F_066292`). A reset on deactivate only makes
sense if what boots depends on `Flags.bin`. So before every boot (power-on or chip reset) the emulator
gives the boot ROM `A:\Downloads\DLCCode.bin` in place of the boot flash's image while `Flags.bin`
holds `P`, and the original image otherwise. Checked with the static glitch guard mod:

- injected into a stock Furby, the mod's code runs from the system reset 2 s after activation;
- a later power-on still boots the mod;
- deactivating it (`62 NN`) brings back the stock firmware after the reset.

Whether a real Furby reflashes, copies, or loads the update on every boot isn't known. The model is
the simplest behaviour that fits both handlers. `furbyemu --no-fw-update` turns it off. The boot log
and each `chip reset` line say which image booted.

GameCode's other DLC loader (`F_0784A0` → `F_078563`, at 2.2 s after boot) reads a DLC header and
payload from an **external** SPI flash when IOE15 reads high, which fits the test-mode strings
"TEST MASK SPI" and "MASK DETECTED". It isn't the Bluetooth path.

## Real Furbies

The builder's output is an ordinary DLC. To send it to a real Furby, use a Bluetooth client:

- [furby-web-bluetooth](https://github.com/pdjstone/furby-web-bluetooth) runs in a browser with Web Bluetooth. The
  injector follows its upload flow and checksum test.
- [bluefluff](https://github.com/Jeija/bluefluff)'s fluffd also works. See `doc/flashdlc.md`.

Content DLCs are what the official app sends. A firmware DLC on real hardware uses the official
update path, but what applies it isn't known (above), and nothing checks the image. A broken image
might leave the Furby unable to boot. Recovery would then mean reflashing the SPI boot flash chip
directly. Test in the emulator first.

## Watchdog (emulated)

The watchdog follows the GPL162002A guide (sections 3.3, 3.5 and 25.9). See `emu/README.md` and
`emu/include/furby/gpl_watchdog.h` for the registers, the CPU and system reset types, and the
modelling choices. `furbyemu` prints `chip reset (...)` lines plus a watchdog summary at exit. The
GUI shows each reset in the status bar and the Bluetooth log.
