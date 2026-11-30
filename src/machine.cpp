#include "furby/machine.h"
#include "furby/rom_pack.h"
#include "furby/fat32.h"
#include "furby/gp_ftl.h"

#include <cstdio>

#include <algorithm>
#include <fstream>
#include <iterator>
#include <vector>

namespace furby {

namespace {
// The firmware's mask table (0x09C849, 8 x {reading A, reading B, personality, result}); a
// reading matches when its top byte is within +-2 of the entry's.
constexpr uint16_t kMaskReading[8][2] = {{0x1C00, 0xA100}, {0x3800, 0xA100}, {0x6200, 0xA000},
                                         {0x8000, 0x9F00}, {0x9B00, 0x9B00}, {0xB100, 0x9700},
                                         {0xC700, 0x9400}, {0xE300, 0x9100}};
}  // namespace


FurbyMachine::FurbyMachine(const MachineConfig& c)
    : cfg(c),
      dma(soc.bus()),
      spic(gpio),
      timers(soc.io()),
      intc(soc.cpu(), timers),
      video_irq(c.video_hz),
      video_dma(soc.bus(), video_irq),
      video_mem(soc.io()),
      renderer(soc.bus(), soc.io(), video_mem) {
  if (cfg.sdram_cs >= 0 && cfg.sdram_cs < 5) soc.ext().attach(unsigned(cfg.sdram_cs), &sdram, "SDRAM EM639165");
  soc.boot_pins.ioe15 = cfg.usb;
  soc.io().forced_reads = cfg.forced_reads;
  // Sleep mask detect (F_080C80): the firmware drives IOB15 high, makes IOE15 a pulled-down input, waits,
  // and reads IOE15. A fitted mask links the two, so IOE15 only reads high while IOB15 powers it. At reset
  // every pin is an input, so the boot ROM's IOE15 strap read (USB service loop if high) sees it low.
  {
    auto prev = gpio.on_change;
    gpio.on_change = [this, prev](unsigned port, uint16_t b, uint16_t a) {
      if (prev) prev(port, b, a);
      if (port == 1) update_mask_detect();
    };
  }
  soc.io().add_handler(&nfc);
  soc.io().add_handler(&dma);
  // DMA external request lines (sibling P_DMA_SS sources). Transfers complete instantly
  // here, so SPI TX requests only while the RX FIFO has room: on hardware the SPI shifts
  // far slower than the CPU sets up the paired RX channel, so the FIFO doesn't overflow.
  dma.request = [this](unsigned source) {
    switch (source) {
      case 0x9: return spic.enabled() && spic.rx_level() < 8;  // SPI TX
      case 0xA: return spic.rx_level() > 0;                    // SPI RX
      default: return false;  // other request sources are not modelled
    }
  };
  soc.io().add_handler(&gpio);
  spic.idle_miso = cfg.spi_idle;
  soc.io().add_handler(&spic);
  soc.io().add_handler(&timers);
  soc.io().add_handler(&wdt);
  soc.io().add_handler(&intc);
  soc.io().add_handler(&rtc);
  intc.rtc = &rtc;
  dac.fallback_hz = cfg.dac_hz;
  soc.io().add_handler(&dac);
  intc.audio_flags = [this] { return dac.status1_bits(); };
  intc.audio_irq = [this] { return dac.irq_bits(); };
  soc.io().add_handler(&adc);
  intc.adc_flags = [this] { return adc.status1_bits(); };
  intc.adc_irq = [this] { return adc.irq_bits(); };
  adc.linein = [this](unsigned ch) -> uint16_t {
    if (sleep_mask_ < 0 || ch != 0) return 0x8000;
    // The firmware drives one mask line low at a time (F_080C80): IOA14 -> reading A,
    // IOA15 -> reading B. With neither driven it only checks for a non-zero reading; full
    // scale there is a guess (no current through the resistor chain).
    const uint16_t d = gpio.dir(0) & 0xC000;
    if (d == 0x4000) return kMaskReading[sleep_mask_][0];
    if (d == 0x8000) return kMaskReading[sleep_mask_][1];
    return 0xFFF0;
  };
  timers.on_overflow = [this](unsigned t) {
    if (t == 2) adc.auto_sample();  // Timer C clocks the ADC auto-sample (inferred, gpl_adc.h)
  };
  // Default orientation: upright = gravity reading -1 g on Y. Read off the firmware's own LCD
  // debug page (BLE command DB, "Or=" line): -Y Upright, +Y Upsidedown, +X LyingDownLeft,
  // -X LyingDownRight, +Z LyingDownBack, -Z LyingDownFace. (An earlier guess of +Y was wrong.)
  accel.set_g(0.0, -1.0, 0.0);
  daughter.clock = [this] { return seconds(); };  // cam motor timing
  if (!cfg.no_mame) {  // MAME-derived, not documented
    soc.io().add_observer(&panel_tap);  // sees video-DMA writes before they're handled
    soc.io().add_handler(&video_mem);
    soc.io().add_handler(&cache_ctrl);
    soc.io().add_handler(&video_irq);
    soc.io().add_handler(&video_dma);
    intc.video_pending = [this] { return video_irq.irq(); };
  }
  // Before an I/O access the time-driven peripherals are brought up to date, and after the
  // instruction the interrupt lines are recomputed (sync). Writes always get both (they can
  // reconfigure anything). For reads, exactness only needs:
  //  * catch-up for registers whose value changes continuously with time: the timer
  //    up-counters and the DAC FIFO level. Every other time-driven change (timer/RTC/DAC/
  //    ADC/video flags, RTC counters, ADC samples) happens at a scheduled event, where the
  //    event budget already syncs on exactly that instruction;
  //  * a sync afterwards for reads with side effects on interrupt or DMA state: the SPI RX
  //    pop (feeds DMA requests) and the ADC FIFO pop (clears ASIF in DMA mode).
  // All other reads (GPIO, NAND data, status registers...) need neither.
  soc.io().before_access = [this](uint16_t a, bool write) {
    if (write) {
      catch_up();
      io_touched_ = true;
      return;
    }
    if (a == 0x78C4 || a == 0x78CC || a == 0x78D4 || a == 0x78DC || a == 0x78F2 || a == 0x78FA) catch_up();
    if (a == 0x7944 || a == 0x7964) io_touched_ = true;
  };

}

void FurbyMachine::catch_up() {
  if (!pending_) return;
  const uint32_t hz = timers.sysclk_hz();
  time_s_ += double(pending_) / double(hz);
  timers.advance(pending_);
  wdt.advance(pending_, hz);
  rtc.advance(pending_, hz);
  dac.advance(pending_, hz);
  if (!cfg.no_mame) video_irq.advance(pending_, hz);
  pending_ = 0;
}

void FurbyMachine::sync() {
  ++syncs;
  if (io_touched_) ++io_syncs;
  catch_up();
  if (wdt.pending() != GplWatchdog::Reset::None) {
    const std::string why = wdt.reason;
    chip_reset(wdt.take_reset(), why);
  }
  if (dma.external_active()) dma.service();
  intc.update();
  const uint32_t hz = timers.sysclk_hz();
  budget_ = std::min({timers.cycles_to_event(), rtc.cycles_to_event(hz), dac.cycles_to_event(hz),
                      wdt.cycles_to_event(hz)});
  if (!cfg.no_mame) budget_ = std::min(budget_, video_irq.cycles_to_event(hz));
  io_touched_ = false;
}

bool FurbyMachine::nand_file_size(const std::string& path, uint32_t* size) const {
  if (!rom.nand) return false;
  const auto vol = GpFtl::rebuild(nand.image(), NandTc58bvg0s3::kImageSize, nullptr);
  Fat32 fat;
  std::string e;
  std::vector<uint8_t> d;
  if (!fat.open(&vol, &e) || !fat.read(path, &d, &e)) return false;
  *size = uint32_t(d.size());
  return true;
}

std::function<bool(uint32_t, std::string*)> FurbyMachine::staged_firmware_check() const {
  return [this](uint32_t want, std::string* why) {
    uint32_t have = 0;
    if (!nand_file_size("/Downloads/DLCCode.bin", &have)) return *why = "the file is missing", false;
    if (have != want) return *why = std::to_string(have) + " of " + std::to_string(want) + " bytes", false;
    return true;
  };
}

void FurbyMachine::select_boot_image() {
  if (!rom.spi || !rom.nand) return;
  if (spi_original_.empty()) spi_original_ = spi.data();  // first boot: the flash as set up
  std::vector<uint8_t> want = spi_original_;
  bool update = false;
  std::string note = "boot flash image";
  if (cfg.fw_update_model) {
    const auto vol = GpFtl::rebuild(nand.image(), NandTc58bvg0s3::kImageSize, nullptr);
    Fat32 fat;
    std::string e;
    std::vector<uint8_t> flag, code;
    if (fat.open(&vol, &e) && fat.read("/Downloads/Flags.bin", &flag, &e) && !flag.empty() && flag[0] == 'P') {
      static const char kHdr[] = "PGpssiipps";  // "GPspispisp" as words
      if (!fat.read("/Downloads/DLCCode.bin", &code, &e) || code.size() < 0x40 || code.size() > want.size() ||
          !std::equal(kHdr, kHdr + 10, code.begin())) {
        note = "Flags.bin is set but A:\\Downloads\\DLCCode.bin is missing or not a boot image: boot flash image";
      } else {
        std::copy(code.begin(), code.end(), want.begin());
        update = true;
        char b[160];
        std::snprintf(b, sizeof b, "staged firmware update A:\\Downloads\\DLCCode.bin (%zu bytes, emulator model)", code.size());
        note = b;
      }
    }
  }
  if (spi.data() != want) spi.data() = want;
  booted_update_ = update;
  boot_image_note = note;
}

void FurbyMachine::chip_reset(GplWatchdog::Reset kind, const std::string& reason) {
  if (kind == GplWatchdog::Reset::None) return;
  catch_up();
  if (kind == GplWatchdog::Reset::System) {
    uint16_t before[GplGpio::kPorts], dir_before[GplGpio::kPorts];
    for (unsigned p = 0; p < GplGpio::kPorts; ++p) before[p] = gpio.pins(p), dir_before[p] = gpio.dir(p);
    soc.io().reset();  // register latches (P_Clock_Ctrl back to 12 MHz, MCS layout, bank switch)
    soc.bus().invalidate_fast();
    gpio.reset_registers();
    if (gpio.on_change)  // chip selects and other listeners see the pins go back to inputs
      for (unsigned p = 0; p < GplGpio::kPorts; ++p)
        if (gpio.pins(p) != before[p] || gpio.dir(p) != dir_before[p]) gpio.on_change(p, before[p], gpio.pins(p));
    timers.reset();
    intc.reset();
    rtc.reset();
    dac.reset();
    adc.reset();
    dma.reset();
    nfc.reset();
    spic.reset();
    wdt.system_reset();
    cache_ctrl.reset();
    video_irq.reset();
    video_dma.reset();
    // Kept: SRAM and palette RAM [SIB 25.9]; sprite RAM too (its reset state isn't documented and
    // the firmware rewrites it before use).
  }
  held_ = false;
  select_boot_image();  // the NAND may have changed (a firmware DLC staged or removed)
  if (hle_boot_) {
    const bool ioe15_high = gpio.pins(4) & 0x8000;  // as the ROM's reset code reads it (0x7880 bit 15)
    if (kind == GplWatchdog::Reset::Cpu && ioe15_high) {
      soc.cpu().reset();
      held_ = true;  // the real ROM sits in its USB service loop; only a reset gets it out
    } else {
      const bool pin = soc.boot_pins.ioe15;
      soc.boot_pins.ioe15 = ioe15_high;
      const auto rep = rom.run(soc);  // the HLE boot resets the register latches itself
      soc.boot_pins.ioe15 = pin;
      held_ = rep.outcome != BootRomHle::Outcome::Booted;  // USB loop / halt: the CPU waits for a reset
    }
  } else {
    soc.cpu().reset();  // the internal ROM's reset code reads P_Reset_Flag (0xF046) and boots again
  }
  io_touched_ = true;
  resets.push_back({seconds(), kind, reason});
  if (on_reset) on_reset(resets.back());
}

bool PanelTap::io_write(uint16_t a, uint16_t v) {
  const bool frame_start = a == 0x707E || a == 0x7070 || a == 0x7071 || a == 0x7072;
  if (deferred && pending_ >= 0 && (frame_start || (a == 0x705B && v == 0x2C))) {
    m_.capture_eye(unsigned(pending_));
    pending_ = -1;
  }
  if (a == 0x705B && v == 0x2C) {  // ST7735S RAMWR: the engine's frame goes to the selected panel
    const uint16_t c = m_.gpio.pins(2);
    const bool sel5 = !(c & (1u << 5)), sel9 = !(c & (1u << 9));
    if (sel5 != sel9) {
      if (deferred) pending_ = sel5 ? 0 : 1;
      else m_.capture_eye(sel5 ? 0 : 1);
    }
  }
  return false;  // the register itself is still latched
}

void FurbyMachine::capture_eye(unsigned panel) {
  unsigned w, h;
  const auto px = renderer.render(&w, &h);
  unsigned x0 = soc.io().peek(0x706C), y0 = soc.io().peek(0x706E);
  if (x0 + kEyeSize > w) x0 = 0;
  if (y0 + kEyeSize > h) y0 = 0;
  for (unsigned y = 0; y < kEyeSize; ++y)
    for (unsigned x = 0; x < kEyeSize; ++x) eye[panel][y * kEyeSize + x] = px[size_t(y0 + y) * w + x0 + x];
  ++eye_commits[panel];
  if (on_eye) on_eye(panel, eye[panel]);
}

FurbyMachine::VisGuard FurbyMachine::vis_guard() {
  VisGuard g;
  auto quiet = std::move(soc.bus().on_unmapped);  // may be unmapped before the boot code sets up the chip selects
  soc.bus().on_unmapped = nullptr;
  struct Restore {
    Bus& bus;
    std::function<void(const UnmappedAccess&)>& saved;
    ~Restore() { bus.on_unmapped = std::move(saved); }
  } restore{soc.bus(), quiet};
  auto rd = [&](uint32_t a) { return soc.bus().read(a); };
  for (uint32_t at = 0x0C0000; at < 0x0C0400; at += 0x100) {
    if (rd(at) != 'V' || rd(at + 1) != 'G' || rd(at + 2) != 'R' || rd(at + 3) != 'D') continue;
    g.present = true;
    g.version = rd(at + 4);
    g.rate_fixes = rd(at + 5);
    g.len_fixes = rd(at + 6);
    g.last_rate = rd(at + 7);
    g.last_len = rd(at + 8);
    break;
  }
  return g;
}

FurbyMachine::SgGuard FurbyMachine::sg_guard() {
  SgGuard g;
  constexpr uint32_t kAt = 0x0C0000;
  // Read quietly: before the boot code sets up the chip selects this address may be unmapped.
  auto quiet = std::move(soc.bus().on_unmapped);
  soc.bus().on_unmapped = nullptr;
  auto rd = [&](uint32_t a) { return soc.bus().read(a); };
  struct Restore {
    Bus& bus;
    std::function<void(const UnmappedAccess&)>& saved;
    ~Restore() { bus.on_unmapped = std::move(saved); }
  } restore{soc.bus(), quiet};
  if (rd(kAt) != 'S' || rd(kAt + 1) != 'G' || rd(kAt + 2) != 'G' || rd(kAt + 3) != 'D') return g;
  g.present = true;
  g.version = rd(kAt + 4);
  g.error = rd(kAt + 5);
  g.fixes = rd(kAt + 6);
  g.guard_fixes = rd(kAt + 7);
  g.last_ptr = uint32_t(rd(kAt + 8)) | uint32_t(rd(kAt + 9)) << 16;
  return g;
}

uint32_t StaticGlitchForcer::junk_pointer(unsigned specific) {
  switch (specific) {  // F_06FD8D's result for clip 0x47A + N (bonus/static-glitch.md, section 5.3)
    case 129: return 0xF00001A6;
    case 131: return 0xF000049F;
    case 157: return 0xF00000FF;
    case 159: return 0xF000024F;
    default: return 0;
  }
}

void StaticGlitchForcer::start(FurbyMachine& m, unsigned specific, bool direct, bool visual) {
  specific_ = specific;
  sends_ = 0;
  wrote_ = false;
  visual_ = visual;
  overflow_set_ = false;
  if (visual) {
    if (!junk_pointer(specific)) specific_ = 157;  // the visual path needs a measured pointer
    direct = true;
    mon_.reset();
    mon_.check(m);  // arms the flash-map check before anything breaks
    visual_since_ = m.seconds();
    stream_ref_ = m.soc.sram().words()[0x0061];
  }
  const auto g = m.sg_guard();
  guard_seen_ = g.present ? unsigned(g.fixes + g.guard_fixes) : 0;
  if (m.powered_off()) {
    state_ = State::Failed;
    status_ = "the Furby is off: wake it first";
    return;
  }
  state_ = State::Sending;
  if (direct && junk_pointer(specific)) write_pointer(m);
  else send(m);
}

void StaticGlitchForcer::send(FurbyMachine& m) {
  m.nrf.queue_app_write({0x13, 0x00, 0x21, 0x00, 0x00, uint8_t(specific_)});
  m.sync();
  last_send_ = m.seconds();
  ++sends_;
  char b[96];
  std::snprintf(b, sizeof b, "sent 13 00 21 00 00 %02X (name %u), attempt %u", specific_, specific_, sends_);
  status_ = b;
}

void StaticGlitchForcer::write_pointer(FurbyMachine& m) {
  const uint32_t p = junk_pointer(specific_);
  auto& w = m.soc.sram().words();
  w[0x4E38] = uint16_t(p);
  w[0x4E39] = uint16_t(p >> 16);
  m.request_sync();
  wrote_ = true;
  last_send_ = m.seconds();
  char b[96];
  std::snprintf(b, sizeof b, "wrote junk pointer %08X (name %u) to 0x4E38", p, specific_);
  status_ = b;
}

bool StaticGlitchForcer::pump(FurbyMachine& m) {
  if (state_ != State::Sending) return false;
  char b[160];
  const auto g = m.sg_guard();
  if (g.present && unsigned(g.fixes + g.guard_fixes) != guard_seen_) {
    state_ = State::Done;
    std::snprintf(b, sizeof b, "the static glitch guard (mod ROM) corrected it: %s, pointer %08X",
                  g.error == 2 ? "SG-02, halted" : "SG-01", g.last_ptr);
    status_ = b;
    return true;
  }
  if (visual_) {
    auto& w = m.soc.sram().words();
    bool changed = false;
    if (!m.static_glitch_active() && !overflow_set_) write_pointer(m);  // a new sequence replaced it: again
    // A clip is decoding (its stream pointer moved): set the frame length so the next frame copy overflows.
    // Re-applied while the table holds out: a clip's set-up (0x056280) writes the real length back.
    if (w[0x0061] != stream_ref_ && w[0x1047] <= 20) {
      stream_ref_ = w[0x0061];
      w[0x1047] = kOverflowWords;
      changed = !overflow_set_;
      overflow_set_ = true;
    }
    if (changed) {
      std::snprintf(b, sizeof b, "decoder running a clip: frame length set to %u words (overflow); script pointer %08X",
                    unsigned(kOverflowWords), m.sequence_pointer());
      status_ = b;
    }
    const auto& r = mon_.check(m);
    if (r.map_destroyed) {
      state_ = State::Done;
      std::snprintf(b, sizeof b, "visual static: the decoder overflow destroyed the flash map (%d entries wrong)",
                    r.map_entries_bad);
      status_ = b;
      return true;
    }
    if (m.seconds() - visual_since_ > 10) {
      state_ = State::Failed;
      status_ = overflow_set_ ? "the overflow did not reach the flash map" : "the speech decoder never ran a clip";
      return true;
    }
    if (m.powered_off()) {
      state_ = State::Failed;
      status_ = "the Furby switched off";
      return true;
    }
    if (!overflow_set_) {
      const std::string s = "junk pointer in; waiting for the speech decoder to run a clip";
      changed |= status_ != s;
      status_ = s;
    }
    return changed;
  }
  if (m.static_glitch_active()) {
    state_ = State::Done;
    std::snprintf(b, sizeof b, "static glitch active: sequence pointer %08X (%s)", m.sequence_pointer(),
                  wrote_ ? "written directly" : (std::to_string(sends_) + (sends_ == 1 ? " send" : " sends")).c_str());
    status_ = b;
    return true;
  }
  if (m.powered_off()) {
    state_ = State::Failed;
    status_ = "the Furby switched off";
    return true;
  }
  if (m.seconds() - last_send_ < 1.0) return false;
  if (sends_ < 8 && !wrote_) {
    send(m);
    return true;
  }
  if (!wrote_ && junk_pointer(specific_)) {
    write_pointer(m);
    return true;
  }
  state_ = State::Failed;
  status_ = wrote_ ? "the junk pointer did not stay (the firmware replaced it)" : "the firmware kept ignoring the command";
  return true;
}

const char* FurbyMachine::personality_name(uint16_t personality) {
  // F_0864E5 indexes the asset table at 0x097766 + (personality + 2) * 26.
  // Each row starts with a path to that personality's .PAL file.
  static const char* const kNames[] = {"Base", "DJ", "Princess", "Ninja", "Pirate", "Cat", "Popstar", "DLC"};
  return personality < 8 ? kNames[personality] : "?";
}

const char* FurbyMachine::sleep_mask_name(int entry) {
  if (entry == 0) return "sleep";
  if (entry == 1) return "sleep (2nd reading)";
  // The ADC mask table at 0x09C849 maps entries 2..7 to IDs 6..1.
  return entry >= 2 && entry < 8 ? personality_name(uint16_t(8 - entry)) : "none";
}

void FurbyMachine::set_sleep_mask(int entry) {
  sleep_mask_ = entry >= 0 && entry < 8 ? entry : -1;
  update_mask_detect();
  request_sync();
}

void FurbyMachine::update_mask_detect() {
  // IOE15 reads high when a mask is fitted and IOB15 is an output driven high (F_089877 mode 7 =
  // dir 1, attrib 1, buffer 1); otherwise the pin is left to its own pull / output state.
  const bool powered = (gpio.dir(1) & 0x8000) && (gpio.pins(1) & 0x8000);
  const bool high = sleep_mask_ >= 0 && powered;
  if (high == mask_detect_driven_) return;
  mask_detect_driven_ = high;
  if (high) gpio.drive_input(4, 0x8000, 0x8000);
  else gpio.release_input(4, 0x8000);
}

bool FurbyMachine::setup(std::string* err) {
  if (!cfg.mic_wav.empty()) {
    std::ifstream f(cfg.mic_wav, std::ios::binary);
    std::vector<uint8_t> b((std::istreambuf_iterator<char>(f)), {});
    auto u16 = [&](size_t o) { return unsigned(b[o] | (b[o + 1] << 8)); };
    auto u32 = [&](size_t o) { return unsigned(u16(o) | (u16(o + 2) << 16)); };
    if (b.size() < 44 || std::string(b.begin(), b.begin() + 4) != "RIFF") {
      *err = "not a WAV file: " + cfg.mic_wav;
      return false;
    }
    unsigned ch = 1, bits = 16;
    size_t p = 12;
    while (p + 8 <= b.size()) {
      const std::string id(b.begin() + long(p), b.begin() + long(p) + 4);
      const size_t len = u32(p + 4);
      if (id == "fmt ") {
        ch = u16(p + 10);
        mic_rate = u32(p + 12);
        bits = u16(p + 22);
      } else if (id == "data") {
        if (bits != 16 || !ch || !mic_rate) {
          *err = "mic WAV must be 16-bit PCM: " + cfg.mic_wav;
          return false;
        }
        for (size_t o = p + 8; o + 2 * ch <= std::min(b.size(), p + 8 + len); o += 2 * ch)
          mic_pcm.push_back(int16_t(u16(o)));  // first channel
        break;
      }
      p += 8 + len + (len & 1);
    }
    if (mic_pcm.empty()) {
      *err = "no audio data in " + cfg.mic_wav;
      return false;
    }
    adc.mic = [this] {
      const size_t i = size_t(seconds() * mic_rate) % mic_pcm.size();
      return uint16_t(mic_pcm[i] ^ 0x8000);  // signed PCM -> offset binary
    };
  }
  // Media: a ROM pack supplies defaults; explicit file paths override its sections.
  rompack::Pack pack;
  if (!cfg.pack_path.empty() && !rompack::read(cfg.pack_path, &pack, err)) return false;
  auto file = [](const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    return std::vector<uint8_t>((std::istreambuf_iterator<char>(f)), {});
  };
  const bool pack_spi = cfg.spi_path.empty() && cfg.spi_image.empty();
  if (!cfg.rom_path.empty() || pack.find(rompack::Section::InternalRom)) {
    const std::vector<uint8_t> b = !cfg.rom_path.empty() ? file(cfg.rom_path) : *pack.find(rompack::Section::InternalRom);
    const std::string src = !cfg.rom_path.empty() ? cfg.rom_path : cfg.pack_path;
    if (b.size() != 2 * GplInternalRom::kWords) {
      *err = "internal ROM image must be 131072 bytes (0x008000-0x017FFF): " + src;
      return false;
    }
    std::vector<uint16_t> w(GplInternalRom::kWords);
    for (size_t i = 0; i < w.size(); ++i) w[i] = uint16_t(b[2 * i] | (b[2 * i + 1] << 8));
    if (!soc.map_internal_rom(w)) {
      *err = "internal ROM could not be mapped";
      return false;
    }
  }
  if (!cfg.nand_path.empty() || pack.find(rompack::Section::Nand)) {
    if (!cfg.nand_path.empty() ? !nand.load(cfg.nand_path, err) : !nand.load(*pack.find(rompack::Section::Nand), err))
      return false;
    rom.nand = &nand;
    nfc.attach(&nand);
  }
  const std::vector<uint8_t>* pack_dump = pack_spi ? pack.find(rompack::Section::SpiDump) : nullptr;
  const std::vector<uint8_t>* pack_img = pack_spi ? pack.find(rompack::Section::SpiImage) : nullptr;
  if (!cfg.spi_path.empty() || pack_dump) {
    if (!cfg.spi_path.empty() ? !spi.load(cfg.spi_path, err) : !spi.load(*pack_dump, err)) return false;
    rom.spi = &spi;
  } else if (!cfg.spi_image.empty() || pack_img) {
    // Assumption made explicit: SPI NOR holds this image from offset 0, rest erased.
    const std::vector<uint8_t> img = !cfg.spi_image.empty() ? file(cfg.spi_image) : *pack_img;
    if (img.empty() || img.size() > SpiGpr25l081b::kSize) {
      *err = "cannot use " + (cfg.spi_image.empty() ? cfg.pack_path : cfg.spi_image) + " as SPI image";
      return false;
    }
    std::copy(img.begin(), img.end(), spi.data().begin());
    rom.spi = &spi;
    spi_synth_bytes = img.size();
  }
  // SPI flash chip select: IOB4. The code reference puts the SPI boot interface on
  // IOB[7..4] and the internal ROM drives IOB4 as CS# around its flash commands (0xFC4F..).
  // The firmware instead toggles IOE15 (F_077FF9/F_077FE9, RDSR wait F_078152) and keeps
  // IOB4 high. IOE15 can't be the flash's only CS# (it is the USB-download strap and is low
  // at reset), so its exact role is unresolved; the flash also answers on IOE15 while
  // IOE15 is driven as an output. IOB11 = nRF CS#, IOC11 = nRF data-ready (nordic_spi_link.h).
  // IOB10 = BMA222E accelerometer (chip ID 0xF8 checked by the firmware at 0x0829C1).
  nrf.on_ready_change = [this](bool r) { gpio.drive_input(2, 0x0800, r ? 0x0800 : 0); };
  nrf.on_power_off = [this] {
    if (!off_) off_at_ = seconds();
    off_ = true;
  };
  gpio.drive_input(2, 0x0800, 0);
  // Only while IOB11 is driven: the boot ROM's flash reads happen with IOB11 still an input.
  spic.attach(1, 11, &nrf, "nRF51822 link (CS# = IOB11, inferred)", true);
  if (rom.spi) {
    spic.attach(1, 4, rom.spi, "SPI NOR (CS# = IOB4: boot ROM, code reference)");
    spic.attach(4, 15, rom.spi, "SPI NOR via IOE15 (firmware usage, role unresolved)", true);
  }
  if (cfg.accel) spic.attach(1, 10, &accel, "BMA222E accelerometer (CS# = IOB10)", true);
  return true;
}

uint64_t FurbyMachine::run(uint64_t n) {
  if (off_) return 0;
  // Same instruction-by-instruction behaviour as step(), but the CPU runs batches that end
  // exactly where step() would sync: when the event budget is used up, or right after an
  // instruction that touched I/O.
  const uint64_t c = uint64_t(cfg.cpi);
  uint64_t i = 0;
  while (i < n && !off_) {
    if (io_touched_ || pending_ >= budget_) sync();
    if (held_) {  // CPU parked (HLE USB loop): time runs to the next event, nothing executes
      const uint64_t left = budget_ > pending_ ? (budget_ - pending_ + c - 1) / c : 1;
      const uint64_t k = std::min<uint64_t>(n - i, std::max<uint64_t>(left, 1));
      pending_ += k * c;
      elapsed += k * c;
      i += k;
      continue;
    }
    const uint64_t left = budget_ > pending_ ? (budget_ - pending_ + c - 1) / c : 1;
    const uint64_t want = std::min<uint64_t>(n - i, std::max<uint64_t>(left, 1));
    const uint64_t done = soc.cpu().run_batch(want, &io_touched_, c, &pending_, &elapsed);
    i += done;
    if (done < want && !io_touched_) break;  // trap
  }
  if (io_touched_ || pending_ >= budget_) sync();
  return i;
}

bool FurbyMachine::step() {
  if (off_) return false;
  if (held_) {
    pending_ += uint64_t(cfg.cpi);
    elapsed += uint64_t(cfg.cpi);
    if (pending_ >= budget_) sync();
    return true;
  }
  if (soc.cpu().step() == Unsp::Status::Trap) return false;
  const uint64_t c = uint64_t(cfg.cpi);
  pending_ += c;
  elapsed += c;
  if (io_touched_ || pending_ >= budget_) sync();
  return true;
}

}  // namespace furby

