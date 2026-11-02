#include "furby/gpl_timers.h"

namespace furby {

namespace {
constexpr uint16_t kIf = 0x8000, kIe = 0x4000, kEn = 0x2000;
}

void GplTimers::reset() {
  for (auto& t : t_) t = Timer{};
  time_cycles_ = 0;
}

uint32_t GplTimers::sysclk_hz() const {
  return (io_.peek(GplIoRegs::P_Clock_Ctrl) & 0x8000) ? 48000000u : 12000000u;
}

bool GplTimers::io_read(uint16_t a, uint16_t* v) {
  if (a < kBase || a >= kBase + 32) return false;
  const unsigned t = (a - kBase) / 8, r = (a - kBase) % 8;
  const Timer& x = t_[t];
  switch (r) {
    case 0: *v = x.ctrl; return true;
    case 1: if (t == 3) return false; *v = x.ccp_ctrl; return true;
    case 2: *v = x.preload; return true;
    case 3: if (t == 3) return false; *v = x.ccp; return true;
    case 4: *v = uint16_t(x.count); return true;
    default: return false;
  }
}

bool GplTimers::io_write(uint16_t a, uint16_t v) {
  if (a < kBase || a >= kBase + 32) return false;
  const unsigned t = (a - kBase) / 8, r = (a - kBase) % 8;
  Timer& x = t_[t];
  switch (r) {
    case 0: {
      const bool was_en = x.ctrl & kEn;
      uint16_t nc = uint16_t((x.ctrl & kIf) | (v & 0x7F7F));
      if (v & kIf) nc &= uint16_t(~kIf);  // write 1 clears
      x.ctrl = nc;
      if (!was_en && (nc & kEn)) {
        x.count = x.preload;
        x.phase = 0;
      }
      return true;
    }
    case 1: if (t == 3) return false; x.ccp_ctrl = v; return true;
    case 2: x.preload = v; return true;
    case 3: if (t == 3) return false; x.ccp = v; return true;
    case 4: return true;  // up-count value: read-only here
    default: return false;
  }
}

void GplTimers::tick(unsigned t, uint64_t n) {
  Timer& x = t_[t];
  while (n > 0) {
    const uint32_t to_ovf = 0x10000u - x.count;  // ticks until wrap from FFFF
    if (n < to_ovf) {
      x.count += uint32_t(n);
      return;
    }
    n -= to_ovf;
    x.count = x.preload;
    x.ctrl |= kIf;
    ++overflows[t];
    if (on_overflow) on_overflow(t);
    // Timer(X-1) may be clocked by our overflow ("Timer(X+1) Overflow" source).
    if (t > 0) {
      Timer& p = t_[t - 1];
      if ((p.ctrl & kEn) && (p.ctrl & 0xF) == 0x6 && ((p.ctrl >> 4) & 7) == 6 && p.ccp_ctrl == 0)
        tick(t - 1, 1);
    }
  }
}

int GplTimers::source(unsigned t, uint64_t sys, uint64_t* hz) const {
  const Timer& x = t_[t];
  *hz = 0;
  if (!(x.ctrl & kEn)) return 1;
  if (t != 3 && (x.ccp_ctrl >> 14)) return 2;  // CCP modes not modelled
  const unsigned a = x.ctrl & 0xF, b = (x.ctrl >> 4) & 7;
  if (b == 6) {  // group B = logic 1: source A
    switch (a) {
      case 0x0: *hz = sys / 2; return 0;
      case 0x1: *hz = sys / 256; return 0;
      case 0x2: *hz = 32768; return 0;
      case 0x3: *hz = 8192; return 0;
      case 0x4: *hz = 4096; return 0;
      case 0x6: return 1;  // cascaded: clocked from tick() of Timer(X+1)
      case 0x8: return 1;  // logic 0
      default: return 2;
    }
  }
  if (a == 0x5) {  // group A = logic 1: source B
    switch (b) {
      case 0: *hz = 2048; return 0;
      case 1: *hz = 1024; return 0;
      case 2: *hz = 256; return 0;
      case 5: return 1;  // logic 0
      default: return 2;
    }
  }
  if (b == 5 || a == 0x8) return 1;  // gated off
  return 2;
}

void GplTimers::advance(uint64_t cycles) {
  time_cycles_ += cycles;
  const uint64_t sys = sysclk_hz();
  for (unsigned t = 0; t < 4; ++t) {
    uint64_t hz;
    const int src = source(t, sys, &hz);
    if (src == 2) unsupported_source = true;
    if (src != 0) continue;
    // ticks = cycles * hz / sys, with the remainder carried in `phase`.
    Timer& x = t_[t];
    x.phase += cycles * hz;
    const uint64_t n = x.phase / sys;
    x.phase -= n * sys;
    if (n) tick(t, n);
  }
}

uint64_t GplTimers::cycles_to_event() const {
  const uint64_t sys = sysclk_hz();
  uint64_t best = UINT64_MAX;
  for (unsigned t = 0; t < 4; ++t) {
    uint64_t hz;
    if (source(t, sys, &hz) != 0 || hz == 0) continue;
    const Timer& x = t_[t];
    // advance(c) overflows once phase + c*hz >= (0x10000 - count) * sys.
    const uint64_t need = uint64_t(0x10000u - x.count) * sys;
    const uint64_t c = need > x.phase ? (need - x.phase + hz - 1) / hz : 1;
    if (c < best) best = c;
  }
  return best;
}

// ---------------------------------------------------------------- RTC

bool GplRtc::io_read(uint16_t a, uint16_t* v) {
  switch (a) {
    case 0x7920: *v = sec_; return true;
    case 0x7921: *v = min_; return true;
    case 0x7922: *v = hour_; return true;
    case 0x7924: *v = asec_; return true;
    case 0x7925: *v = amin_; return true;
    case 0x7926: *v = ahour_; return true;
    case 0x7934: *v = ctrl_; return true;
    case 0x7935: *v = status_; return true;
    case 0x7936: *v = ctrl_ie_; return true;
    case 0x7937: *v = 0; return true;
    default: return false;
  }
}

bool GplRtc::io_write(uint16_t a, uint16_t v) {
  switch (a) {
    case 0x7920: sec_ = uint16_t(v % 60); return true;
    case 0x7921: min_ = uint16_t(v % 60); return true;
    case 0x7922: hour_ = uint16_t(v % 24); return true;
    case 0x7924: asec_ = v; return true;
    case 0x7925: amin_ = v; return true;
    case 0x7926: ahour_ = v; return true;
    case 0x7934: ctrl_ = uint16_t(v & 0x8707); return true;
    case 0x7935: status_ = uint16_t(status_ & ~(v & 0x050F)); return true;
    case 0x7936: ctrl_ie_ = uint16_t(v & 0x050F); return true;
    case 0x7937: return true;
    default: return false;
  }
}

uint16_t GplRtc::int_status2_bits() const {
  uint16_t s = 0;
  if (status_ & ctrl_ie_ & 0x000F) s |= 1;
  if (status_ & ctrl_ie_ & 0x0400) s |= 2;
  if (status_ & ctrl_ie_ & 0x0100) s |= 4;
  return s;
}

uint64_t GplRtc::cycles_to_event(uint32_t sysclk_hz) const {
  if (!(ctrl_ & 0x8000) || !(ctrl_ & 0x0200)) return UINT64_MAX;
  const double d = double(sysclk_hz) / 2.0 - pos_;
  return d < 1 ? 1 : uint64_t(d);  // round down: never late
}

void GplRtc::advance(uint64_t cycles, uint32_t sysclk_hz) {
  if (!(ctrl_ & 0x8000) || !(ctrl_ & 0x0200)) return;  // RTCEN and HMSEN
  const double half = double(sysclk_hz) / 2.0;
  pos_ += double(cycles);
  while (pos_ >= half) {
    pos_ -= half;
    ++half_seconds;
    flag(0x0001);
    second_half_ = !second_half_;
    if (second_half_) continue;  // a full second completes on every other half second
    flag(0x0002);
    if (++sec_ == 60) {
      sec_ = 0;
      flag(0x0004);
      if (++min_ == 60) {
        min_ = 0;
        flag(0x0008);
        if (++hour_ == 24) hour_ = 0;
      }
    }
    if ((ctrl_ & 0x0400) && sec_ == asec_ && min_ == amin_ && hour_ == ahour_) flag(0x0400);
  }
}

// ---------------------------------------------------------------- interrupts

uint16_t GplIntCtrl::status1() const {
  uint16_t s = keyif_;
  if (dma_pending && dma_pending()) s |= 1 << 2;
  if (spi_pending && spi_pending()) s |= 1 << 10;
  if (audio_flags) s |= uint16_t(audio_flags() & 0x0030);
  if (adc_flags) s |= uint16_t(adc_flags() & 0x0080);
  return s;
}

uint16_t GplIntCtrl::status2() const {
  uint16_t s = rtc ? rtc->int_status2_bits() : 0;
  for (unsigned t = 0; t < 4; ++t)
    if (timers_.flag(t)) s |= uint16_t(1u << (12 + t));
  return s;
}

bool GplIntCtrl::io_read(uint16_t a, uint16_t* v) {
  switch (a) {
    case P_INT_Status1: *v = status1(); return true;
    case P_INT_Status2: *v = status2(); return true;
    case P_INT_Priority1: *v = prio1_; return true;
    case P_INT_Priority2: *v = prio2_; return true;
    case P_MINT_Ctrl: *v = mint_; return true;
    default: return false;
  }
}

bool GplIntCtrl::io_write(uint16_t a, uint16_t v) {
  switch (a) {
    case P_INT_Status1: keyif_ = uint16_t(keyif_ & ~(v & 0x8000)); return true;  // only KEYIF is W1C
    case P_INT_Status2: return true;                                              // read-only
    case P_INT_Priority1: prio1_ = v; return true;
    case P_INT_Priority2: prio2_ = v; return true;
    case P_MINT_Ctrl: mint_ = v; return true;
    default: return false;
  }
}

void GplIntCtrl::update() {
  bool fiq = false;
  uint8_t irq = 0;
  for (unsigned t = 0; t < 4; ++t) {
    if (!timers_.irq(t)) continue;
    if (prio2_ & (1u << (12 + t)))
      fiq = true;
    else
      irq |= 1u << 4;
  }
  if (dma_pending && dma_pending()) {
    if (prio1_ & (1u << 2)) fiq = true; else irq |= 1u << 3;
  }
  if (spi_pending && spi_pending()) {
    if (prio1_ & (1u << 10)) fiq = true; else irq |= 1u << 3;
  }
  if (audio_irq) {
    const uint16_t a = uint16_t(audio_irq() & 0x0030);
    if (a & prio1_) fiq = true;
    if (a & ~prio1_) irq |= 1u << 0;
  }
  if (adc_irq && (adc_irq() & 0x0080)) {
    if (prio1_ & 0x0080) fiq = true; else irq |= 1u << 1;
  }
  if (video_pending && video_pending()) irq |= 1u << 5;
  if (rtc && rtc->irq7()) irq |= 1u << 7;
  if (rtc && rtc->irq6()) irq |= 1u << 6;
  if (fiq && !last_fiq_) ++fiq_raised;
  for (unsigned n = 0; n < 8; ++n)
    if ((irq & (1u << n)) && !(last_irq_ & (1u << n))) ++irq_raised[n];
  last_fiq_ = fiq;
  last_irq_ = irq;
  cpu_.set_fiq(fiq);
  for (int n = 0; n < 8; ++n) cpu_.set_irq(n, irq & (1u << n));
}

}  // namespace furby
