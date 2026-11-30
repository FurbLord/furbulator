// Timers A-D (0x78C0-0x78DC) and the interrupt controller (0x78A0-0x78A8).
//
// Source: GPL162002A/162003A Programming Guide ch. 7 "Timer/Counter" and ch. 6
// "Interrupt" (sibling chip; the Furby firmware programs these same addresses).
//
// Timers (timer/counter mode):
//   Ctrl [15] IF (W1C) [14] IE [13] EN [11:10] EXTASEL [9:8] EXTBSEL [6:4] SRCB [3:0] SRCA
//   16-bit up-counter starting at Preload; on FFFF -> overflow the Preload is reloaded and
//   IF is set: f_ovf = f_src / (65536 - Preload).
//   Clock source = group A gated by group B. Supported combinations:
//     SRCB = 110 ("1"): source A (SYSCLK/2, SYSCLK/256, 32768, 8192, 4096 Hz, Timer(X+1) overflow)
//     SRCA = 0101 ("1"): source B (2048, 1024, 256 Hz)
//     either side "0": stopped.
//   Not modelled: both sides running at once (how they combine is not specified),
//   TimeBase A/B and EXTA/EXTB sources, capture / comparison / PWM (CCP modes),
//   Timers E/F.
// Interrupt controller:
//   P_INT_Status1/2 mirror the peripheral flags; KEYIF (Status1[15]) is W1C, the rest
//   are read-only. P_INT_Priority1/2: bit = 1 routes that source to FIQ, 0 to its IRQ.
//   Sources wired here: Timers A-D -> IRQ4 (Status2[12..15]), DMA -> IRQ3 (Status1[2]),
//   SPI -> IRQ3 (Status1[10]). Interrupts are level-triggered.
// Time base: SYSCLK = 48 MHz when P_Clock_Ctrl.FAST is set, 12 MHz otherwise (sibling 3.4);
// the CPU core counts instructions, so `cycles_per_insn` (default 2) converts
// instructions to SYSCLK cycles. That number is an assumption, not documentation.
#pragma once

#include <cstdint>
#include <functional>

#include "furby/gpl162004a.h"
#include "furby/unsp.h"

namespace furby {

class GplTimers : public GplIoHandler {
 public:
  static constexpr uint16_t kBase = 0x78C0;  // A: 78C0, B: 78C8, C: 78D0, D: 78D8
  explicit GplTimers(GplIoRegs& io) : io_(io) {}
  void reset();

  bool io_read(uint16_t addr, uint16_t* value) override;
  bool io_write(uint16_t addr, uint16_t value) override;

  // Advance by SYSCLK cycles.
  void advance(uint64_t sysclk_cycles);
  // Exact number of cycles until the next overflow of any running timer (lazy stepping).
  uint64_t cycles_to_event() const;
  uint32_t sysclk_hz() const;
  bool flag(unsigned t) const { return t_[t].ctrl & 0x8000; }
  bool irq(unsigned t) const { return (t_[t].ctrl & 0xC000) == 0xC000; }
  uint64_t overflows[4] = {};
  std::function<void(unsigned timer)> on_overflow;  // e.g. ADC auto-sample trigger
  bool unsupported_source = false;

