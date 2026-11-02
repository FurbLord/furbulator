#include "furby/gpl162004a.h"

#include <algorithm>

namespace furby {

namespace {
const GplRegInfo kRegs[] = {
#include "furby/gpl_regs.inc"
};
}  // namespace

const GplRegInfo* gpl_reg_info(uint16_t addr) {
  auto it = std::lower_bound(std::begin(kRegs), std::end(kRegs), addr,
                             [](const GplRegInfo& r, uint16_t a) { return r.addr < a; });
  return (it != std::end(kRegs) && it->addr == addr) ? &*it : nullptr;
}

std::string BootPins::describe() const {
  std::string s = bm1 ? "internal ROM boot (SPI/NAND)" : "CS0 memory boot";
  s += bm2 ? ", internal PLL" : ", 6 MHz crystal";
  s += bm0 ? ", BM0=1 (undocumented)" : ", BM0=0 (undocumented)";
  s += std::string(", IOE15=") + (ioe15 ? "1" : "0") + " IOE14=" + (ioe14 ? "1" : "0") +
       " IOB8=" + (iob8 ? "1" : "0") + " IOD14=" + (iod14 ? "1" : "0");
  return s;
}

// ------------------------------------------------------------- I/O registers

void GplIoRegs::reset() {
  regs_.fill(0);
  written_.reset();
  for (uint16_t a = P_MCS0_Ctrl; a <= P_MCS0_Ctrl + 4; ++a) regs_[a - kBase] = 0x003F;
  regs_[P_State - kBase] = 0x0001;
  regs_[0x7810 - kBase] = 0x0001;  // P_BankSwitch_Ctrl reset value (bank 1 = identity)
  // 0x7AE2 (undocumented): the internal ROM's reset code continues booting only if bits 9:8
  // read 11; otherwise it powers down (P_Sleep loop at 0xF810). A Furby boots, so at power-on
  // these bits are 1. Inferred from the ROM (0xF001-0xF00A), meaning unknown.
  regs_[0x7AE2 - kBase] = 0x0300;
  unwritten_reads.clear();
  write_counts.fill(0);
}

namespace {
bool is_mcs(uint16_t addr) { return addr >= GplIoRegs::P_MCS0_Ctrl && addr <= GplIoRegs::P_MCS0_Ctrl + 4; }
}  // namespace

void GplIoRegs::poke(uint16_t addr, uint16_t v) {
  const uint16_t old = regs_[addr - kBase];
  regs_[addr - kBase] = v;
  written_.set(addr - kBase);
  if (is_mcs(addr) && old != v && on_layout_change) on_layout_change();
}

GplIoHandler* GplIoRegs::owner(uint32_t off, uint16_t addr, bool write, uint16_t* v, bool* handled) {
  *handled = false;
  const uint8_t o = owner_[off];
  if (o == 0xFF) return nullptr;
  if (o != 0) {
    GplIoHandler* h = handlers_[o - 1];
    *handled = write ? h->io_write(addr, *v) : h->io_read(addr, v);
    if (*handled) return h;
  }
  for (size_t i = 0; i < handlers_.size(); ++i) {
    GplIoHandler* h = handlers_[i];
    if (write ? h->io_write(addr, *v) : h->io_read(addr, v)) {
      *handled = true;
      owner_[off] = uint8_t(i + 1);
      return h;
    }
  }
  owner_[off] = 0xFF;
  return nullptr;
}

uint16_t GplIoRegs::read(uint32_t off) {
  if (before_access) before_access(uint16_t(kBase + off), false);
  const uint16_t addr = uint16_t(kBase + off);
  uint16_t v = regs_[off];
  for (auto* ob : observers_) { uint16_t t = v; ob->io_read(addr, &t); }
  bool handled = false;
  owner(off, addr, false, &v, &handled);
  if (auto f = forced_reads.find(addr); f != forced_reads.end()) {
    v = f->second;
  } else if (handled) {
    // peripheral supplied the value
  } else if (addr == P_State) {
    const uint16_t clk = regs_[P_Clock_Ctrl - kBase];
    v = (clk & 0x4000) ? 3 : (clk & 0x8000) ? 2 : 1;
  } else if (!written_.test(off) && !(addr >= P_MCS0_Ctrl && addr <= P_MCS0_Ctrl + 4)) {
    ++unwritten_reads[addr];
  }
  if (on_access) on_access(addr, false, v);
  return v;
}

void GplIoRegs::write(uint32_t off, uint16_t v) {
  if (before_access) before_access(uint16_t(kBase + off), true);
  const uint16_t addr = uint16_t(kBase + off);
  const uint16_t old = regs_[off];
  if (on_access) on_access(addr, true, v);
  ++write_counts[off];
  for (auto* ob : observers_) ob->io_write(addr, v);
  bool handled = false;
  owner(off, addr, true, &v, &handled);
  if (!handled && addr == P_State) return;  // read-only
  regs_[off] = v;
  written_.set(off);
  if (is_mcs(addr) && old != v && on_layout_change) on_layout_change();
}

// ------------------------------------------------------------- CS decoder

void GplExternalBus::attach(unsigned cs, BusDevice* dev, std::string name) {
  if (cs < 5) {
    dev_[cs] = dev;
    name_[cs] = std::move(name);
    if (io_.on_layout_change) io_.on_layout_change();
  }
}

uint16_t* GplExternalBus::direct(uint32_t off, uint32_t len) {
  unsigned cs;
  uint32_t o;
  if (!decode(kBase + off, &cs, &o) || !dev_[cs] || uint64_t(o) + len > size_[cs]) return nullptr;
  return dev_[cs]->direct(o, len);
}

unsigned GplExternalBus::type(unsigned cs) const {
  return (io_.peek(uint16_t(GplIoRegs::P_MCS0_Ctrl + cs)) >> 6) & 3;
}

void GplExternalBus::window(unsigned cs, uint32_t* start, uint32_t* size) const {
  uint32_t base = kBase;
  for (unsigned i = 0; i <= cs && i < 5; ++i) {
    const uint32_t sz = ((io_.peek(uint16_t(GplIoRegs::P_MCS0_Ctrl + i)) >> 8) + 1u) * 0x10000u;
    if (i == cs) {
      *start = base;
      *size = sz;
      return;
    }
    base += sz;
  }
  *start = *size = 0;
}

bool GplExternalBus::decode(uint32_t addr, unsigned* cs, uint32_t* offset) const {
  bool same = cache_valid_;
  for (unsigned i = 0; i < 5 && same; ++i) same = io_.peek(uint16_t(GplIoRegs::P_MCS0_Ctrl + i)) == mcs_[i];
  if (!same) {
    for (unsigned i = 0; i < 5; ++i) {
      mcs_[i] = io_.peek(uint16_t(GplIoRegs::P_MCS0_Ctrl + i));
      window(i, &start_[i], &size_[i]);
    }
    cache_valid_ = true;
  }
  for (unsigned i = 0; i < 5; ++i) {
    const uint32_t s = start_[i], n = size_[i];
    if (addr >= s && addr < s + n) {
      *cs = i;
      *offset = addr - s;
      return true;
    }
  }
  return false;
}

uint16_t GplExternalBus::read(uint32_t off) {
  const uint32_t addr = kBase + off;
  unsigned cs;
  uint32_t o;
  if (decode(addr, &cs, &o) && dev_[cs]) return dev_[cs]->read(o);
  if (on_unmapped) on_unmapped(addr, false);
  return 0;
}

void GplExternalBus::write(uint32_t off, uint16_t v) {
  const uint32_t addr = kBase + off;
  unsigned cs;
  uint32_t o;
  if (decode(addr, &cs, &o) && dev_[cs]) return dev_[cs]->write(o, v);
  if (on_unmapped) on_unmapped(addr, true);
}

// ------------------------------------------------------------- SoC

Gpl162004a::Gpl162004a() : sram_(kSramWords), ext_(io_), cpu_(bus_, UnspIsa::V2_0) {
  bus_.map(kSramStart, kSramWords, &sram_, "internal SRAM");
  bus_.map(GplIoRegs::kBase, GplIoRegs::kSize, &io_, "I/O registers");
  bus_.map(GplExternalBus::kBase, GplExternalBus::kEnd - GplExternalBus::kBase + 1, &ext_,
           "external memory CS0-CS4");
  io_.on_layout_change = [this] { bus_.invalidate_fast(); };
  bus_.cpu_translate_from = 0x200000;
  bus_.cpu_translate = [this](uint32_t a) -> uint32_t {
    return uint32_t(io_.peek(0x7810) & 0x3F) * 0x200000u + (a - 0x200000u);
  };
  ext_.on_unmapped = [this](uint32_t a, bool w) {
    if (bus_.on_unmapped) bus_.on_unmapped({a, w, 0});
  };
}

bool Gpl162004a::map_internal_rom(const std::vector<uint16_t>& words) {
  if (rom_mapped_ || hle_vectors_ || words.size() != GplInternalRom::kWords) return false;
  rom_.words = words;
  bus_.map(GplInternalRom::kBase, GplInternalRom::kWords, &rom_, "internal ROM");
  rom_mapped_ = true;
  return true;
}

void Gpl162004a::install_hle_vectors() {
  if (hle_vectors_ || rom_mapped_) return;
  bus_.map(0xFFF5, 11, &vectors_, "HLE vector words");
  hle_vectors_ = true;
}

void Gpl162004a::reset() {
  io_.reset();
  bus_.invalidate_fast();  // MCS registers back to their reset values
  cpu_.reset();
}

}  // namespace furby
