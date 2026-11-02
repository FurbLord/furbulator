// GeneralPlus GPL162004A SoC - documented parts only.
//
// Sources (datasets/):
//   [DS]  ctxis-Furby/datasheets/GPL162004A.pdf (datasheet v0.5)
//   [CR]  generalplus-docs/GPL162004A-507A_162005A-707AV10_code_reference.pdf (boot ROM behaviour)
//   [SIB] generalplus-docs/GPL162002A-003A_programming_guide.pdf (sibling chip register map)
//
// Address map as modelled:
//   0x000000-0x006FFF  internal SRAM, 28K words                         [DS]
//   0x007000-0x007FFF  I/O registers (GplIoRegs)                         [CR]/[SIB]
//   0x00FFF5-0x00FFFF  vector words (only with the HLE boot ROM)         [CR §7]
//   CPU bank switching (GPL162002A guide 4.6): CPU addresses 0x200000-0x3FFFFF map to
//   physical (P_BankSwitch_Ctrl[5:0] * 0x200000) + offset; P_BankSwitch_Ctrl 0x7810, reset 1.
//   0x020000-0x3FFFFFF external memory (26-bit physical; the CPU sees the first 4M words):
//                      CS0..CS4 laid out back to back.
//                      CS0 base 0x20000 [CR §3.3]; CSn size = (P_MCSn_Ctrl[15:8]+1)*64K words [SIB 4.5]
// Not modelled (no documentation for this chip): the internal ROM image and its
// address range, bank switching beyond 4M words, and peripheral behaviour except
// the registers listed in GplIoRegs.
#pragma once

#include <array>
#include <bitset>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "furby/bus.h"
#include "furby/unsp.h"

namespace furby {

struct BootPins {
  bool bm0 = false;  // BM0 (IOB0): meaning not given in the datasheet
  bool bm1 = true;   // BM1: 1 = internal ROM boot (SPI / NAND), 0 = CS0 memory boot
  bool bm2 = true;   // BM2: 0 = 6 MHz crystal (USB use), 1 = internal PLL
  // Detect pins read by the boot ROM [CR 1.2]
  bool ioe15 = false;  // high: USB service loop at reset
  bool ioe14 = false;  // high: memory card inserted
  bool iob8 = false;   // high: USB cable present
  bool iod14 = false;  // high: NAND ROM (not NAND flash) attached
  std::string describe() const;
};

struct GplRegInfo {
  uint16_t addr;
  const char* name;
  const char* desc;
  int src;  // 4 = GPL162004A document, 2 = GPL162002A sibling document
};
const GplRegInfo* gpl_reg_info(uint16_t addr);  // nullptr if no name is known

// A peripheral that owns some I/O addresses. Return false to fall back to the latch.
class GplIoHandler {
 public:
  virtual ~GplIoHandler() = default;
  virtual bool io_read(uint16_t addr, uint16_t* value) = 0;
  virtual bool io_write(uint16_t addr, uint16_t value) = 0;
};

// I/O register file 0x7000-0x7FFF.
// Documented behaviour implemented:
//   P_State   0x780F  read-only; [2:0] = 011 if P_Clock_Ctrl.C32K, 010 if .FAST, else 001.
//                     Clock changes complete instantly, so 000 ("changing") is never seen. [SIB 3.4]
//   P_MCSn    0x7820-24  reset value 0x003F [SIB 4.5]
// Every other register is a plain latch (reads return the last value written,
// 0 if never written). Reads of registers that were never written are counted
// in `unwritten_reads` so the missing hardware shows up.
class GplIoRegs : public BusDevice {
 public:
  static constexpr uint32_t kBase = 0x7000, kSize = 0x1000;
  enum : uint16_t {
    P_Clock_Ctrl = 0x7807, P_State = 0x780F,
    P_MCS0_Ctrl = 0x7820, P_PSRAM_Ctrl = 0x7825, P_RAW_WAR = 0x782D, P_SDRAM_Enable = 0x782F,
    P_SDRAM_Ctrl0 = 0x783A, P_SDRAM_Ctrl1 = 0x783B, P_SDRAM_Timing = 0x783C, P_SDRAM_CBRCYC = 0x783D,
    P_SDRAM_Misc = 0x783E,
  };

  GplIoRegs() { reset(); }
  void reset();
  uint16_t read(uint32_t off) override;
  void write(uint32_t off, uint16_t v) override;
  uint16_t peek(uint16_t addr) const { return regs_[addr - kBase]; }
  void poke(uint16_t addr, uint16_t v);  // write without tracing

  std::function<void(uint16_t addr, bool write, uint16_t value)> on_access;
  // Called before every bus read/write of an I/O register (lets a lazy scheduler bring
  // time-driven peripherals up to date first). peek()/poke() don't call it.
  std::function<void(uint16_t addr, bool write)> before_access;
  // Called when a P_MCSn_Ctrl value changes (chip-select layout), by write() or poke().
  std::function<void()> on_layout_change;
  // User-supplied read overrides for exploring past undocumented registers.
  // Not part of the hardware model; whoever sets them owns the assumption.
  std::map<uint16_t, uint16_t> forced_reads;
  // Peripherals get first refusal on reads/writes of their addresses.
  void add_handler(GplIoHandler* h) {
    handlers_.push_back(h);
    owner_.fill(0);  // re-resolve ownership
  }
  // Observers see every access first and never claim it (their return value is ignored).
  void add_observer(GplIoHandler* h) { observers_.push_back(h); }
  std::map<uint16_t, unsigned> unwritten_reads;
  std::array<uint32_t, kSize> write_counts{};  // per register, bus writes only
  size_t registers_written() const {
    size_t n = 0;
    for (uint32_t c : write_counts) n += c != 0;
    return n;
  }

