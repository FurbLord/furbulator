// Watchdog and reset-event flags, from the GPL162002A programming guide (sibling chip; the
// GPL162004A firmware and internal ROM use the same addresses and values):
//   P_Reset_Flag     0x7806  [4] WDG watchdog timeout, [3] WDE watchdog clear error, [2] MPE mode
//                            protect error, [0] LVR low voltage. Read 1 = occurred, write 1 = clear. [SIB 3.3]
//   P_Watchdog_Ctrl  0x780A  [15] WDGEN "write once to enable", [14] WDGS "write once": reset target
//                            0 = system (CPU + peripherals), 1 = CPU only; [2:0] WDGPD period
//                            000 2 s, 001 1 s, 010 0.5 s, 011 0.25 s, 1x0 0.125 s, 1x1 62.5 s. [SIB 3.5]
//   P_Watchdog_Clear 0x780B  write 0xA005 to restart the count while enabled; "writing other value will
//                            reset CPU" (WDE). The appendix spells the clear value "Axx5". [SIB 3.5, 25.9]
// Reset types [SIB 25.9]: a watchdog clear error ("mode protection") resets the CPU only, the
// peripherals keep their state. A timeout resets the target WDGS selects. A system reset returns
// every peripheral to its initial state except SRAM and palette RAM.
// Modelling choices (not stated by the guide):
//   - "write once": once WDGEN is 1, writes can't change bits 15 and 14 until a system reset;
//     WDGPD stays writable;
//   - clear values are accepted as Axx5 (high nibble A, low nibble 5), as the appendix says;
//     writes to the clear register while the watchdog is off do nothing;
//   - the guide says a system reset returns "all the flags ... including reset flag" to their initial
//     state, which would hide WDG after a timeout. The model keeps the flag of the reset that just
//     happened (the internal ROM checks P_Reset_Flag at 0xF046 and clears it either way);
//   - the count runs on emulated time (the guide doesn't name its clock).
// The Furby firmware never enables the watchdog for normal running: it writes 0x8000 then 0xA000
// to reset the chip on purpose (F_0618B9, F_066292, F_06652F: after a DLC activate/deactivate),
// and 0xA005 inside its SPI flash reads (F_078253) and F_082DFA / F_08DB10.
#pragma once

#include <cstdint>
#include <string>

#include "furby/gpl162004a.h"

namespace furby {

class GplWatchdog : public GplIoHandler {
 public:
  enum : uint16_t { P_Reset_Flag = 0x7806, P_Watchdog_Ctrl = 0x780A, P_Watchdog_Clear = 0x780B };
  enum : uint16_t { kLVR = 0x0001, kMPE = 0x0004, kWDE = 0x0008, kWDG = 0x0010 };
  enum class Reset { None, Cpu, System };

  bool io_read(uint16_t addr, uint16_t* value) override;
  bool io_write(uint16_t addr, uint16_t value) override;
  void advance(uint64_t cycles, uint32_t sysclk_hz);
  uint64_t cycles_to_event(uint32_t sysclk_hz) const;  // lower bound (lazy stepping)

  bool enabled() const { return ctrl_ & 0x8000; }
  bool cpu_target() const { return ctrl_ & 0x4000; }
  double period_s() const;
  uint16_t ctrl() const { return ctrl_; }
  uint16_t flags() const { return flags_; }
  double count_s() const { return count_; }

  // A reset the chip has to perform now (set by a timeout or a bad clear write). The machine
  // takes it with take_reset() and performs it; `reason` describes it.
  Reset pending() const { return pending_; }
  Reset take_reset() {
    const Reset r = pending_;
    pending_ = Reset::None;
    return r;
  }
  std::string reason;
  // System reset: watchdog off, count 0. The flag of the reset in progress is kept.
  void system_reset();

  uint64_t clears = 0, timeouts = 0, clear_errors = 0;

 private:
  void request(Reset r, uint16_t flag, std::string why);
  uint16_t ctrl_ = 0, flags_ = 0;
  double count_ = 0;  // seconds since the last clear / enable
  Reset pending_ = Reset::None;
};

}  // namespace furby
