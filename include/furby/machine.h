// FurbyMachine: the GPL162004A SoC plus everything attached to it, wired as the
// furbyemu CLI and the furbyview window both use it.
//
// Wiring and its sources (see emu/README.md for the full list):
//   SDRAM on CS1 by default (board assumption), NAND on the NAND controller, SPI NOR on
//   IOE15 and the nRF51822 link on IOB11 / IOC11 (both inferred from the firmware),
//   MAME-derived pieces (cache ctrl, video IRQ, video DMA, palette/sprite RAM) unless
//   no_mame is set. Time: each instruction counts `cpi` SYSCLK cycles (assumption).
#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include "furby/bma222e.h"
#include "furby/daughterboard.h"
#include "furby/boot_rom_hle.h"
#include "furby/gpl162004a.h"
#include "furby/gpl_adc.h"
#include "furby/gpl_dac.h"
#include "furby/gpl_dma.h"
#include "furby/gpl_gpio.h"
#include "furby/gpl_mame_derived.h"
#include "furby/gpl_nand_ctrl.h"
#include "furby/gpl_spi_ctrl.h"
#include "furby/gpl_timers.h"
#include "furby/gpl_video_render.h"
#include "furby/gpl_watchdog.h"
#include "furby/nand_tc58bvg0s3.h"
#include "furby/nordic_spi_link.h"
#include "furby/sdram_em639165.h"
#include "furby/spi_gpr25l081b.h"

namespace furby {

struct MachineConfig {
  std::string nand_path, spi_path, spi_image;  // spi_image: build the SPI NOR from this file
  std::string rom_path;                        // internal ROM image 0x008000-0x017FFF (128 KiB), optional
  std::string pack_path;                       // Furby ROM pack (.fcrom, rom_pack.h): supplies the media
                                               // above; an explicit path above overrides its section
  long sdram_cs = 1;                           // -1 = no SDRAM
  uint8_t spi_idle = 0xFF;                     // MISO level with no modelled device
  long cpi = 2;                                // SYSCLK cycles per instruction (assumption)
  double video_hz = 60.0;                      // MAME-derived frame IRQ rate (assumption)
  bool no_mame = false;
  bool accel = true;                           // BMA222E on IOB10
  std::string mic_wav;                         // microphone input (16-bit PCM WAV), else silence
  double dac_hz = 16000.0;                     // DAC rate when SRC is off (inference: 320-sample / 20 ms codec frames)
  bool usb = false;                            // boot pin IOE15
  bool fw_update_model = true;                 // boot a staged firmware DLC (see FurbyMachine::select_boot_image)
  std::map<uint16_t, uint16_t> forced_reads;   // user assumptions
};

// Eye panels (inferred from the firmware): two ST7735S panels share the engine's output.
// The firmware renders one eye per frame into the 128x128 window (0x706C/0x706E origin),
// selects a panel by pulling its chip select low - IOC5 or IOC9 (F_06ADF1, routines
// 0x07EE56: IOC5 low/IOC9 high and 0x07EEB8: the reverse) - and sends RAMWR (0x2C) through
// 0x705B. PanelTap renders at each RAMWR and keeps the frame for the selected panel.
// Which panel is the left eye is not known.
class FurbyMachine;
class PanelTap : public GplIoHandler {
 public:
  explicit PanelTap(FurbyMachine& m) : m_(m) {}
  bool io_read(uint16_t, uint16_t*) override { return false; }
  bool io_write(uint16_t a, uint16_t v) override;  // observes only (returns false)
  // false: render at RAMWR. true: render the selected panel when the next frame begins
  // (its first video-DMA register write), i.e. with the state left for the transfer.
  bool deferred = false;
 private:
  FurbyMachine& m_;
  int pending_ = -1;
};

class FurbyMachine {
 public:
  explicit FurbyMachine(const MachineConfig& cfg);
  FurbyMachine(const FurbyMachine&) = delete;
  FurbyMachine& operator=(const FurbyMachine&) = delete;