 private:
  std::array<uint16_t, kSize> regs_{};
  std::bitset<kSize> written_;
  std::vector<GplIoHandler*> handlers_, observers_;
  // Which handler claims each address (index + 1), 0xFF = none, 0 = not resolved yet.
  // Handlers claim fixed address sets, so the first full search is cached.
  std::array<uint8_t, kSize> owner_{};
  GplIoHandler* owner(uint32_t off, uint16_t addr, bool write, uint16_t* v, bool* handled);
};

// CS0..CS4 decoder over 0x020000-0x3FFFFF, driven by P_MCS0..4_Ctrl.
class GplExternalBus : public BusDevice {
 public:
  static constexpr uint32_t kBase = 0x020000, kEnd = 0x3FFFFFF;  // 26-bit physical space
  explicit GplExternalBus(GplIoRegs& io) : io_(io) {}
  void attach(unsigned cs, BusDevice* dev, std::string name);
  uint16_t read(uint32_t off) override;
  void write(uint32_t off, uint16_t v) override;
  uint16_t* direct(uint32_t off, uint32_t len) override;
  // Current window of a chip select: [start, start + size) in CPU words.
  void window(unsigned cs, uint32_t* start, uint32_t* size) const;
  unsigned type(unsigned cs) const;  // MCS[7:6]: 0/1 ROM/SRAM, 2 NOR, 3 NAND

  std::function<void(uint32_t addr, bool write)> on_unmapped;

 private:
  bool decode(uint32_t addr, unsigned* cs, uint32_t* offset) const;
  GplIoRegs& io_;
  // Window cache, rebuilt whenever any P_MCSn_Ctrl value differs from mcs_.
  mutable uint16_t mcs_[5] = {};
  mutable uint32_t start_[5] = {}, size_[5] = {};
  mutable bool cache_valid_ = false;
  BusDevice* dev_[5] = {};
  std::string name_[5];
};

// HLE vector words at 0xFFF5-0xFFFF: the internal ROM forwards every
// interrupt to a 2-word goto slot in internal RAM [CR §7]:
//   BREAK 6FEA, FIQ 6FEC, RESET 6FEE, IRQ0..7 6FF0..6FFE.
class GplHleVectors : public BusDevice {
 public:
  uint16_t read(uint32_t off) override { return off < 11 ? uint16_t(0x6FEA + 2 * off) : 0; }
  void write(uint32_t, uint16_t) override {}
};

// Internal mask ROM, 0x008000-0x017FFF (64K words), read-only.
// The image comes from the Furby's own NAND: the Slots/*.SLT files are memory dumps of
// 0x000000-0x07FFFF (byte offset = address * 2); this range is identical in all 10
// matching dumps (extracted/rom/). Its vectors at 0xFFF5-0xFFFF (RESET -> 0xF000, the
// rest -> 4-word forwarders that jump to the RAM goto slots 0x6FEA-0x6FFE) match the
// code reference's description of the internal ROM. Writes are ignored and counted.
class GplInternalRom : public BusDevice {
 public:
  static constexpr uint32_t kBase = 0x8000, kWords = 0x10000;
  std::vector<uint16_t> words = std::vector<uint16_t>(kWords, 0);
  uint64_t writes_ignored = 0;
  uint16_t read(uint32_t o) override { return o < kWords ? words[o] : 0; }
  void write(uint32_t, uint16_t) override { ++writes_ignored; }
};

class Gpl162004a {
 public:
  static constexpr uint32_t kSramStart = 0x000000;
  static constexpr uint32_t kSramWords = 0x7000;  // 28K words
  static constexpr unsigned kCrystalHz = 6000000;
  static constexpr unsigned kPllMaxHz = 96000000;
  static constexpr unsigned kPllMinHz = 15000000;
  static constexpr unsigned kPllStepHz = 3000000;

  Gpl162004a();

  Bus& bus() { return bus_; }
  Unsp& cpu() { return cpu_; }
  Ram& sram() { return sram_; }
  GplIoRegs& io() { return io_; }
  GplExternalBus& ext() { return ext_; }
  BootPins boot_pins;

  // Map the HLE vector words (done by BootRomHle).
  void install_hle_vectors();  // no-op when the real ROM is mapped (it has the vectors)
  // Map the internal ROM image (64K words for 0x008000-0x017FFF). False if already mapped.
  bool map_internal_rom(const std::vector<uint16_t>& words);
  bool internal_rom_mapped() const { return rom_mapped_; }
  GplInternalRom& internal_rom() { return rom_; }
  bool hle_vectors_installed() const { return hle_vectors_; }

  // Hardware reset without a boot ROM image: the CPU fetches the reset vector,
  // which is unmapped unless HLE vectors are installed.
  void reset();

 private:
  Bus bus_;
  Ram sram_;
  GplIoRegs io_;
  GplExternalBus ext_;
  GplHleVectors vectors_;
  bool hle_vectors_ = false;
  GplInternalRom rom_;
  bool rom_mapped_ = false;
  Unsp cpu_;
};

}  // namespace furby
