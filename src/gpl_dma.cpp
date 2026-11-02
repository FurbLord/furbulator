#include "furby/gpl_dma.h"

namespace furby {

namespace {
constexpr uint16_t kCE = 1 << 0, kBS = 1 << 1, kMode = 1 << 2, kDD = 1 << 4, kSD = 1 << 5, kDF = 1 << 6,
                   kSF = 1 << 7, kRS = 1 << 9, kSrcByte = 1 << 12, kTarByte = 1 << 13,
                   kWriteReq = 1 << 15;
}

void GplDma::reset() {
  for (auto& ch : r_)
    for (auto& v : ch) v = 0;
  ss_ = 0x3210;
  int_ = 0;
}

bool GplDma::io_read(uint16_t a, uint16_t* v) {
  if (a >= kBase && a < kBase + 32) {
    *v = r_[(a - kBase) / 8][(a - kBase) % 8];
    return true;
  }
  if (a == kSS) {
    *v = ss_;
    return true;
  }
  if (a == kInt) {
    *v = int_;
    return true;
  }
  return false;
}

bool GplDma::io_write(uint16_t a, uint16_t v) {
  if (a == kSS) {
    ss_ = v;
    return true;
  }
  if (a == kInt) {  // write 1 to CHxIF clears it and the matching time-out flag
    const uint16_t clr = v & 0xF;
    int_ = uint16_t(int_ & ~(clr | (clr << 4)));
    return true;
  }
  if (a < kBase || a >= kBase + 32) return false;
  const unsigned ch = (a - kBase) / 8;
  const Reg reg = Reg((a - kBase) % 8);
  if (reg == CTRL) {
    if (v & kRS) {
      for (auto& x : r_[ch]) x = 0;
      ext_active_ &= ~(1u << ch);
      return true;
    }
    r_[ch][CTRL] = uint16_t((v & ~(kBS | kRS)) | (r_[ch][CTRL] & kBS));
    if ((v & kCE) && !(v & kMode)) run(ch);
    if ((v & kCE) && (v & kMode)) {
      external_mode_requested = true;
      start(ch);
      ext_active_ |= 1u << ch;
      r_[ch][CTRL] |= kBS;
      int_ = uint16_t(int_ | (1u << (8 + ch)));
      service();
    }
    return true;
  }
  if (reg == MISC) {  // [15:14] read-only
    r_[ch][MISC] = uint16_t(v & 0x1FFF);
    return true;
  }
  r_[ch][reg] = v;
  return true;
}

void GplDma::start(unsigned ch) {
  Xfer& x = x_[ch];
  x = Xfer{};
  x.src = addr(ch, SRC_L, SRC_H);
  x.tar = addr(ch, TAR_L, TAR_H);
  x.count = (uint32_t(r_[ch][TCNT_H] & 0x3FF) << 16) | r_[ch][TCNT_L];
  ++transfers;
}

// One TCount step (sibling 19.5 tables).
void GplDma::unit(unsigned ch) {
  Xfer& x = x_[ch];
  const uint16_t ctrl = r_[ch][CTRL];
  const unsigned td = (ctrl >> 10) & 3;  // 00 mem->mem, 01 mem->IO, 10 IO->mem, 11 IO->IO
  const bool src_io = td & 2, tar_io = td & 1;
  auto phys = [](uint32_t a, bool io) { return io ? 0x7000u + (a & 0xFFF) : a; };
  const int sstep = (ctrl & kSF) ? 0 : (ctrl & kSD) ? -1 : 1;
  const int tstep = (ctrl & kDF) ? 0 : (ctrl & kDD) ? -1 : 1;
  const bool sb = ctrl & kSrcByte, tb = ctrl & kTarByte, writereq = ctrl & kWriteReq;
  auto adv = [](uint32_t a, int step) { return uint32_t(int64_t(a) + step) & 0x3FFFFFF; };
  auto read_word = [&]() {
    const uint16_t w = bus_.read(phys(x.src, src_io));
    x.src = adv(x.src, sstep);
    return w;
  };
  auto read_byte = [&]() -> uint8_t {
    const uint16_t w = bus_.read(phys(x.src, src_io));
    const uint8_t b = (sstep == 0 || x.src_half == 0) ? uint8_t(w) : uint8_t(w >> 8);
    if (sstep == 0 || ++x.src_half == 2) {
      x.src_half = 0;
      x.src = adv(x.src, sstep);
    }
    return b;
  };
  auto write_word = [&](uint16_t w) {
    bus_.write(phys(x.tar, tar_io), w);
    ++words_moved;
    x.tar = adv(x.tar, tstep);
  };
  auto write_byte = [&](uint8_t b) {
    bus_.write(phys(x.tar, tar_io), b);
    if (++x.tar_half == 2 || tstep == 0) {
      x.tar_half = 0;
      x.tar = adv(x.tar, tstep);
    }
  };
  if (!sb && !tb) {
    write_word(read_word());
  } else if (sb && !tb) {
    const uint8_t b = read_byte();
    x.pack = x.pending ? uint16_t(x.pack | (b << 8)) : b;  // first byte -> low byte (assumption)
    if (++x.pending == 2 || x.count == 1) {
      write_word(x.pack);
      x.pending = 0;
    }
  } else if (!sb && tb) {
    if (writereq) {  // TCount counts byte writes: one byte per step, low byte first
      if (!x.have_word) {
        x.word = read_word();
        x.have_word = true;
        write_byte(uint8_t(x.word));
      } else {
        x.have_word = false;
        write_byte(uint8_t(x.word >> 8));
      }
    } else {
      const uint16_t w = read_word();
      write_byte(uint8_t(w));
      write_byte(uint8_t(w >> 8));
    }
  } else {
    write_byte(read_byte());
  }
  --x.count;
  set_addr(ch, SRC_L, SRC_H, x.src);
  set_addr(ch, TAR_L, TAR_H, x.tar);
  r_[ch][TCNT_L] = uint16_t(x.count);
  r_[ch][TCNT_H] = uint16_t((x.count >> 16) & 0x3FF);
}

void GplDma::finish(unsigned ch) {
  r_[ch][CTRL] = uint16_t(r_[ch][CTRL] & ~kBS);
  int_ = uint16_t((int_ | (1u << ch)) & ~(1u << (8 + ch)));
  ext_active_ &= ~(1u << ch);
}

void GplDma::run(unsigned ch) {
  start(ch);
  if (x_[ch].count == 0) {
    --transfers;
    return;
  }
  while (x_[ch].count > 0) unit(ch);
  finish(ch);
}

void GplDma::service() {
  if (!ext_active_ || !request || in_service_) return;
  in_service_ = true;  // unit() writes to peripherals, which may call back into service()
  bool progress = true;
  while (progress) {
    progress = false;
    for (unsigned ch = 0; ch < 4; ++ch) {
      if (!(ext_active_ & (1u << ch))) continue;
      if (x_[ch].count == 0) {
        finish(ch);
        continue;
      }
      if (!request((ss_ >> (4 * ch)) & 0xF)) continue;
      unit(ch);
      progress = true;
      if (x_[ch].count == 0) finish(ch);
    }
  }
  in_service_ = false;
}

}  // namespace furby
