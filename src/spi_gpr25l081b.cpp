#include "furby/spi_gpr25l081b.h"

#include <algorithm>
#include <fstream>

namespace furby {

constexpr uint8_t SpiGpr25l081b::kRdid[3];

namespace {
constexpr uint8_t kWip = 0x01, kWel = 0x02, kSrwd = 0x80;
}

SpiGpr25l081b::SpiGpr25l081b() : mem_(kSize, 0xFF) {}

bool SpiGpr25l081b::load(const std::string& path, std::string* err) {
  std::ifstream f(path, std::ios::binary);
  if (!f) {
    if (err) *err = "cannot open " + path;
    return false;
  }
  f.seekg(0, std::ios::end);
  if (size_t(f.tellg()) != kSize) {
    if (err) *err = path + ": expected 1048576 bytes";
    return false;
  }
  f.seekg(0);
  f.read(reinterpret_cast<char*>(mem_.data()), std::streamsize(kSize));
  return bool(f);
}

bool SpiGpr25l081b::load(const std::vector<uint8_t>& image, std::string* err) {
  if (image.size() != kSize) {
    if (err) *err = "SPI NOR image: expected 1048576 bytes";
    return false;
  }
  std::copy(image.begin(), image.end(), mem_.begin());
  return true;
}

bool SpiGpr25l081b::save(const std::string& path, std::string* err) const {
  std::ofstream f(path, std::ios::binary);
  f.write(reinterpret_cast<const char*>(mem_.data()), std::streamsize(kSize));
  if (!f && err) *err = "cannot write " + path;
  return bool(f);
}

// Protected Area Sizes: BP level 1 -> block 15, 2 -> 14-15, 3 -> 12-15,
// 4 -> 8-15, 5..7 -> all. (The table's "3blocks"/"4blocks" counts disagree
// with its block ranges; the explicit block ranges are used.)
bool SpiGpr25l081b::protected_addr(uint32_t a) const {
  const unsigned level = (status_ >> 2) & 7;
  const unsigned block = (a / kBlock) & 15;
  switch (level) {
    case 0: return false;
    case 1: return block >= 15;
    case 2: return block >= 14;
    case 3: return block >= 12;
    case 4: return block >= 8;
    default: return true;
  }
}

void SpiGpr25l081b::select(bool cs_low) {
  if (cs_low && !selected_) {
    selected_ = true;
    count_ = 0;
    cmd_ = 0;
    pp_.clear();
  } else if (!cs_low && selected_) {
    selected_ = false;
    execute_on_deselect();
  }
}

void SpiGpr25l081b::execute_on_deselect() {
  if (count_ == 0) return;
  if (dp_) {
    if (cmd_ == 0xAB) dp_ = false;  // RDP
    return;
  }
  const bool wel = status_ & kWel;
  ++cmd_count[cmd_];
  switch (cmd_) {
    case 0x06: if (count_ == 1) status_ |= kWel; break;
    case 0x04: if (count_ == 1) status_ &= ~kWel; break;
    case 0x01:  // WRSR: ignored in hardware-protected mode (SRWD=1 and WP# low)
      if (count_ == 2 && wel && !((status_ & kSrwd) && wp_low_)) {
        status_ = uint8_t((wrsr_val_ & 0x9C) | (status_ & 0x03));
        status_ &= ~kWel;
      }
      break;
    case 0x20: case 0x52: case 0xD8:
      if (count_ == 4 && wel) {
        const uint32_t size = (cmd_ == 0x20) ? kSector : kBlock;
        const uint32_t base = addr_ & ~(size - 1) & (kSize - 1);
        if (!protected_addr(base)) std::fill_n(mem_.begin() + base, size, 0xFF), bytes_erased += size;
        status_ &= ~kWel;
      }
      break;
    case 0x60: case 0xC7:  // CE only if all BP bits are 0
      if (count_ == 1 && wel) {
        if (((status_ >> 2) & 7) == 0) std::fill(mem_.begin(), mem_.end(), 0xFF), bytes_erased += kSize;
        status_ &= ~kWel;
      }
      break;
    case 0x02:
      if (count_ >= 5 && wel) {
        const uint32_t page = addr_ & ~(kPage - 1) & (kSize - 1);
        if (!protected_addr(page))
          for (const auto& [off, d] : pp_) mem_[page + off] &= d, ++bytes_programmed;
        status_ &= ~kWel;
      }
      break;
    case 0xB9: if (count_ == 1) dp_ = true; break;
    default: break;
  }
  (void)kWip;  // operations complete instantly; WIP stays 0
}

uint8_t SpiGpr25l081b::transfer(uint8_t mosi) {
  if (!selected_) return 0xFF;
  const size_t i = count_++;
  if (i == 0) {
    cmd_ = mosi;
    return 0xFF;
  }
  if (dp_) {  // only RDP/RES is decoded in deep power-down
    if (cmd_ == 0xAB && i >= 4) return kResId;
    return 0xFF;
  }
  auto addr_byte = [&]() {
    if (i <= 3) addr_ = ((addr_ << 8) | mosi) & 0xFFFFFF;
  };
  switch (cmd_) {
    case 0x05: return status_;
    case 0x01: if (i == 1) wrsr_val_ = mosi; return 0xFF;
    case 0x03: case 0x0B: case 0x3B: {
      addr_byte();
      const size_t first_data = (cmd_ == 0x03) ? 4 : 5;  // FAST_READ/DREAD: 1 dummy byte
      if (i < first_data) return 0xFF;
      return mem_[(addr_ + (i - first_data)) & (kSize - 1)];
    }
    case 0x20: case 0x52: case 0xD8: addr_byte(); return 0xFF;
    case 0x02:
      addr_byte();
      if (i >= 4) {  // data wraps inside the 256-byte page; the last 256 bytes win
        const uint32_t off = uint32_t((addr_ + (i - 4)) & (kPage - 1));
        pp_.emplace_back(off, mosi);
      }
      return 0xFF;
    case 0x9F: return kRdid[(i - 1) % 3];
    case 0xAB: return i >= 4 ? kResId : 0xFF;
    case 0x90: {  // REMS: 2 dummy bytes, ADD byte, then alternating IDs
      if (i <= 3) {
        if (i == 3) addr_ = mosi;
        return 0xFF;
      }
      const bool dev_first = addr_ & 1;
      const bool even = ((i - 4) & 1) == 0;
      return (even != dev_first) ? 0xC2 : kResId;
    }
    default: return 0xFF;
  }
}

}  // namespace furby
