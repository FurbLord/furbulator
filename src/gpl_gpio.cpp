#include "furby/gpl_gpio.h"

namespace furby {

void GplGpio::reset() {
  for (auto& p : p_) p = Port{};
}

void GplGpio::reset_registers() {
  for (auto& p : p_) {
    const uint16_t m = p.ext_mask, l = p.ext_level;
    p = Port{};
    p.ext_mask = m;
    p.ext_level = l;
  }
}

uint16_t GplGpio::pins(unsigned port) const {
  const Port& p = p_[port];
  const uint16_t out_mask = p.dir;
  const uint16_t out = uint16_t((p.attr & p.buf) | (~p.attr & ~p.buf));  // Attr 1: buf, Attr 0: ~buf
  const uint16_t pulled = uint16_t(~p.dir & ~p.attr);                     // pull level = buffer bit
  uint16_t in = uint16_t(pulled & p.buf);
  in = uint16_t((in & ~p.ext_mask) | (p.ext_level & p.ext_mask));
  return uint16_t((out & out_mask) | (in & ~out_mask));
}

void GplGpio::drive_input(unsigned port, uint16_t mask, uint16_t level) {
  if (port >= kPorts) return;
  const uint16_t before = pins(port);
  p_[port].ext_mask = uint16_t(p_[port].ext_mask | mask);  // only the bits in `mask` change
  p_[port].ext_level = uint16_t((p_[port].ext_level & ~mask) | (level & mask));
  const uint16_t after = pins(port);
  if (before != after && on_change) on_change(port, before, after);
}

void GplGpio::release_input(unsigned port, uint16_t mask) {
  if (port >= kPorts) return;
  const uint16_t before = pins(port);
  p_[port].ext_mask = uint16_t(p_[port].ext_mask & ~mask);
  p_[port].ext_level = uint16_t(p_[port].ext_level & ~mask);
  const uint16_t after = pins(port);
  if (before != after && on_change) on_change(port, before, after);
}

bool GplGpio::io_read(uint16_t a, uint16_t* v) {
  if (a < kBase || a >= kBase + 8 * kPorts) return false;
  const unsigned port = (a - kBase) / 8, reg = (a - kBase) % 8;
  const Port& p = p_[port];
  switch (reg) {
    case 0: *v = pins(port); return true;
    case 1: *v = p.buf; return true;
    case 2: *v = p.dir; return true;
    case 3: *v = p.attr; return true;
    default: return false;  // e.g. P_IOB_Latch: not modelled
  }
}

bool GplGpio::io_write(uint16_t a, uint16_t v) {
  if (a < kBase || a >= kBase + 8 * kPorts) return false;
  const unsigned port = (a - kBase) / 8, reg = (a - kBase) % 8;
  if (reg > 3) return false;
  const uint16_t before = pins(port), dir_before = p_[port].dir;
  Port& p = p_[port];
  switch (reg) {
    case 0: case 1: p.buf = v; break;
    case 2: p.dir = v; break;
    case 3: p.attr = v; break;
  }
  const uint16_t after = pins(port);
  if ((before != after || dir_before != p.dir) && on_change) on_change(port, before, after);
  return true;
}

}  // namespace furby
