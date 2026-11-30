// Toshiba TC58BVG0S3HTA00 1 Gbit SLC NAND (BENAND, on-die ECC).
// Source: datasets/furbhax/datasheets/TC58BVG0S3HTA00.pdf (2012-08-31C).
//
// Modelled at the command / address / data cycle level (datasheet Table 2/3):
//   00-30 Read, 05-E0 column change (out), 80-10 Auto Page Program,
//   85 column change (in), 00-35 / 85-10 copy-back, 60-D0 Auto Block Erase,
//   90 ID Read (98 F1 80 15 F2), 70 Status Read, 7A ECC Status Read, FF Reset.
//   Address: 2 column cycles (CA0-CA11) + 2 row cycles (PA0-PA15) [Table 1].
//   Status: I/O1 pass/fail, I/O6+I/O7 ready, I/O8 = 1 not write-protected [Table 6].
// Not modelled: timing (tR/tPROG/tBERS complete instantly), bit errors (ECC
// status always "no error"), program-disturb / wear.
#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace furby {

class NandTc58bvg0s3 {
 public:
  static constexpr unsigned kMain = 2048, kSpare = 64, kPageSize = kMain + kSpare;
  static constexpr unsigned kPagesPerBlock = 64, kBlocks = 1024;
  static constexpr unsigned kPages = kPagesPerBlock * kBlocks;
  static constexpr size_t kImageSize = size_t(kPageSize) * kPages;  // 138,412,032
  static constexpr uint8_t kId[5] = {0x98, 0xF1, 0x80, 0x15, 0xF2};

  NandTc58bvg0s3();  // fully erased (0xFF)

  // Raw image: 65536 pages x 2112 bytes (main + spare), as dumped by a programmer.
  bool load(const std::string& path, std::string* err);
  bool load(const std::vector<uint8_t>& image, std::string* err);  // e.g. from a ROM pack
  bool save(const std::string& path, std::string* err) const;
  const uint8_t* image() const { return mem_.data(); }
  uint8_t* image() { return mem_.data(); }

  // Pin-level cycles (CLE / ALE / data). WP# low = protected.
  void command(uint8_t cmd);
  void address(uint8_t a);
  void write_data(uint8_t d);
  uint8_t read_data();
  void set_write_protect(bool wp_low) { wp_low_ = wp_low; }
  bool ready() const { return true; }
  uint8_t status() const;

  // Convenience: full read sequence (00h, 4 addr, 30h) + n data reads.
  std::vector<uint8_t> read_page(unsigned page, unsigned column = 0, unsigned n = kPageSize);

  // Called with the raw page number on every page read (read confirm 30h/35h); e.g. the ROM
  // editor's "which graphics are on screen" (rom_editor.h, RomImage::locate).
  std::function<void(unsigned page)> on_page_read;
  uint64_t pages_programmed = 0, blocks_erased = 0;  // completed program / erase operations

 private:
  enum class Mode { Idle, Data, Status, Id, Ecc };
  enum class Pending { None, Read, ColOut, Program, ColIn, Erase, Id };

  void load_register(unsigned page);

  std::vector<uint8_t> mem_;
  std::vector<uint8_t> reg_;  // 2112-byte page register
  Mode mode_ = Mode::Idle;
  Pending pending_ = Pending::None;
  std::vector<uint8_t> addr_;
  unsigned col_ = 0, row_ = 0;
  unsigned out_idx_ = 0;
  bool fail_ = false;
  bool wp_low_ = false;
  bool copyback_ = false;
};

}  // namespace furby