  // Loads NAND/SPI media and attaches the SPI devices. False + *err on failure.
  bool setup(std::string* err);
  // HLE boot (no internal ROM run).
  BootRomHle::Report boot() {
    hle_boot_ = true;
    select_boot_image();
    return rom.run(soc);
  }
  // Real boot: the internal ROM runs from its reset vector (needs the ROM mapped).
  void boot_real() {
    hle_boot_ = false;
    select_boot_image();
    soc.reset();
  }
  // Firmware updates (EMULATOR MODEL, inferred, cfg.fw_update_model): activating a firmware DLC makes
  // GameCode write A:\Downloads\Flags.bin = "P" next to the payload A:\Downloads\DLCCode.bin and reset
  // the chip; deactivating it deletes Flags.bin and resets too (F_06652F / F_066292). Nothing in
  // GameCode reads them, so whatever boots the chip must: before every boot this model gives the boot
  // ROM DLCCode.bin in place of the boot flash's image while Flags.bin holds "P", and the original image
  // otherwise. What the real boot flash holds is unknown (its only dump is a bad read), so whether the
  // real Furby reflashes, copies or loads the update each boot is not known; this is the simplest
  // behaviour that fits both handlers. boot_image_note says which image the last boot got.
  void select_boot_image();
  // Size of a file on the emulated NAND's FAT volume, e.g. "/Downloads/DLCCode.bin" (false if absent).
  bool nand_file_size(const std::string& path, uint32_t* size) const;
  // DlcInjector::Options::check_staged for this machine: A:\Downloads\DLCCode.bin has payload bytes.
  std::function<bool(uint32_t, std::string*)> staged_firmware_check() const;
  std::string boot_image_note;
  bool booted_update() const { return booted_update_; }
  // Chip reset (watchdog, gpl_watchdog.h): CPU = the CPU restarts from the reset vector, the
  // peripherals keep their state; System = every on-chip peripheral back to its initial state
  // except SRAM and palette RAM [SIB 25.9]. Chips outside the GPL162004A (SDRAM, NAND, SPI NOR,
  // nRF51822 and its BLE link, accelerometer, daughterboard) and pin levels they drive are kept.
  // The internal ROM then boots again (with an HLE boot, the HLE runs again instead).
  // Done automatically when the watchdog asks for it; callable to reset by hand.
  void chip_reset(GplWatchdog::Reset kind, const std::string& reason);
  struct ResetEvent {
    double at = 0;
    GplWatchdog::Reset kind = GplWatchdog::Reset::None;
    std::string reason;
  };
  std::vector<ResetEvent> resets;
  // HLE boot only: after a CPU reset the internal ROM's reset code reads IOE15 (0xF015) and, with it
  // high, enters its USB service loop (0xF01C -> F_016C64). The firmware leaves IOE15 driven high (its
  // flash select), and a CPU reset keeps the GPIO state, so that is where the real ROM goes (seen in
  // a --boot real run) until the watchdog's timeout resets the system. The HLE holds the CPU there.
  bool cpu_held() const { return held_; }
  std::function<void(const ResetEvent&)> on_reset;  // after the reset
  // One instruction plus peripheral time. False if the CPU trapped.
  // Peripherals are advanced lazily but exactly: before any I/O access, after any
  // instruction that touched I/O, and when the next timer/RTC/video event is due.
  bool step();
  // Up to n instructions; returns how many ran (fewer only on a CPU trap).
  uint64_t run(uint64_t n);
  // Bring peripherals up to date and recompute the interrupt lines (call after
  // changing machine state from outside, e.g. queueing nRF packets, and before
  // reading peripheral statistics).
  void sync();
  // Recompute the interrupt lines after the next instruction (e.g. after forcing a CPU
  // line from outside, which the interrupt controller overwrites on its next update).
  void request_sync() { io_touched_ = true; }
  // Emulated time since boot, following SYSCLK changes (12 <-> 48 MHz).
  double seconds() const { return time_s_ + double(pending_) / double(timers.sysclk_hz()); }

  MachineConfig cfg;
  size_t spi_synth_bytes = 0;  // >0 if the SPI NOR was built from spi_image
  uint64_t elapsed = 0;        // SYSCLK cycles since boot
  uint64_t syncs = 0, io_syncs = 0;  // scheduler statistics

