#include "furby/machine.h"
#include "furby/rom_pack.h"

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
  rtc.advance(pending_, hz);
  dac.advance(pending_, hz);
  if (!cfg.no_mame) video_irq.advance(pending_, hz);
  pending_ = 0;
}

void FurbyMachine::sync() {
  ++syncs;
  if (io_touched_) ++io_syncs;
  catch_up();
  if (dma.external_active()) dma.service();
  intc.update();
  const uint32_t hz = timers.sysclk_hz();
  budget_ = std::min({timers.cycles_to_event(), rtc.cycles_to_event(hz), dac.cycles_to_event(hz)});
  if (!cfg.no_mame) budget_ = std::min(budget_, video_irq.cycles_to_event(hz));
  io_touched_ = false;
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
  if (sleep_mask_ >= 0) gpio.drive_input(4, 0x8000, 0x8000);  // IOE15: mask present
  else gpio.release_input(4, 0x8000);
  request_sync();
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
  if (soc.cpu().step() == Unsp::Status::Trap) return false;
  const uint64_t c = uint64_t(cfg.cpi);
  pending_ += c;
  elapsed += c;
  if (io_touched_ || pending_ >= budget_) sync();
  return true;
}

}  // namespace furby
