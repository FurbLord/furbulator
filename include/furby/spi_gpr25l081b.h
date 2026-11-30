// GeneralPlus GPR25L081B 8 Mbit SPI NOR flash (MX25L8006E compatible).
// Source: datasets/furbhax/datasheets/GPR25L081BV11_ds.pdf (v1.1, Dec 2010).
//
// Implemented commands [Table 4]: WREN 06, WRDI 04, RDSR 05, WRSR 01, READ 03,
// FAST_READ 0B, DREAD 3B (data returned bytewise), SE 20 (4 KB), BE 52/D8
// (64 KB), CE 60/C7, PP 02 (256-byte page, wraps within the page), DP B9,
// RDP/RES AB (ID 0x13), RDID 9F (C2 20 14), REMS 90 (C2 / 13).
// Status register: SRWD bit7, BP2-BP0 bits 4..2, WEL bit1, WIP bit0.
// Block protection per "Protected Area Sizes" (BP level -> protected 64 KB blocks).
// Operations complete instantly (WIP never reads 1).
// Not specified by the datasheet, chosen here: READ wraps at the end of the
// array; RDID repeats C2 20 14 while clocked (the furbhax dump shows exactly
// this repeating pattern); reads after the ID bytes otherwise return 0xFF.
// Not implemented: secured OTP / security register (B1, C1, 2B, 2F) and RDDMC
// (5A) - their contents are not documented; these commands are ignored.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "furby/spi_device.h"

namespace furby {

class SpiGpr25l081b : public SpiDevice {
 public:
  static constexpr size_t kSize = 1u << 20;
  static constexpr unsigned kSector = 4096, kBlock = 65536, kPage = 256;
  static constexpr uint8_t kRdid[3] = {0xC2, 0x20, 0x14};
  static constexpr uint8_t kResId = 0x13;

  SpiGpr25l081b();  // erased (0xFF), status 0

  bool load(const std::string& path, std::string* err);
  bool load(const std::vector<uint8_t>& image, std::string* err);  // e.g. from a ROM pack
  bool save(const std::string& path, std::string* err) const;
  std::vector<uint8_t>& data() { return mem_; }

  // CS# low = selected. Instructions that the datasheet executes on CS# high
  // (WREN, WRDI, WRSR, SE, BE, CE, PP, DP, RDP) run on deselect, and only if
  // CS# rose on a byte boundary with the documented byte count.
  void select(bool cs_low) override;
  uint8_t transfer(uint8_t mosi) override;
  void set_write_protect(bool wp_low) { wp_low_ = wp_low; }
  uint8_t status() const { return status_; }
  bool deep_power_down() const { return dp_; }
  // Instructions completed per opcode (counted on deselect) and bytes changed by erase / program.
  unsigned long long cmd_count[256] = {};
  unsigned long long bytes_erased = 0, bytes_programmed = 0;

 private:
  bool protected_addr(uint32_t a) const;
  void execute_on_deselect();

  std::vector<uint8_t> mem_;
  uint8_t status_ = 0;
  bool wp_low_ = false;
  bool selected_ = false;
  bool dp_ = false;
  uint8_t cmd_ = 0;
  size_t count_ = 0;  // bytes transferred in this selection
  uint32_t addr_ = 0;
  uint8_t wrsr_val_ = 0;
  std::vector<std::pair<uint32_t, uint8_t>> pp_;  // page program buffer (offset in page, data)
};

}  // namespace furby
