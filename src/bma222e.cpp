#include "furby/bma222e.h"

#include <cmath>

namespace furby {

void Bma222e::reset() {
  regs_.fill(0);
  regs_[0x00] = 0xF8;  // CHIP_ID
  regs_[0x0F] = 0x03;  // PMU_RANGE: +-2 g
}

void Bma222e::select(bool cs_low) {
  selected_ = cs_low;
  have_addr_ = false;
}

int8_t Bma222e::axis(unsigned i) const {
  double lsb_per_g = 64.0;  // 15.6 mg/LSB at +-2 g (Linux scale table: 153229 um/s^2 per LSB)
  switch (regs_[0x0F] & 0x0F) {
    case 0x05: lsb_per_g = 32.0; break;
    case 0x08: lsb_per_g = 16.0; break;
    case 0x0C: lsb_per_g = 8.0; break;
    default: break;
  }
  const double v = std::round(g_[i] * lsb_per_g);
  return int8_t(v > 127 ? 127 : v < -128 ? -128 : v);
}

uint8_t Bma222e::read_reg(uint8_t a) {
  ++reads;
  a &= 0x7F;
  switch (a) {
    case 0x02: case 0x04: case 0x06: return 0x01;  // LSB: new_data set, low bits unused (8-bit part)
    case 0x03: return uint8_t(axis(0));
    case 0x05: return uint8_t(axis(1));
    case 0x07: return uint8_t(axis(2));
    case 0x08: return 0;                            // temperature: 23 C
    case 0x14: return 0;                            // soft reset register reads 0
    default: return regs_[a];
  }
}

void Bma222e::write_reg(uint8_t a, uint8_t v) {
  ++writes;
  a &= 0x7F;
  if (a == 0x14) {
    if (v == 0xB6) reset();
    return;
  }
  if (a == 0x00 || (a >= 0x02 && a <= 0x0E)) return;  // read-only
  regs_[a] = v;
}

uint8_t Bma222e::transfer(uint8_t mosi) {
  if (!selected_) return 0xFF;
  if (!have_addr_) {
    have_addr_ = true;
    read_ = mosi & 0x80;
    addr_ = mosi & 0x7F;
    return 0x00;
  }
  if (read_) return read_reg(addr_++);
  write_reg(addr_++, mosi);
  return 0x00;
}

}  // namespace furby