 private:
  struct Timer {
    uint16_t ctrl = 0, ccp_ctrl = 0, preload = 0, ccp = 0;
    uint32_t count = 0;
    uint64_t phase = 0;  // fractional source-clock accumulator
  };
  void tick(unsigned t, uint64_t n);
  // Source clock of a timer: 0 = ticks at *hz, 1 = not self-clocked (off / cascade),
  // 2 = unsupported source or CCP mode.
  int source(unsigned t, uint64_t sys, uint64_t* hz) const;
  GplIoRegs& io_;
  Timer t_[4];
  uint64_t time_cycles_ = 0;  // SYSCLK cycles elapsed
};

// Real-time clock (0x7920-0x7926, 0x7934-0x7937). Source: GPL162002A guide ch. 9.
//   P_Second/P_Minute/P_Hour 0x7920-22 count when RTCEN (0x7934[15], reset 1) and
//   HMSEN ([9]) are set. Every 0.5 s the half-second flag is set, every 1 s the second
//   flag (and P_Second increments), with minute/hour flags on rollover.
//   P_RTC_INT_Status 0x7935: [0] HSEC [1] SEC [2] MIN [3] HR [8] SCH [10] ALM, write 1 clears.
//   P_RTC_INT_Ctrl   0x7936: matching enables. HMS + alarm -> IRQ7, scheduler -> IRQ6.
//   Alarm: when ALMEN ([10]) and H:M:S equals 0x7924-26 at a second boundary.
//   P_RTC_HMSBusy    0x7937: always 0 (writes complete at once).
// Not modelled: scheduler (SCHSEL interval table), wake-up from halt/sleep.
class GplRtc : public GplIoHandler {
 public:
  bool io_read(uint16_t addr, uint16_t* value) override;
  bool io_write(uint16_t addr, uint16_t value) override;
  void advance(uint64_t cycles, uint32_t sysclk_hz);
  uint64_t cycles_to_event(uint32_t sysclk_hz) const;  // lower bound (lazy stepping)
  // HMS/alarm interrupt (IRQ7) and scheduler (IRQ6) request lines.
  bool irq7() const { return (status_ & ctrl_ie_ & 0x040F) != 0; }
  bool irq6() const { return (status_ & ctrl_ie_ & 0x0100) != 0; }
  // P_INT_Status2 mirror bits: [0] HMS, [1] alarm, [2] scheduler.
  uint16_t int_status2_bits() const;
  uint64_t half_seconds = 0;
  // System reset: registers and the time back to their initial values (statistics kept).
  void reset() {
    ctrl_ = 0x8000;
    status_ = ctrl_ie_ = 0;
    sec_ = min_ = hour_ = asec_ = amin_ = ahour_ = 0;
    pos_ = 0;
    second_half_ = false;
  }

 private:
  void flag(uint16_t bit) { status_ |= bit; }
  uint16_t ctrl_ = 0x8000, status_ = 0, ctrl_ie_ = 0;
  uint16_t sec_ = 0, min_ = 0, hour_ = 0, asec_ = 0, amin_ = 0, ahour_ = 0;
  double pos_ = 0;
  bool second_half_ = false;
};

class GplIntCtrl : public GplIoHandler {
 public:
  enum : uint16_t { P_INT_Status1 = 0x78A0, P_INT_Status2 = 0x78A1, P_INT_Priority1 = 0x78A4,
                    P_INT_Priority2 = 0x78A5, P_MINT_Ctrl = 0x78A8 };
  GplIntCtrl(Unsp& cpu, GplTimers& timers) : cpu_(cpu), timers_(timers) {}

  // Optional extra sources (return "flag set" and "interrupt enabled & flag set").
  std::function<bool()> dma_pending, spi_pending;
  // Video IRQ -> IRQ5 (MAME-derived source, see gpl_mame_derived.h).
  std::function<bool()> video_pending;
  // Audio DAC: P_INT_Status1 bits 4/5 (flags) and the same bits with FEMIEN (requests).
  // Routed to FIQ when the P_INT_Priority1 bit is set, else IRQ0.
  std::function<uint16_t()> audio_flags, audio_irq;
  // ADC auto-sample: P_INT_Status1 bit 7 (ASIF) flag / request -> IRQ1 (FIQ if Priority1 bit 7).
  std::function<uint16_t()> adc_flags, adc_irq;
  GplRtc* rtc = nullptr;

  bool io_read(uint16_t addr, uint16_t* value) override;
  bool io_write(uint16_t addr, uint16_t value) override;

  // Recompute IRQ/FIQ lines into the CPU. Call after every step.
  void update();
  uint64_t fiq_raised = 0, irq_raised[8] = {};
  // System reset: priorities / MINT back to their initial values (statistics and sources kept).
  void reset() {
    prio1_ = 0;
    prio2_ = 0x0008;
    mint_ = 0x0008;
    keyif_ = 0;
    last_fiq_ = false;
    last_irq_ = 0;
  }

 private:
  uint16_t status1() const;
  uint16_t status2() const;
  Unsp& cpu_;
  GplTimers& timers_;
  uint16_t prio1_ = 0, prio2_ = 0x0008, mint_ = 0x0008, keyif_ = 0;
  bool last_fiq_ = false;
  uint8_t last_irq_ = 0;
};

}  // namespace furby
