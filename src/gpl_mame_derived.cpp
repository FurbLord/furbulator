// See gpl_mame_derived.h: behaviour derived from MAME, not from documentation.
#include "furby/gpl_mame_derived.h"

namespace furby {

bool GplVideoIrq::io_read(uint16_t a, uint16_t* v) {
  if (a == 0x7062) {
    *v = enable_;
    return true;
  }
  if (a == 0x7063) {
    *v = status_;
    return true;
  }
  return false;
}

bool GplVideoIrq::io_write(uint16_t a, uint16_t v) {
  if (a == 0x7062) {
    enable_ = v & 0x0007;
    return true;
  }
  if (a == 0x7063) {
    status_ = uint16_t(status_ & ~v);
    return true;
  }
  return false;
}

void GplVideoIrq::advance(uint64_t cycles, uint32_t sysclk_hz) {
  if (frame_hz_ <= 0) return;
  const double period = double(sysclk_hz) / frame_hz_;
  pos_ += double(cycles);
  if (blanking_ && pos_ >= period / 16) {  // end of blanking: MAME clears status bit 0
    blanking_ = false;
    status_ = uint16_t(status_ & ~1);
  }
  while (pos_ >= period) {
    pos_ -= period;
    ++frames;
    blanking_ = true;
    if (enable_ & 1) status_ |= 0x0801;
  }
}

uint64_t GplVideoIrq::cycles_to_event(uint32_t sysclk_hz) const {
  if (frame_hz_ <= 0) return UINT64_MAX;
  const double period = double(sysclk_hz) / frame_hz_;
  double d = period - pos_;
  if (blanking_ && period / 16 - pos_ < d) d = period / 16 - pos_;
  // Round down: an early check is harmless, a late one would delay the event.
  return d < 1 ? 1 : uint64_t(d);
}

bool GplVideoDma::io_read(uint16_t a, uint16_t* v) {
  if (a == 0x7070) { *v = src_; return true; }
  if (a == 0x7071) { *v = dst_; return true; }
  if (a == 0x7072) { *v = 0; return true; }  // never busy
  return false;
}

bool GplVideoDma::io_write(uint16_t a, uint16_t v) {
  if (a == 0x7070) { src_ = v; return true; }
  if (a == 0x7071) { dst_ = v; return true; }
  if (a != 0x7072) return false;
  const unsigned dest = dst_ & 0x3FF, size = v & 0x3FF;
  for (unsigned i = 0; i <= size; ++i) {
    const uint16_t d = bus_.read(uint16_t(src_ + i));
    if (dest + i < 0x400) bus_.write(0x7400 + dest + i, d);
  }
  ++transfers;
  words += size + 1;
  irq_.dma_done();
  return true;
}

}  // namespace furby
