#include "furby/gpl_dac.h"

#include <cstdio>

namespace furby {

namespace {
constexpr double kSrcHz[16] = {44100, 48000, 32000, 22050, 24000, 16000, 11250, 12000, 8000, 0, 0, 0, 0, 0, 0, 0};
}

double GplDac::service_hz() const {
  if (a_.ctrl & 0x0400) {
    const double hz = kSrcHz[a_.ctrl & 0xF];
    return hz > 0 ? hz : fallback_hz;
  }
  return fallback_hz;
}

uint16_t GplDac::status1_bits() const {
  // P_INT_Status1 resets to 0 while P_CHx_Ctrl resets with FEMIF = 1 (both per the sibling
  // guide), so the status bit cannot be a plain copy of FEMIF. Gated by FEMIEN here. The
  // internal ROM depends on this: it treats a non-zero P_INT_Status1 at reset as a wake-up
  // and skips the cold boot.
  return irq_bits();
}

uint16_t GplDac::irq_bits() const {
  uint16_t s = 0;
  if ((a_.ctrl & 0xC000) == 0xC000) s |= 1u << 4;
  if (!shared() && (b_.ctrl & 0xC000) == 0xC000) s |= 1u << 5;
  return s;
}

void GplDac::update_flags() {
  if ((a_.ctrl & 0x2000) && a_.count < a_.feilv) a_.ctrl |= 0x8000;
  if (!shared() && (b_.ctrl & 0x2000) && b_.count < b_.feilv) b_.ctrl |= 0x8000;
}

bool GplDac::io_read(uint16_t a, uint16_t* v) {
  auto fifo_reg = [](const Chan& c) {
    return uint16_t((c.count == 16 ? 0x8000 : 0) | (c.underrun ? 0x4000 : 0) | (c.feilv << 4) | (c.count & 0xF));
  };
  switch (a) {
    case 0x78F0: *v = a_.ctrl; return true;
    case 0x78F1: *v = a_.last; return true;
    case 0x78F2: *v = fifo_reg(a_); return true;
    case 0x78F8: *v = b_.ctrl; return true;
    case 0x78F9: *v = b_.last; return true;
    case 0x78FA: *v = fifo_reg(b_); return true;
    case 0x78FD: *v = dac_ctrl_; return true;
    case 0x78FE: *v = hpamp_; return true;
    case 0x78FF: *v = iis_; return true;
    default: return false;
  }
}

bool GplDac::io_write(uint16_t a, uint16_t v) {
  auto ctrl = [](Chan& c, uint16_t v, uint16_t mask) {
    uint16_t n = uint16_t((c.ctrl & 0x8000) | (v & mask));
    if (v & 0x8000) n &= 0x7FFF;  // FEMIF: write 1 clears
    c.ctrl = n;
  };
  auto fifo = [this](Chan& c, uint16_t v) {
    if (v & 0x0100) {  // FRST
      c.head = c.count = 0;
      c.underrun = false;
      if (&c == &a_) next_to_b_ = false;
    }
    c.feilv = uint16_t((v >> 4) & 0xF);
  };
  switch (a) {
    case 0x78F0: ctrl(a_, v, 0x6C0F); break;  // SRCRST (bit 9) self-clears: not stored
    case 0x78F1:
      if (shared_stereo() && next_to_b_) b_.push(v); else a_.push(v);
      if (shared_stereo()) next_to_b_ = !next_to_b_;
      a_.last = v;
      return true;  // writing data never raises the FIFO-empty flag
    case 0x78F2: fifo(a_, v); break;
    case 0x78F8: ctrl(b_, v, 0x7C00); break;
    case 0x78F9: b_.push(v); b_.last = v; return true;
    case 0x78FA: fifo(b_, v); break;
    case 0x78FD: dac_ctrl_ = v; return true;
    case 0x78FE: hpamp_ = v; return true;
    case 0x78FF: iis_ = v; return true;
    default: return false;
  }
  return true;  // flags are set by service ticks (consumption), see header
}

void GplDac::tick() {
  ++ticks;
  int16_t l = 0, r = 0;
  uint16_t w;
  if (a_.ctrl & 0x2000) {
    // FIFO underrun: "the output of DAC keeps last output value" (sibling P_CHx_FIFO FUDN).
    l = last_l_;
    r = last_r_;
    if (a_.pop(&w)) {
      l = to_pcm(w);
      ++words_played;
      a_.underrun = false;
      r = l;
    } else {
      a_.underrun = true;
      ++underruns;
    }
    if (shared_stereo()) {
      if (b_.pop(&w)) {  // stereo: channel B's FIFO holds the even words
        r = to_pcm(w);
        ++words_played;
      }
    } else if (!shared() && (b_.ctrl & 0x2000) && b_.pop(&w)) {
      r = to_pcm(w);
      ++words_played;
    }
    last_l_ = l;
    last_r_ = r;
  }
  if (capture) {
    out.push_back(l);
    out.push_back(r);
  }
  update_flags();
}

void GplDac::advance(uint64_t cycles, uint32_t sysclk_hz) {
  if (!enabled()) return;
  const double per = double(sysclk_hz) / service_hz();
  phase_ += double(cycles);
  while (phase_ >= per) {
    phase_ -= per;
    tick();
  }
}

uint64_t GplDac::cycles_to_event(uint32_t sysclk_hz) const {
  if (!enabled()) return UINT64_MAX;
  // Next interesting tick: when A's level drops below FEILV (flag), or when it runs dry.
  unsigned n;
  if (!(a_.ctrl & 0x8000) && a_.count >= a_.feilv)
    n = (a_.count - a_.feilv) + 1;
  else
    n = a_.count + 1;
  const double per = double(sysclk_hz) / service_hz();
  const double d = double(n) * per - phase_;
  return d < 1 ? 1 : uint64_t(d);  // round down: never late
}

bool GplDac::write_wav(const std::string& path) const {
  FILE* f = std::fopen(path.c_str(), "wb");
  if (!f) return false;
  const uint32_t rate = uint32_t(service_hz() + 0.5), bytes = uint32_t(out.size() * 2);
  auto u32 = [&](uint32_t x) { std::fwrite(&x, 4, 1, f); };
  auto u16 = [&](uint16_t x) { std::fwrite(&x, 2, 1, f); };
  std::fwrite("RIFF", 1, 4, f);
  u32(36 + bytes);
  std::fwrite("WAVEfmt ", 1, 8, f);
  u32(16);
  u16(1);
  u16(2);
  u32(rate);
  u32(rate * 4);
  u16(4);
  u16(16);
  std::fwrite("data", 1, 4, f);
  u32(bytes);
  std::fwrite(out.data(), 2, out.size(), f);
  return std::fclose(f) == 0;
}

}  // namespace furby
