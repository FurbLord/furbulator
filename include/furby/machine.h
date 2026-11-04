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

#include "furby/bma222e.h"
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
  BootRomHle::Report boot() { return rom.run(soc); }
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
  PanelTap panel_tap{*this};

  // Sleep mask on the J5 connector (inferred from the firmware, F_080C80 / table 0x09C849):
  // IOE15 reads high while a mask is fitted; the firmware then drives IOA14 / IOA15 in turn and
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
  bool off_ = false;
  double off_at_ = 0;
};

}  // namespace furby
