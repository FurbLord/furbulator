// Audio DAC channels A/B (0x78F0-0x78FF).
//
// Source: GPL162002A/162003A Programming Guide ch. 10 "Audio Output" and its register
// pages (sibling chip; the Furby firmware programs the same addresses and its IRQ0
// handler tests P_INT_Status1 bits 4/5 = AUDAIF/AUDBIF as named there).
//   P_CHx_Ctrl  [15] FEMIF (W1C, reset 1) [14] FEMIEN [13] CHxEN
//               A: [11] SIGNED [10] SRCEN [9] SRCRST (self-clearing) [3:0] SRCFS
//               B: [12] SSF (same service rate as A) [11] CHACFG (use A's FIFO/config)
//                  [10] MONO (0 = stereo: data written to A's FIFO alternates A, B)
//   P_CHx_Data  write: push into the 16 x 16-bit FIFO (ignored when full)
//   P_CHx_FIFO  [15] FFUL [14] FUDN (underrun) [8] FRST (W) [7:4] FEILV (reset 8) [3:0] FINX
//   FIFO-empty interrupt: FEMIF is set when the channel is enabled and fewer than FEILV
//   words remain; with FEMIEN it raises IRQ0 (or FIQ, P_INT_Priority1 bits 4/5).
//   SRC rates (SRCFS): 44.1, 48, 32, 22.05, 24, 16, 11.25 (sic), 12, 8 kHz.
// Assumptions / inferences (not in the documents):
//   * Service rate with SRCEN = 0 ("when the corresponding timer overflows" - which timer
//     is not stated, and the Furby firmware configures none for it): `fallback_hz`
//     (furbyemu --dac-hz), default 16 kHz. Inferred from the firmware's speech codec: it
//     decodes 320-sample frames from 20 ms worth of bits (bit rate / 50), i.e. 16 kHz,
//     and the refill ISR writes one L/R pair per sample.
//   * With CHB CHACFG = 1, channel B raises no interrupt of its own (the firmware's
//     channel-B handler is an empty RETF, so a B interrupt could never be cleared).
//   * Shared stereo (CHB SSF + CHACFG, MONO = 0): words written to P_CHA_Data alternate between
//     the A and B FIFOs ("odd data to channel A, even data to channel B"), so the pair holds
//     2 x 16 words; each service tick takes one word from each. The level/flag use A's FIFO.
//   * FEMIF is set when a service tick leaves fewer than FEILV words (the consuming side), not
//     while the CPU is filling the FIFO. The firmware relies on this: its IRQ0 handler clears
//     the flag and then writes 8 stereo pairs, which only fits if the next interrupt comes
//     after the FIFO has drained again. (An earlier version set it on writes too and, with a
//     single shared 16-word FIFO, dropped about 2/3 of the samples.)
//   * P_INT_Status1 AUDAIF/AUDBIF = FEMIF gated by FEMIEN (the documented reset values,
//     Status1 = 0 but FEMIF = 1, rule out a plain copy; the boot ROM relies on Status1 = 0).
// Not modelled: DMA requests, IIS, EQ/3D/anti-clip (0x7BF0-0x7BFF), headphone amp,
// the analogue output itself. Output samples can be captured (write_wav).
#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <vector>

#include "furby/gpl162004a.h"

namespace furby {

class GplDac : public GplIoHandler {
 public:
  bool io_read(uint16_t a, uint16_t* v) override;
  bool io_write(uint16_t a, uint16_t v) override;

  void advance(uint64_t cycles, uint32_t sysclk_hz);
  uint64_t cycles_to_event(uint32_t sysclk_hz) const;  // lower bound (lazy stepping)
  // P_INT_Status1 bits 4 (AUDAIF) / 5 (AUDBIF): flags, and flags with FEMIEN set.
  uint16_t status1_bits() const;
  uint16_t irq_bits() const;
  double service_hz() const;

  double fallback_hz = 16000.0;  // INFERENCE, see header comment
  bool capture = false;          // keep output samples for write_wav
  std::vector<int16_t> out;      // interleaved L/R when capturing
  uint64_t ticks = 0, words_played = 0, underruns = 0;
  uint64_t dropped() const { return a_.dropped + b_.dropped; }
  bool write_wav(const std::string& path) const;
  // System reset: both channels and the control registers back to their initial values
  // (statistics and captured output kept).
  void reset() {
    const uint64_t da = a_.dropped, db = b_.dropped;
    a_ = Chan{};
    b_ = Chan{};
    a_.dropped = da;
    b_.dropped = db;
    next_to_b_ = false;
    dac_ctrl_ = 0x000C;
    hpamp_ = 0x0013;
    iis_ = 0;
    phase_ = 0;
    last_l_ = last_r_ = 0;
  }

 private:
  struct Chan {
    uint16_t ctrl = 0x8000, feilv = 8;
    std::array<uint16_t, 16> fifo{};
    unsigned head = 0, count = 0;
    bool underrun = false;
    uint16_t last = 0;
    uint64_t dropped = 0;  // writes ignored because the FIFO was full (FFUL)
    void push(uint16_t v) {
      if (count < 16) {
        fifo[(head + count++) & 15] = v;
        underrun = false;  // data present again
      } else {
        ++dropped;
      }
    }
    bool pop(uint16_t* v) {
      if (!count) return false;
      *v = fifo[head];
      head = (head + 1) & 15;
      --count;
      return true;
    }
  };
  bool shared() const { return (b_.ctrl & 0x1800) == 0x1800; }  // SSF + CHACFG
  bool shared_stereo() const { return shared() && !(b_.ctrl & 0x0400); }  // MONO = 0
  bool next_to_b_ = false;  // shared stereo: the next P_CHA_Data word goes to B
  bool enabled() const { return a_.ctrl & 0x2000; }
  void tick();
  void update_flags();
  int16_t to_pcm(uint16_t v) const { return (a_.ctrl & 0x0800) ? int16_t(v) : int16_t(v ^ 0x8000); }
  Chan a_, b_;
  uint16_t dac_ctrl_ = 0x000C, hpamp_ = 0x0013, iis_ = 0;
  double phase_ = 0;
  int16_t last_l_ = 0, last_r_ = 0;  // held on FIFO underrun
};

}  // namespace furby
