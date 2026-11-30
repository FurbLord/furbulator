// .fcpatch: a mod as a patch against an unmodified ROM pack (the ROM Creator's answer to IPS/BPS, which
// can't address files this large: Base.CEL alone is 27 MB).
//
//   "FCPATCH2"  u32 file count
//   per file:   u16 path length, path (UTF-8), u32 base size, u32 CRC-32 of the base file, u32 new size,
//               u32 run count, runs: u32 offset, u32 length, bytes
//               (a file whose size changes is resized first; its new bytes start as 0)
//   firmware:   u8 present; if 1: u8 guard, u32 sleep half-seconds, u32 script length, script
//   u32 CRC-32 of everything before it
//
// Applying checks each file's size and base CRC, so a patch only goes onto the ROM it was made from
// (unless forced), and the whole patch's CRC.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "furby/rom_editor.h"

namespace furby::patch {

struct Summary {
  size_t files = 0, runs = 0, bytes = 0;
  bool firmware = false;
};

// Differences of `mod` against `base` (files present in both; byte runs closer than 16 bytes are merged). The firmware settings are included when they differ.
bool make(const RomImage& base, const RomImage& mod, std::vector<uint8_t>* out, Summary* sum, std::string* err);
// Checks then applies (all-or-nothing for the checks; writes go through RomImage::write_range, so they are
// journaled). force skips the base-CRC check.
bool apply(RomImage& img, const std::vector<uint8_t>& patch, bool force, Summary* sum, std::string* err);

uint32_t crc32(const uint8_t* p, size_t n);

}  // namespace furby::patch

namespace furby::restore {

// Restore points (the ROM Creator's restore system): each point is a position in RomImage::journal plus
// the firmware settings at that moment. They are kept in PACK.frestore next to a saved pack, with the
// journal, so a later session can still go back to any earlier state (down to the stock ROM it started
// from).
struct Point {
  std::string desc, when;
  uint64_t journal = 0;
  bool guard = false;
  unsigned sleep_halfsec = 120;
  std::string script;
};
std::string sidecar(const std::string& pack_path);  // PACK.frestore
bool save(const std::string& path, const RomImage& img, const std::vector<Point>& points, std::string* err);
// Loads points + journal into img.journal; fails (leaving img untouched) if the file doesn't match the
// pack's current contents (the newest write of every journaled range must still be there).
bool load(const std::string& path, RomImage& img, std::vector<Point>* points, std::string* err);

}  // namespace furby::restore
