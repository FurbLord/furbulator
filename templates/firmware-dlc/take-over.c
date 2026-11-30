// Firmware DLC template: take over the Furby, then hand it back (furbulator DLC Creator).
//
// At the first eye frame after power-on this mod takes over the main loop (as furbdoom and furbyprank
// do): sound off, eyes dark. Each tongue press toggles the eye backlight, so you can see it running.
// Hold tongue + tail ~2 s to finish: the mod deactivates itself with the firmware's own handler and the
// Furby resets into its normal firmware. The app's deactivate (62 NN) also works at any time, and after
// 10 minutes without a press it powers off (the firmware's own power-off) so it can't drain the batteries.
//
// Export with the marker section ticked and named MYMOD.TAG (the Creator's default): mod_mine() finds
// this DLC's slot by it. If you rename it, change mod_tag below to match.
//
// Firmware facts used here (English GameCode, checked in furbulator; see furbyprank/src/prank.c):
//   F_07EDD4(0)   one eye frame (keeps the panels fed)      F_07F680()   Bluetooth service (app commands)
//   F_083D1A(), F_06FD32(0/1)   sound off                     F_08E64F(v)  eye backlight (IOB13) on / off
//   io_7860       IOA pins, active low: 0x1000 tongue, 0x2000 tail, 0x0100-0x0800 antenna
//   g_549E        RTC half-seconds (IRQ)                     g_4381       2 ms tick (IRQ)
//   F_082BDD()    read the accelerometer -> g_5A4F / 5A51 / 5A53 (signed bytes, 64 = 1 g, +Y = upside down)
//   F_066292(s)   the app's deactivate for slot s: refuses a slot that isn't active, else resets
//   F_061813()    power off the way the firmware does (never returns)

u16 my_magic;    // 0xD00D while this mod owns the Furby (set at its first frame, cleared at boot)
u16 my_hold;     // 1 while tongue + tail are held
u16 my_since;    // g_549E when that hold began
u16 my_tongue;   // tongue was down last pass
u16 my_light;    // backlight state
u16 my_idle;     // g_549E at the last press

// ---- this DLC's slot: a firmware DLC whose section 1 is named like mod_tag (UTF-16 in the header)
const u16 mod_tag[10] = {0x4D, 0x59, 0x4D, 0x4F, 0x44, 0x2E, 0x54, 0x41, 0x47, 0};   // "MYMOD.TAG"
const u16 mod_slots[336] = {
  // the 14 slot files, 24 words each: A:\Slots\T2000k_1-2.SLT, A1000k_1-6.SLT, A500k_1-6.SLT
  0x41,0x3A,0x5C,0x53,0x6C,0x6F,0x74,0x73,0x5C,0x54,0x32,0x30,0x30,0x30,0x6B,0x5F,0x31,0x2E,0x53,0x4C,0x54,0,0,0,
  0x41,0x3A,0x5C,0x53,0x6C,0x6F,0x74,0x73,0x5C,0x54,0x32,0x30,0x30,0x30,0x6B,0x5F,0x32,0x2E,0x53,0x4C,0x54,0,0,0,
  0x41,0x3A,0x5C,0x53,0x6C,0x6F,0x74,0x73,0x5C,0x41,0x31,0x30,0x30,0x30,0x6B,0x5F,0x31,0x2E,0x53,0x4C,0x54,0,0,0,
  0x41,0x3A,0x5C,0x53,0x6C,0x6F,0x74,0x73,0x5C,0x41,0x31,0x30,0x30,0x30,0x6B,0x5F,0x32,0x2E,0x53,0x4C,0x54,0,0,0,
  0x41,0x3A,0x5C,0x53,0x6C,0x6F,0x74,0x73,0x5C,0x41,0x31,0x30,0x30,0x30,0x6B,0x5F,0x33,0x2E,0x53,0x4C,0x54,0,0,0,
  0x41,0x3A,0x5C,0x53,0x6C,0x6F,0x74,0x73,0x5C,0x41,0x31,0x30,0x30,0x30,0x6B,0x5F,0x34,0x2E,0x53,0x4C,0x54,0,0,0,
  0x41,0x3A,0x5C,0x53,0x6C,0x6F,0x74,0x73,0x5C,0x41,0x31,0x30,0x30,0x30,0x6B,0x5F,0x35,0x2E,0x53,0x4C,0x54,0,0,0,
  0x41,0x3A,0x5C,0x53,0x6C,0x6F,0x74,0x73,0x5C,0x41,0x31,0x30,0x30,0x30,0x6B,0x5F,0x36,0x2E,0x53,0x4C,0x54,0,0,0,
  0x41,0x3A,0x5C,0x53,0x6C,0x6F,0x74,0x73,0x5C,0x41,0x35,0x30,0x30,0x6B,0x5F,0x31,0x2E,0x53,0x4C,0x54,0,0,0,0,
  0x41,0x3A,0x5C,0x53,0x6C,0x6F,0x74,0x73,0x5C,0x41,0x35,0x30,0x30,0x6B,0x5F,0x32,0x2E,0x53,0x4C,0x54,0,0,0,0,
  0x41,0x3A,0x5C,0x53,0x6C,0x6F,0x74,0x73,0x5C,0x41,0x35,0x30,0x30,0x6B,0x5F,0x33,0x2E,0x53,0x4C,0x54,0,0,0,0,
  0x41,0x3A,0x5C,0x53,0x6C,0x6F,0x74,0x73,0x5C,0x41,0x35,0x30,0x30,0x6B,0x5F,0x34,0x2E,0x53,0x4C,0x54,0,0,0,0,
  0x41,0x3A,0x5C,0x53,0x6C,0x6F,0x74,0x73,0x5C,0x41,0x35,0x30,0x30,0x6B,0x5F,0x35,0x2E,0x53,0x4C,0x54,0,0,0,0,
  0x41,0x3A,0x5C,0x53,0x6C,0x6F,0x74,0x73,0x5C,0x41,0x35,0x30,0x30,0x6B,0x5F,0x36,0x2E,0x53,0x4C,0x54,0,0,0,0
};