  Gpl162004a soc;
  SdramEm639165 sdram;
  NandTc58bvg0s3 nand;
  SpiGpr25l081b spi;
  BootRomHle rom;
  GplNandController nfc;
  GplDma dma;
  GplGpio gpio;
  GplSpiController spic;
  GplTimers timers;
  GplWatchdog wdt;
  GplIntCtrl intc;
  GplRtc rtc;
  GplDac dac;
  GplAdc adc;
  std::vector<int16_t> mic_pcm;  // loaded --mic-wav (mono), played from t = 0 and looped
  unsigned mic_rate = 0;
  GplCacheCtrl cache_ctrl;
  GplVideoIrq video_irq;
  GplVideoDma video_dma;
  GplVideoMem video_mem;
  GplSpriteRenderer renderer;
  NordicSpiLink nrf;
  Bma222e accel;
  Daughterboard daughter{gpio};  // touch pads etc. on the IOC6/7/8/10 link (inferred)
  PanelTap panel_tap{*this};

  // Sleep mask on the J5 connector (inferred from the firmware, F_080C80 / table 0x09C849):
  // IOE15 reads high while a mask is fitted and the firmware powers the detect line through IOB15 (it
  // drives IOB15 high and IOE15 as a pulled-down input before reading; at reset IOE15 reads low, so the
  // boot ROM's USB strap check isn't set off by a mask); the firmware then drives IOA14 / IOA15 in turn and
  // averages ADC line-in channel 0 for each. The mask's resistor chain sets the two readings,
  // which select an entry of the firmware's table: 0/1 = sleep, 2..7 = personality 6..1
  // (Popstar, Cat, Pirate, Ninja, Princess, DJ). Names follow the firmware's asset
  // table at 0x09779A (26 words per personality), not the order of a voltage list.
  // -1 = no mask.
  void set_sleep_mask(int entry);
  // Power: the nRF cuts the GP's supply when the firmware sends link request 0D (inferred,
  // nordic_spi_link.h). After that run()/step() do nothing; a reboot powers it up again.
  bool powered_off() const { return off_; }
  double powered_off_at() const { return off_at_; }
  // Eye backlight: IOB13 driven high (F_08E64F; BLE CD 01 -> high + "LcdEyesOn", CD 00 -> low +
  // "LcdEyesOff"). The sequence player switches it too (F_07BAFD). Polarity inferred from
  // those replies; the wiring isn't documented.
  // Sequence player script pointer (0x4E38 low, 0x4E39 high; read through F_08FE15 as a 26-bit
  // word address, so the high word is <= 0x03FF for real scripts). After a static-glitch command
  // (fluff_ble.h, is_static_glitch_command) it points outside memory (0xF000xxxx, 0x10xx-0x12xxxxxx
  // in a sweep of specifics 129-200) and stays there until a reboot.
  uint32_t sequence_pointer() { return uint32_t(soc.sram().words()[0x4E38]) | uint32_t(soc.sram().words()[0x4E39]) << 16; }
  bool static_glitch_active() { return (sequence_pointer() >> 16) > 0x03FF; }
  // The static glitch guard mod ROM (tools/make_mod_rom.py) keeps its state at 0x0C0000, after the
  // GameCode image: "SGGD", version, error (0 none, 1 SG-01 corrected, 2 SG-02 halted), corrections
  // at the name step, corrections by the player guard, last junk pointer. present = false otherwise.
  struct SgGuard {
    bool present = false;
    uint16_t version = 0, error = 0, fixes = 0, guard_fixes = 0;
    uint32_t last_ptr = 0;
  };
  SgGuard sg_guard();
  // The no-visual-glitch mod ROM (tools/make_novisglitch_rom.py) bounds the speech decoder's frame
  // length; its counters follow "VGRD" at 0x0C0000 (or the next 256-word boundary after the static glitch
  // guard): version, bad rates replaced, bad frame lengths clamped, last bad rate, last bad length.
  struct VisGuard {
    bool present = false;
    uint16_t version = 0, rate_fixes = 0, len_fixes = 0, last_rate = 0, last_len = 0;
  };
  VisGuard vis_guard();
  bool backlight() const { return (gpio.dir(1) & 0x2000) && (gpio.pins(1) & 0x2000); }
  int sleep_mask() const { return sleep_mask_; }
  // Firmware personality IDs (0x4FDF), shared by GUI and mask labels.
  static const char* personality_name(uint16_t personality);
  static const char* sleep_mask_name(int entry);

  // Last frame sent to each eye panel: [0] = selected by IOC5, [1] = by IOC9.
  static constexpr unsigned kEyeSize = 128;
  std::vector<uint32_t> eye[2] = {std::vector<uint32_t>(kEyeSize * kEyeSize, 0),
                                  std::vector<uint32_t>(kEyeSize * kEyeSize, 0)};
  uint64_t eye_commits[2] = {0, 0};
  void capture_eye(unsigned panel);
  // Optional: called after every eye capture (panel, frame) - for logging/analysis.
  std::function<void(unsigned, const std::vector<uint32_t>&)> on_eye;

