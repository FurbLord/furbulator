// Firmware DLC starter: blank (furbulator DLC Creator, File > New firmware DLC).
//
// A firmware DLC is the stock firmware plus your changes. This one adds two empty hooks, so the Furby
// behaves exactly as stock until you put code in them.
//
//   Build        Firmware window (F7) > C source > Build
//   Try it       F5 boots it in the test emulator
//   Make the DLC File > Export firmware DLC (Ctrl+E). Leave "Add a marker section" ticked
//                (MYMOD.TAG): templates use it to find their own slot.
//
// Keep a real Furby recoverable:
//   - the firmware's own main loop keeps running after my_frame returns, so Bluetooth (and the app's
//     deactivate, command 62 NN) keeps working. If you ever loop yourself, call F_07F680() every pass
//     (see the "take over" template);
//   - don't write the SPI flash, don't format or delete NAND files you didn't make;
//   - RAM survives a warm reset (watchdog) but not a power-off: clear "once per boot" flags in
//     my_power_on, never rely on RAM being 0.
//
// Names you can use: g_XXXX (RAM word 0xXXXX), io_XXXX (I/O register), F_XXXXXX(...) (firmware
// function), far_read(addr) / far_write(addr, v) (any 22-bit word address). Globals live in free RAM
// from 0x6780 (128 words). Useful firmware facts are listed in the "take over" template.

u16 my_magic;   // 0x4D59 once this boot's first frame ran

// Runs once per boot, before the firmware's main (GameCode start-up calls F_050082 exactly once).
__hook(0x050082) void my_power_on(u16* regs) {
  my_magic = 0;
}

// Runs at the start of every eye frame (the firmware's F_07EDD4), from the firmware's main loop.
__hook(0x07EDD4) void my_frame(u16* regs) {
  if (my_magic != 0x4D59) {
    my_magic = 0x4D59;
    // once per boot, about 2 s after power-on (display, NAND, timers ready): your start-up code here
  }
  // every frame: keep it short, the firmware carries on after this
}