namespace furby {

const char* GlitchReport::stage_name(Stage s) {
  switch (s) {
    case None: return "none";
    case JunkScript: return "junk script";
    case PlayerHalted: return "player halted";
    case BadClip: return "bad clip";
    case DecoderOverflow: return "decoder overflow";
    case FlashMapDestroyed: return "flash map destroyed";
  }
  return "?";
}

std::string GlitchReport::summary() const {
  char b[320];
  switch (stage) {
    case None: return "no static glitch";
    case JunkScript:
      std::snprintf(b, sizeof b, "junk script pointer %08X: actions are jammed until a reboot", script_pointer);
      break;
    case BadClip:
      std::snprintf(b, sizeof b, "junk script; the speech decoder played a junk clip (rate word %04X): garbled sound", clip_rate);
      break;
    case PlayerHalted:
      std::snprintf(b, sizeof b, "sequence player halted on junk pointer %08X for %.0f s: no action will end", script_pointer,
                    script_still_for);
      break;
    case DecoderOverflow:
      std::snprintf(b, sizeof b, "speech decoder overflow (%u-word frame, max 20): RAM from 0x1235 overwritten", frame_words);
      break;
    case FlashMapDestroyed:
      std::snprintf(b, sizeof b, "flash translation table in RAM destroyed (%d entries wrong): file reads hit the wrong "
                    "blocks (eye static)%s", map_entries_bad,
                    flash_writes_after_destroyed ? "; THE FLASH HAS BEEN WRITTEN SINCE: damage may persist" : "");
      break;
  }
  return b;
}

std::vector<std::string> GlitchReport::details() const {
  std::vector<std::string> v;
  char b[200];
  if (jammed) {
    std::snprintf(b, sizeof b, "Junk script pointer %08X%s", script_pointer,
                  halted ? "" : " (still moving: the player is reading junk as steps)");
    v.push_back(b);
  }
  if (halted) {
    std::snprintf(b, sizeof b, "Player halted: the pointer hasn't moved for %.0f s, no action will end", script_still_for);
    v.push_back(b);
  }
  if (bad_clip) v.push_back("A junk sound clip was decoded (bit-rate word not 16000/12000/9600)");
  if (overflow) {
    std::snprintf(b, sizeof b, "Decoder frame copy overflowed (%u words into a 20-word buffer at 0x1235)", frame_words);
    v.push_back(b);
  }
  if (map_destroyed) {
    std::snprintf(b, sizeof b, "Flash translation table at 0x1600 destroyed: %d entries disagree with the flash", map_entries_bad);
    v.push_back(b);
  }
  if (flash_writes_after_destroyed) {
    std::snprintf(b, sizeof b, "%llu flash writes since the table broke: the damage may survive a reboot",
                  (unsigned long long)flash_writes_after_destroyed);
    v.push_back(b);
  }
  return v;
}

const GlitchReport& StaticGlitchMonitor::check(FurbyMachine& m) {
  const auto& w = m.soc.sram().words();
  const double now = m.seconds();
  GlitchReport r;
  // The sequence player's script pointer (live).
  r.script_pointer = m.sequence_pointer();
  r.jammed = (r.script_pointer >> 16) > 0x03FF;
  if (r.script_pointer != last_ptr_) last_ptr_ = r.script_pointer, ptr_since_ = now;
  r.script_still_for = r.jammed ? now - ptr_since_ : 0;
  r.halted = r.jammed && r.script_still_for >= kHaltSeconds;
  // The speech decoder's header (0x056280): bit rate and frame length (sticky once seen).
  r.clip_rate = w[0x103E];
  r.frame_words = w[0x1047];
  if (!(r.clip_rate == 0 || r.clip_rate == 16000 || r.clip_rate == 12000 || r.clip_rate == 9600)) bad_clip_ = true;
  // On the no-visual-glitch mod ROM the copy clamps a bad length to 20 words, so a large value isn't an overflow.
  if (r.frame_words > 20 && !m.vis_guard().present) overflow_ = true;
  r.bad_clip = bad_clip_;
  r.overflow = overflow_;
  // The FTL block table at 0x1600 against the flash's own tags (spare byte 0 = FF, bytes 2..3 = logical block).
  if (m.rom.nand) {
    const uint8_t* nand = m.nand.image();
    auto agree = [&](unsigned entries, unsigned zone_base) {
      unsigned good = 0;
      for (unsigned k = 0; k < entries; ++k) {
        const unsigned pb = w[0x1600 + k] + zone_base;
        if (pb >= NandTc58bvg0s3::kBlocks) continue;
        const uint8_t* o = nand + size_t(pb) * NandTc58bvg0s3::kPagesPerBlock * NandTc58bvg0s3::kPageSize + NandTc58bvg0s3::kMain;
        good += o[0] == 0xFF && unsigned(o[2] | o[3] << 8) == k;
      }
      return good;
    };
    // Zone B's table appears with zone-relative entries and with absolute block numbers (the firmware swaps
    // it into this buffer while it writes zone-B files, e.g. the DLC slots at start-up).
    const unsigned a = agree(512, 0), bz = std::max(agree(360, 576), agree(360, 0));
    const bool valid_a = a >= 480, valid_b = bz >= 340;
    if (valid_a) zone_ = 0;
    else if (valid_b) zone_ = 1;
    if (valid_a || valid_b) map_armed_ = true;
    if (map_armed_) r.map_entries_bad = zone_ == 1 ? int(360 - bz) : int(512 - a);
    // Two failed checks in a row: a single one can land mid-swap while the firmware copies a table in.
    fails_ = map_armed_ && !valid_a && !valid_b ? fails_ + 1 : 0;
    r.map_destroyed = fails_ >= 2;
    if (r.map_destroyed && !destroyed_) destroyed_ = true, writes_at_destroy_ = m.nand.pages_programmed + m.nand.blocks_erased;
    if (destroyed_) r.flash_writes_after_destroyed = m.nand.pages_programmed + m.nand.blocks_erased - writes_at_destroy_;
  }
  using S = GlitchReport;
  r.stage = r.map_destroyed ? S::FlashMapDestroyed
          : r.overflow      ? S::DecoderOverflow
          : r.halted        ? S::PlayerHalted
          : r.bad_clip && r.jammed ? S::BadClip
          : r.jammed        ? S::JunkScript
                            : S::None;
  // Keep a snapshot of the overflow range while everything is healthy.
  if (map_armed_ && fails_ == 0 && !r.jammed && !bad_clip_ && !overflow_ && !destroyed_) {
    snap_.assign(w.begin() + kSnapFrom, w.begin() + kSnapTo + 1);
    snap_at_ = now;
    snap_writes_ = m.nand.pages_programmed + m.nand.blocks_erased;
  }
  r_ = r;
  return r_;
}

bool StaticGlitchStabiliser::start(FurbyMachine& m, StaticGlitchMonitor& mon) {
  char b[200];
  if (state_ == State::Stopping) return false;
  if (m.powered_off()) return state_ = State::Failed, status_ = "the Furby is off", true;
  if (!mon.has_snapshot()) return state_ = State::Failed, status_ = "no healthy snapshot yet (the monitor needs one check of a working Furby)", true;
  auto& w = m.soc.sram().words();
  // 1. the overflow range back from the last healthy snapshot
  const auto& snap = mon.snapshot();
  std::copy(snap.begin(), snap.end(), w.begin() + StaticGlitchMonitor::kSnapFrom);
  lost_writes_ = m.nand.pages_programmed + m.nand.blocks_erased - mon.snapshot_flash_writes();
  // 2. a sane decoder header (the next clip's set-up writes its own)
  w[0x103E] = 16000;
  w[0x1047] = 20;
  // 3. the firmware's own stop, once: F_06F9DE's entry -> goto F_06F9A9
  auto& bus = m.soc.bus();
  saved_[0] = bus.cpu_read(kPlayer);
  saved_[1] = bus.cpu_read(kPlayer + 1);
  if (saved_[0] != 0xDA88 || saved_[1] != 0x2042) {
    state_ = State::Failed;
    std::snprintf(b, sizeof b, "unexpected code at F_06F9DE (%04X %04X): not the stock firmware", saved_[0], saved_[1]);
    status_ = b;
    return true;
  }
  bus.cpu_write(kPlayer, uint16_t(0xFE80 | (kStop >> 16)));
  bus.cpu_write(kPlayer + 1, uint16_t(kStop));
  patched_ = true;
  started_ = m.seconds();
  m.request_sync();
  state_ = State::Stopping;
  std::snprintf(b, sizeof b, "RAM 0x1235-0x222A restored from the snapshot at %.2f s; waiting for the firmware to stop "
                "the sequence", mon.snapshot_at());
  status_ = b;
  return true;
}

void StaticGlitchStabiliser::unpatch(FurbyMachine& m) {
  if (!patched_) return;
  m.soc.bus().cpu_write(kPlayer, saved_[0]);
  m.soc.bus().cpu_write(kPlayer + 1, saved_[1]);
  patched_ = false;
}

bool StaticGlitchStabiliser::pump(FurbyMachine& m, StaticGlitchMonitor& mon) {
  if (state_ != State::Stopping) return false;
  char b[240];
  if (m.sequence_pointer() == kIdleScript) {  // F_06F910 ran: the firmware stopped its own sequence
    unpatch(m);
    mon.clear_flags();
    state_ = State::Done;
    std::snprintf(b, sizeof b, "stabilised in %.0f ms: flash map restored, sequence stopped by the firmware (F_06F9A9)%s",
                  (m.seconds() - started_) * 1000,
                  lost_writes_ ? "; warning: the flash was written after the snapshot" : "");
    status_ = b;
    return true;
  }
  if (m.seconds() - started_ > 2.0) {
    unpatch(m);
    state_ = State::Failed;
    status_ = "the main loop never called the sequence player (patch removed)";
    return true;
  }
  return false;
}

}  // namespace furby