 private:
  void catch_up();
  uint64_t pending_ = 0;  // cycles not yet given to the peripherals
  double time_s_ = 0;     // seconds up to the last catch-up
  uint64_t budget_ = 0;   // cycles until the next peripheral event
  bool io_touched_ = false;
  int sleep_mask_ = -1;
  bool mask_detect_driven_ = false;  // IOE15 driven high by a fitted, powered mask
  void update_mask_detect();
  bool off_ = false;
  double off_at_ = 0;
  bool hle_boot_ = false;
  bool held_ = false;  // CPU parked in the boot ROM's USB loop (HLE)
  bool booted_update_ = false;
  std::vector<uint8_t> spi_original_;  // the boot flash as set up (select_boot_image restores it)
};

// Live static-glitch monitor (bonus/static-glitch.md §6.3), from firmware state only (no knowledge of
// what was sent). The glitch is a chain; each link is a flag, and `stage` is the most severe one:
//   jammed      sequence script pointer 0x4E38 outside memory (high word > 0x03FF): actions jammed (live)
//   bad_clip    the speech decoder's bit-rate word 0x103E wasn't one of the codec's three rates (16000 /
//               12000 / 9600): a clip was started from a garbage file position, garbled sound (sticky)
//   halted      jammed and the pointer hasn't moved for kHaltSeconds: the player is parked on an Fxxx
//               word, so no action will ever end until a reboot (live)
//   overflow    frame length 0x1047 > 20 words: the frame copy at 0x05624E ran past its buffer at 0x1235
//               and overwrote internal RAM (sticky)
//   map_destroyed the FTL's block table in RAM (0x1600; 512 entries of zone A or 360 of zone B) no longer
//               agrees with the logical-block tags in the flash's spare area: every file read lands on the
//               wrong block, the eye "static" is other files drawn as pixels (live)
// flash_writes_after_destroyed counts NAND programs/erases after the table broke: those can make the
// damage permanent (a reboot that keeps the NAND would then not recover).
// The table check arms only once the table has validated (so boot, before the FTL loads it, is fine), and
// reports the table destroyed only after two failed checks in a row. Zone B's table is accepted with
// zone-relative or absolute block numbers (the firmware swaps it into the same buffer at start-up).
struct GlitchReport {
  enum Stage { None, JunkScript, BadClip, PlayerHalted, DecoderOverflow, FlashMapDestroyed } stage = None;
  bool jammed = false, bad_clip = false, halted = false, overflow = false, map_destroyed = false;
  uint32_t script_pointer = 0;
  double script_still_for = 0;    // seconds the junk pointer hasn't moved
  uint16_t clip_rate = 0, frame_words = 0;
  int map_entries_bad = -1;       // entries disagreeing with the flash tags; -1 = table not validated yet
  uint64_t flash_writes_after_destroyed = 0;
  bool active() const { return stage != None; }
  static const char* stage_name(Stage s);
  std::string summary() const;                    // the stage, one line
  std::vector<std::string> details() const;       // every flag that is set, one line each
};

class StaticGlitchMonitor {
 public:
  static constexpr double kHaltSeconds = 5.0;
  const GlitchReport& check(FurbyMachine& m);
  const GlitchReport& report() const { return r_; }
  void reset() { *this = StaticGlitchMonitor(); }
  // Snapshot of the RAM the decoder overflow can reach (kSnapFrom..kSnapTo), refreshed on every check
  // while the firmware is healthy (table valid, no glitch flag). StaticGlitchStabiliser restores it.
  static constexpr uint32_t kSnapFrom = 0x1235, kSnapTo = 0x222A;
  bool has_snapshot() const { return !snap_.empty(); }
  const std::vector<uint16_t>& snapshot() const { return snap_; }
  double snapshot_at() const { return snap_at_; }
  uint64_t snapshot_flash_writes() const { return snap_writes_; }
  // After a repair: forget the sticky flags so the next check reports the firmware as it now is.
  void clear_flags() { bad_clip_ = overflow_ = destroyed_ = false; fails_ = 0; writes_at_destroy_ = 0; }

