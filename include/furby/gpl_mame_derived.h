// Behaviour taken from MAME, NOT from GeneralPlus documentation.
//
// Source: MAME src/devices/machine/generalplus_gpl162xx_soc.cpp and
// generalplus_gpl162xx_soc_video.cpp (BSD-3-Clause, copyright David Haywood), a
// reverse-engineered emulation of related GeneralPlus SoCs (GPL16230/16250/GPAC800).
// Nothing here is verified for the GPL162004A. It is used because no document
// covers these registers and the Furby firmware's accesses match MAME's map
// (37 of the 53 display registers it touches, plus 0x7819).
//
//   GplCacheCtrl  0x7819  "cache_ctrl": latch; reads return the value with bit 1
//                         cleared (MAME: m_cache_ctrl & ~0x0002), i.e. the bit the
//                         firmware polls after writing 2 completes at once.
//   GplVideoIrq   0x7062  video IRQ enable [2:0] (MAME: DMA, timing, blanking)
//                 0x7063  video IRQ status, write 1 to acknowledge
//                 Blanking: at each frame start, if enable bit 0 is set, status |= 0x0801
//                 (MAME sets 0x800 too: "TV/TFT Frame End IRQ"); bit 0 is cleared again
//                 when blanking ends. Output = (status & enable) != 0 -> IRQ5
//                 (MAME: "IRQ5 is video IRQ"; the Furby's IRQ5 handler is its frame tick).
//   GplVideoDma   0x7070 source (16-bit, page 0), 0x7071 destination, 0x7072 size/trigger:
//                 writing 0x7072 copies (size & 0x3FF) + 1 words from source to sprite RAM
//                 0x7400 + (dest & 0x3FF) at once; 0x7072 reads 0 (never busy); video IRQ
//                 status bit 2 is set if enabled (MAME video_dma_size_trigger_w).
// Frame rate and blanking length are NOT known for the Furby; they are parameters
// (default 60 Hz, blanking 1/16 of a frame).
#pragma once

#include <cstdint>

#include "furby/gpl162004a.h"

namespace furby {

class GplCacheCtrl : public GplIoHandler {
 public:
  bool io_read(uint16_t a, uint16_t* v) override {
    if (a != 0x7819) return false;
    *v = uint16_t(value_ & ~0x0002);
    return true;
  }
  bool io_write(uint16_t a, uint16_t v) override {
    if (a != 0x7819) return false;
    value_ = v;
    return true;
  }
  void reset() { value_ = 0; }

 private:
  uint16_t value_ = 0;
};

class GplVideoIrq : public GplIoHandler {
 public:
  explicit GplVideoIrq(double frame_hz = 60.0) : frame_hz_(frame_hz) {}
  void set_frame_hz(double hz) { frame_hz_ = hz; }

  bool io_read(uint16_t a, uint16_t* v) override;
  bool io_write(uint16_t a, uint16_t v) override;

  // Advance by SYSCLK cycles at the given SYSCLK frequency.
  void advance(uint64_t cycles, uint32_t sysclk_hz);
  // Lower bound on the cycles until advance() next changes state (for lazy stepping).
  uint64_t cycles_to_event(uint32_t sysclk_hz) const;
  bool irq() const { return (status_ & enable_) != 0; }
  void dma_done() {
    if (enable_ & 4) status_ |= 4;
  }
  uint64_t frames = 0;
  void reset() {
    pos_ = 0;
    blanking_ = false;
    enable_ = status_ = 0;
  }

 private:
  double frame_hz_;
  double pos_ = 0;  // cycles into the current frame
  bool blanking_ = false;
  uint16_t enable_ = 0, status_ = 0;
};

class GplVideoDma : public GplIoHandler {
 public:
  GplVideoDma(Bus& bus, GplVideoIrq& irq) : bus_(bus), irq_(irq) {}
  bool io_read(uint16_t a, uint16_t* v) override;
  bool io_write(uint16_t a, uint16_t v) override;
  uint64_t transfers = 0, words = 0;
  void reset() { src_ = dst_ = 0; }

 private:
  Bus& bus_;
  GplVideoIrq& irq_;
  uint16_t src_ = 0, dst_ = 0;
};

}  // namespace furby