// byte i of the slot header read into SDRAM 0x1CE000 (segment 0x1C is free in the running firmware)
u16 mod_hb(u16 i) {
  u16 w;
  w = far_read(0x1CE000 + (i >> 1));
  if (i & 1) return w >> 8;
  return w & 0x00FF;
}

// 1 if slot s holds this DLC: firmware DLC magic 0xD0A6D55C, section 1 named like mod_tag
u16 mod_mine(u16 s) {
  u32 path;
  u32 ba;
  u16 h;
  u16 i;
  path = far_addr(mod_slots) + s * 24;
  F_08FE0B();
  h = F_090F7F((u16)path, (u16)(path >> 16), 2);   // open (read)
  if (h != 0xFFFF) {
    ba = (u32)0x1CE000 << 1;
    F_090000(h, (u16)ba, (u16)(ba >> 16), 648, 0);  // the 648-byte header
    F_091C93(h);                                    // close
  }
  F_08FE10();
  io_7810 = 1;
  if (h == 0xFFFF) return 0;
  if (mod_hb(0x20) != 0x5C || mod_hb(0x21) != 0xD5 || mod_hb(0x22) != 0xA6 || mod_hb(0x23) != 0xD0) return 0;
  for (i = 0; i < 10; i++)                          // section 1's name at 0x4E, UTF-16
    if (mod_hb(0x4E + i * 2) != far_read(far_addr(mod_tag) + i) || mod_hb(0x4F + i * 2) != 0) return 0;
  return 1;
}

// Done: the firmware's deactivate for this DLC's slot (deletes Flags.bin, marks it inactive, resets).
// If it returned for every slot, delete Flags.bin and reset the same way ourselves.
void mod_leave() {
  u16 s;
  my_magic = 0;
  F_08E64F(0);
  for (s = 0; s < 14; s++)
    if (mod_mine(s)) F_066292(s);
  F_0786F4(0xBA6A, 9);                      // "A:\Downloads\Flags.bin" (GameCode 0x09BA6A)
  io_780A = 0x8000;                         // watchdog reset, as the firmware does it
  io_780B = 0xA000;
}

void mod_main() {
  u16 a;
  my_magic = 0xD00D;
  F_083D1A();                               // sound off
  F_06FD32(0);
  F_06FD32(1);
  my_light = 0;
  F_08E64F(0);                              // eyes dark
  my_hold = 0;
  my_tongue = 0;
  my_idle = g_549E;
  for (;;) {
    F_07EDD4(0);                            // one eye frame
    F_07F680();                             // Bluetooth: never leave this out
    a = io_7860;
    if ((a & 0x3F00) != 0x3F00) my_idle = g_549E;       // any tongue / tail / antenna press
    if ((u16)(g_549E - my_idle) >= 1200) F_061813();    // 10 minutes idle: power off
    if (!(a & 0x1000) && (a & 0x2000)) {    // tongue alone
      if (!my_tongue) {
        my_light = my_light ^ 1;
        F_08E64F(my_light);
      }
      my_tongue = 1;
    } else {
      my_tongue = 0;
    }
    if (!(a & 0x3000)) {                    // tongue + tail held
      if (!my_hold) {
        my_hold = 1;
        my_since = g_549E;
      }
      if ((u16)(g_549E - my_since) >= 4) mod_leave();   // ~2 s
    } else {
      my_hold = 0;
    }
  }
}

__hook(0x050082) void my_power_on(u16* regs) {
  my_magic = 0;
}

__hook(0x07EDD4) void my_frame(u16* regs) {
  if (my_magic == 0xD00D) return;           // our own F_07EDD4 calls
  mod_main();                               // the first eye frame after boot (never returns)
}
