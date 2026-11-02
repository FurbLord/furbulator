// 22-bit word-addressed system bus used by the u'nSP core.
//
// Source: unSP ISA 1.2 manual, "Features": 22-bit address, 16-bit data,
// 4M words, 64 banks (pages) of 64K words.
#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace furby {

constexpr uint32_t kUnspAddrMask = 0x3FFFFF;   // CPU: 22-bit word addresses
// Physical bus: 26-bit word addresses (DMA "26-bit addressing", external memory up
// to 80M words: GPL162002A guide ch. 4 / ch. 19). The CPU only ever emits 22-bit
// addresses; DMA (and the graphics engine) can reach the whole range.
constexpr uint32_t kPhysAddrMask = 0x3FFFFFF;

class BusDevice {
 public:
  virtual ~BusDevice() = default;
  // `offset` is relative to the start of the mapped region.
  virtual uint16_t read(uint32_t offset) = 0;
  virtual void write(uint32_t offset, uint16_t data) = 0;
  // Plain storage only: pointer to `len` words at `offset` that read()/write() would
  // access with no side effects, or nullptr. Used by Bus's page cache.
  virtual uint16_t* direct(uint32_t /*offset*/, uint32_t /*len*/) { return nullptr; }
};

// Plain word RAM.
class Ram : public BusDevice {
 public:
  explicit Ram(size_t words, uint16_t fill = 0) : mem_(words, fill) {}
  uint16_t read(uint32_t o) override { return o < mem_.size() ? mem_[o] : 0; }
  void write(uint32_t o, uint16_t d) override {
    if (o < mem_.size()) mem_[o] = d;
  }
  uint16_t* direct(uint32_t o, uint32_t len) override {
    return uint64_t(o) + len <= mem_.size() ? &mem_[o] : nullptr;
  }
  std::vector<uint16_t>& words() { return mem_; }  // never resized: direct() pointers stay valid
  const std::vector<uint16_t>& words() const { return mem_; }

 private:
  std::vector<uint16_t> mem_;
};

struct UnmappedAccess {
  uint32_t addr;
  bool write;
  uint16_t data;  // value written (writes only)
};

// Address decoder. Accesses that hit no region are reported through
// `on_unmapped` and read as 0: they target hardware whose interface is not
// documented, so the emulator does not invent a response.
class Bus {
 public:
  void map(uint32_t start, uint32_t length, BusDevice* dev, std::string name);
  uint16_t read(uint32_t addr) {
    addr &= kPhysAddrMask;
    if (uint16_t* p = fast_[addr >> kPageBits]) return p[addr & kPageMask];
    return read_slow(addr);
  }
  void write(uint32_t addr, uint16_t data) {
    addr &= kPhysAddrMask;
    if (uint16_t* p = fast_[addr >> kPageBits]) {
      p[addr & kPageMask] = data;
      return;
    }
    write_slow(addr, data);
  }
  // Debug watch: on_watch is called for every read/write of a watched address
  // (pages holding one bypass the page cache).
  void watch(uint32_t addr);
  std::function<void(uint32_t addr, bool write, uint16_t value)> on_watch;

  // Drop the page cache; call whenever what a region maps to changes (e.g. the
  // chip-select layout). map() does this itself.
  void invalidate_fast();

  std::function<void(const UnmappedAccess&)> on_unmapped;

  // CPU-side address translation (e.g. bank switching); DMA uses read()/write().
  // Only applied to CPU addresses >= cpu_translate_from (below that it is identity).
  std::function<uint32_t(uint32_t)> cpu_translate;
  uint32_t cpu_translate_from = 0;
  uint32_t cpu_addr(uint32_t a) const {
    a &= kUnspAddrMask;
    return (a >= cpu_translate_from && cpu_translate) ? cpu_translate(a) : a;
  }
  uint16_t cpu_read(uint32_t a) { return read(cpu_addr(a)); }
  void cpu_write(uint32_t a, uint16_t d) { write(cpu_addr(a), d); }
  uint64_t unmapped_count() const { return unmapped_; }

  struct Region {
    uint32_t start, end;  // inclusive
    BusDevice* dev;
    std::string name;
  };
  const std::vector<Region>& regions() const { return regions_; }

 private:
  // Page cache: 4K-word pages backed entirely by one plain-storage device are read
  // and written through a direct pointer. Behaviour is identical to the slow path.
  static constexpr unsigned kPageBits = 12;
  static constexpr uint32_t kPageMask = (1u << kPageBits) - 1;
  static constexpr uint32_t kPages = (kPhysAddrMask >> kPageBits) + 1;
  uint16_t read_slow(uint32_t addr);
  void write_slow(uint32_t addr, uint16_t data);
  void try_fill(uint32_t page);
  std::vector<uint16_t*> fast_ = std::vector<uint16_t*>(kPages, nullptr);
  std::vector<uint8_t> tried_ = std::vector<uint8_t>(kPages, 0);
  std::vector<uint32_t> watched_;
  bool is_watched(uint32_t addr) const;
  const Region* find(uint32_t addr) const;
  std::vector<Region> regions_;
  mutable const Region* last_ = nullptr;  // last region hit (lookup cache)
  uint64_t unmapped_ = 0;
};

}  // namespace furby
