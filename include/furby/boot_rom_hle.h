// High-level emulation of the GPL162004A internal boot ROM.
//
// The ROM image has never been dumped. Its behaviour is documented in the
// GPL162004A-507A/GPL162005A-707A Code Reference Manual V1.0 [CR]
// (datasets/generalplus-docs/), which is what this follows:
//
//   reset -> install ISR forwarding (vectors -> RAM 0x6FEA..0x6FFE)      [CR §7]
//         -> IOE15 high: USB service loop                               [CR §1, §6]   (not modelled)
//         -> NAND boot: ID check, "GPnandnand" header in page 0 of
//            blocks 0..N (N = 8 for NAND0, 10 otherwise)                 [CR §2]
//         -> NOR boot: "GPnornorno" at 0x20000, jump 0x20020            [CR §3]
//         -> SPI boot: RDID byte 1 = 0xC2 -> read header at SPI 0,
//            "GPspispisp", copy Sector count * 512 B to DesAddr         [CR §4]
//         -> SDC boot                                                    [CR §5]       (not modelled)
//         -> IOB8 high: USB service loop, else fill RAM 0x0000-0x0009
//            with 3337 4774 5A59 6824 1793 + MCS0..4 and halt            [CR §5.3]
//   On a valid header: header words 5..20 are written to their control
//   registers, the image is copied, and the CPU jumps to DesAddr + 0x20.
//
// Not modelled: ECC verification of NAND boot pages (the SLC ECC/BCH formats
// are not documented), NAND ROM and SPI-MCU boot variants, SDC boot, the USB
// service loop, clock/timing changes, wake-up-from-halt paths, and the ROM's
// speech libraries.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "furby/gpl162004a.h"
#include "furby/nand_tc58bvg0s3.h"
#include "furby/spi_gpr25l081b.h"

namespace furby {

// 32-word boot header shared by NAND/NOR/SPI/SDC boot [CR §2.2, §4.2].
struct GplBootHeader {
  enum class Kind { None, Nand, Nor, Spi, Sdc };
  uint16_t w[32] = {};

  static GplBootHeader from_bytes(const uint8_t* p);  // little-endian words
  Kind kind() const;
  uint16_t mcs(unsigned n) const { return w[5 + n]; }
  uint32_t des_addr() const { return (uint32_t(w[11]) << 16) | w[10]; }
  uint16_t sector_count() const { return w[12]; }
  uint32_t entry() const { return des_addr() + 0x20; }
  std::string describe() const;
};

class BootRomHle {
 public:
  enum class Outcome { Booted, UsbServiceLoop, Halted };
  struct Report {
    Outcome outcome = Outcome::Halted;
    GplBootHeader::Kind source = GplBootHeader::Kind::None;
    GplBootHeader header;
    uint32_t entry = 0;
    std::vector<std::string> log;  // human-readable trace of the boot flow
  };

  // Optional boot media; null = not present on the board.
  NandTc58bvg0s3* nand = nullptr;
  SpiGpr25l081b* spi = nullptr;

  Report run(Gpl162004a& soc);

 private:
  bool try_nand(Gpl162004a& soc, Report* r);
  bool try_nor(Gpl162004a& soc, Report* r);
  bool try_spi(Gpl162004a& soc, Report* r);
  void apply_header(Gpl162004a& soc, const GplBootHeader& h, Report* r);
  void jump(Gpl162004a& soc, const GplBootHeader& h, GplBootHeader::Kind k, Report* r);
};

}  // namespace furby