 private:
  GlitchReport r_;
  uint32_t last_ptr_ = 0;
  double ptr_since_ = 0;
  bool map_armed_ = false, destroyed_ = false, bad_clip_ = false, overflow_ = false;
  int zone_ = -1;  // which zone the table validated as (0 A, 1 B)
  int fails_ = 0;  // consecutive checks with the table invalid
  std::vector<uint16_t> snap_;
  double snap_at_ = 0;
  uint64_t snap_writes_ = 0;
  uint64_t writes_at_destroy_ = 0;
};

// Debug: force the static glitch. Sends the app command 13 00 21 00 00 N (N > 128, input 33 =
// names) and re-sends it once a second while the firmware drops it (it ignores actions while the
// Furby is speaking: reply 20 07). After 8 sends, or right away with `direct`, it writes the junk
// sequence pointer that command produces into 0x4E38/0x4E39 itself (values measured in the emulator,
// bonus/static-glitch.md). Done when the pointer is junk; on the static glitch guard mod ROM, done
// when the guard reports a correction instead.
class StaticGlitchForcer {
 public:
  enum class State { Idle, Sending, Done, Failed };
  static constexpr unsigned kSpecifics[] = {129, 131, 157, 159};  // those with a measured pointer
  static uint32_t junk_pointer(unsigned specific);                 // 0 if not measured
  // visual: also make the eyes break up. After the junk pointer is in (written directly), wait until the
  // speech decoder is running a clip (its stream pointer 0x0061 moves), then set its frame length 0x1047
  // to the 4085 words a junk clip produced in the traced case (bonus/static-glitch.md §6.3). The
  // firmware's own frame copy then overflows into the flash translation table, as in the natural glitch,
  // whose outcome otherwise depends on which junk clip plays. Done when the table is destroyed.
  static constexpr uint16_t kOverflowWords = 0x0FF5;
  void start(FurbyMachine& m, unsigned specific, bool direct = false, bool visual = false);
  bool visual() const { return visual_; }
  void cancel(const std::string& why) {
    if (busy()) state_ = State::Failed, status_ = why;
  }
  bool pump(FurbyMachine& m);  // call regularly; true when status() changed
  State state() const { return state_; }
  bool busy() const { return state_ == State::Sending; }
  const std::string& status() const { return status_; }

 private:
  void send(FurbyMachine& m);
  void write_pointer(FurbyMachine& m);
  State state_ = State::Idle;
  std::string status_;
  unsigned specific_ = 0, sends_ = 0, guard_seen_ = 0;
  double last_send_ = 0;
  bool wrote_ = false;
  bool visual_ = false, overflow_set_ = false;
  uint16_t stream_ref_ = 0;
  double visual_since_ = 0;
  StaticGlitchMonitor mon_;
};

// Live repair of a visual static glitch, with no reboot or watchdog reset (bonus/static-glitch.md §6.4):
//  1. RAM 0x1235..0x222A (decoder buffers, FTL block table and state, NAND page buffer: everything the
//     4085-word frame copy can reach) is put back from the monitor's last healthy snapshot;
//  2. the decoder's frame header is made sane (16000 bit/s, 20 words);
//  3. the firmware stops its own junk sequence: the entry of the sequence player F_06F9DE (called from the
//     main loop with no arguments) is patched to `goto F_06F9A9`, the firmware's full stop (clip queue,
//     speech decoder and sound off, player parked on the F000 idle word at 0x09CAC9). The original words go
//     back as soon as the player is parked, so it runs exactly once, in a normal main-loop tick.
// Flash writes between the snapshot and the repair can't be undone: report them as a warning.
class StaticGlitchStabiliser {
 public:
  enum class State { Idle, Stopping, Done, Failed };
  static constexpr uint32_t kPlayer = 0x06F9DE, kStop = 0x06F9A9, kIdleScript = 0x0009CAC9;
  bool start(FurbyMachine& m, StaticGlitchMonitor& mon);
  bool pump(FurbyMachine& m, StaticGlitchMonitor& mon);  // true when status() changed
  State state() const { return state_; }
  bool busy() const { return state_ == State::Stopping; }
  const std::string& status() const { return status_; }

 private:
  void unpatch(FurbyMachine& m);
  State state_ = State::Idle;
  std::string status_;
  uint16_t saved_[2] = {0, 0};
  bool patched_ = false;
  double started_ = 0;
  uint64_t lost_writes_ = 0;
};

}  // namespace furby
