#include "furby/gpl_watchdog.h"

#include <cmath>
#include <cstdio>

namespace furby {

double GplWatchdog::period_s() const {
  switch (ctrl_ & 7) {
    case 0: return 2.0;
    case 1: return 1.0;
    case 2: return 0.5;
    case 3: return 0.25;
    case 4: case 6: return 0.125;
    default: return 62.5;  // 101, 111
  }
}

void GplWatchdog::request(Reset r, uint16_t flag, std::string why) {
  flags_ |= flag;
  if (pending_ == Reset::System) return;  // a system reset already covers a CPU reset
  pending_ = r;
  reason = std::move(why);
}

bool GplWatchdog::io_read(uint16_t a, uint16_t* v) {
  switch (a) {
    case P_Reset_Flag: *v = flags_; return true;
    case P_Watchdog_Ctrl: *v = ctrl_; return true;
    case P_Watchdog_Clear: *v = 0; return true;  // write-only (WDGC "W"); reads as 0 here
    default: return false;
  }
}

bool GplWatchdog::io_write(uint16_t a, uint16_t v) {
  switch (a) {
    case P_Reset_Flag:
      flags_ &= uint16_t(~(v & (kLVR | kMPE | kWDE | kWDG)));  // write 1 = clear
      return true;
    case P_Watchdog_Ctrl:
      if (enabled()) {
        ctrl_ = uint16_t((ctrl_ & 0xC000) | (v & 7));  // WDGEN / WDGS are write-once
      } else {
        ctrl_ = uint16_t(v & 0xC007);
        count_ = 0;
      }
      return true;
    case P_Watchdog_Clear:
      if (!enabled()) return true;
      if ((v & 0xF00F) == 0xA005) {
        count_ = 0;
        ++clears;
      } else {
        ++clear_errors;
        char b[96];
        std::snprintf(b, sizeof b, "watchdog clear error: wrote %04X, not Axx5 (WDE, CPU reset)", v);
        request(Reset::Cpu, kWDE, b);
      }
      return true;
    default: return false;
  }
}

void GplWatchdog::advance(uint64_t cycles, uint32_t hz) {
  if (!enabled() || !hz) return;
  count_ += double(cycles) / double(hz);
  if (count_ >= period_s()) {
    count_ = 0;
    ++timeouts;
    char b[96];
    std::snprintf(b, sizeof b, "watchdog timeout after %.3f s (WDG, %s reset)", period_s(),
                  cpu_target() ? "CPU" : "system");
    request(cpu_target() ? Reset::Cpu : Reset::System, kWDG, b);
  }
}

uint64_t GplWatchdog::cycles_to_event(uint32_t hz) const {
  if (!enabled()) return UINT64_MAX;
  const double left = period_s() - count_;
  return left <= 0 ? 1 : uint64_t(std::ceil(left * double(hz)));
}

void GplWatchdog::system_reset() {
  ctrl_ = 0;
  count_ = 0;
}

}  // namespace furby
