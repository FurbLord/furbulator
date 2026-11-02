// 4-channel DMA controller.
//
// Register semantics: GPL162002A/162003A Programming Guide ch. 19 "DMA and Bridge
// Controller" (sibling chip, base 0x7B80). On the GPL162004A the same block sits at
// base 0x7A80 - an inference: the Furby firmware programs 0x7A80..0x7A87 in exactly
// the sibling's channel layout (Ctrl, SRC_L, TAR_L, TCount_L, SRC_H, TAR_H, TCount_H,
// MISC) with source 0x7854 (P_NF_Data), and writes source-select value 5, which the
// sibling defines as "NAND Flash", to 0x7ABE (sibling P_DMA_SS 0x7BBE).
//
// Implemented:
//   Ctrl  [0] CE: with MODE=0 (software) and TCount > 0 the transfer runs to completion
//         at once; [1] BS busy (reads 0 afterwards); [9] RS resets the channel;
//         [4] DD/[5] SD direction, [6] DF/[7] SF fixed address, [12] SRCBYTE, [13] TARBYTE,
//         [11:10] TD (IO side uses 0x7000 + low 12 bits of the address)
//   TCount (26-bit) counts reads (WRITEREQ=0 table); SRC/TAR are 26-bit addresses
//   P_DMA_INT  [3:0] CHxIF set on completion, write 1 to clear (also clears CHxTOIF);
//              [11:8] CHxBY busy
//   P_DMA_SS   latch, reset 0x3210
// Assumption: in byte packing (SRCBYTE=1, TARBYTE=0) the first byte read becomes the
// LOW byte of the word written (the guide says the two bytes are "cascaded" without
// giving the order; low-first matches how the boot ROM packs NAND bytes into words).
// External request mode (MODE=1, sibling 19.3): the channel moves one unit per request
// from the peripheral chosen by P_DMA_SS (sibling table: 9 = SPI TX, 10 = SPI RX, ...).
// `request(source)` reports whether that peripheral is requesting; service() grants one
// unit per requesting channel in turn until nothing requests, so paired channels (SPI TX
// and RX) interleave. Units complete instantly, so single and demand mode (TM) behave
// the same here. TCount counts reads, or writes when WRITEREQ=1 in byte mode (19.5).
// The internal boot ROM uses this for SPI boot (0xFF10: CH1 SPI TX, CH2 SPI RX -> 0x3000).
// Not implemented: double-buffer reload, transparent pattern, sprite/line-length modes,
// time-out, and raising IRQ3/FIQ.
#pragma once

#include <cstdint>
#include <functional>

#include "furby/bus.h"
#include "furby/gpl162004a.h"

namespace furby {

class GplDma : public GplIoHandler {
 public:
  static constexpr uint16_t kBase = 0x7A80, kSS = 0x7ABE, kInt = 0x7ABF;
  enum Reg { CTRL = 0, SRC_L, TAR_L, TCNT_L, SRC_H, TAR_H, TCNT_H, MISC };

  explicit GplDma(Bus& bus) : bus_(bus) { reset(); }
  void reset();

  bool io_read(uint16_t addr, uint16_t* value) override;
  bool io_write(uint16_t addr, uint16_t value) override;

  uint64_t transfers = 0, words_moved = 0;
  bool external_mode_requested = false;   // an external-mode channel was started
  std::function<bool(unsigned source)> request;  // external request lines by P_DMA_SS source
  // Run pending external-mode units (call when peripheral request state may have changed).
  void service();
  bool external_active() const { return ext_active_ != 0; }

 private:
  struct Xfer {
    uint32_t src = 0, tar = 0, count = 0;
    unsigned src_half = 0, tar_half = 0, pending = 0;
    uint16_t pack = 0, word = 0;
    bool have_word = false;
  };
  void start(unsigned ch);
  void unit(unsigned ch);
  void finish(unsigned ch);
  void run(unsigned ch);
  uint32_t addr(unsigned ch, Reg lo, Reg hi) const {
    return (uint32_t(r_[ch][hi] & 0x3FF) << 16) | r_[ch][lo];
  }
  void set_addr(unsigned ch, Reg lo, Reg hi, uint32_t a) {
    r_[ch][lo] = uint16_t(a);
    r_[ch][hi] = uint16_t((a >> 16) & 0x3FF);
  }

  Bus& bus_;
  Xfer x_[4];
  unsigned ext_active_ = 0;  // bit per channel
  bool in_service_ = false;
  uint16_t r_[4][8] = {};
  uint16_t ss_ = 0x3210, int_ = 0;
};

}  // namespace furby
