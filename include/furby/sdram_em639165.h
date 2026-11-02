// EtronTech EM639165 SDRAM: 4 banks x 2,097,152 words x 16 bits (16 MiB).
// Source: datasets/furbhax/datasheets/sdram.pdf ("8Mega x 16bits SDRAM",
// 4-bank operation, 4096 refresh cycles / 64 ms).
//
// Only the storage is modelled. The SDRAM command protocol is driven by the
// SoC's SDRAM controller, whose registers and address mapping are not
// documented, so this device is not attached to the CPU bus by default.
#pragma once

#include "furby/bus.h"

namespace furby {

class SdramEm639165 : public Ram {
 public:
  static constexpr unsigned kBanks = 4;
  static constexpr unsigned kWordsPerBank = 2097152;
  static constexpr unsigned kRows = 4096;  // per bank (4096 refresh cycles)
  static constexpr unsigned kWords = kBanks * kWordsPerBank;

  SdramEm639165() : Ram(kWords) {}
};

}  // namespace furby
