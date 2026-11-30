// GeneralPlus NAND flash-translation layer (read side) as found on the
// Furby Connect. Reverse-engineered from the furbhax dump and verified against
// the on-flash L2P tables (blocks 490/871) - see docs/hardware-review.md and
// extracted/README.md.
//
// Spare area (first 8 bytes of each page's 64-byte OOB):
//   [0]    0xFF good block (0x00 = factory bad)
//   [1]    per-logical-block rewrite counter
//   [2..3] logical block number, LE16, 0..511 within a zone
//   [4]    0xBB (absent on some zone-A blocks)
//   [6..7] logical page in block, LE16 (0xFFFF = same as physical page)
// Zone A = physical blocks 0..575 -> volume blocks 0..511,
// Zone B = physical blocks 576..1023 -> volume blocks 512..
// Write-side behaviour (allocation, garbage collection, table updates) is
// not known and not implemented.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace furby {

struct FtlStats {
  unsigned mapped_blocks = 0;     // volume blocks with data
  unsigned duplicate_blocks = 0;  // volume blocks with >1 physical copy
  unsigned bad = 0, erased = 0, foreign = 0, out_of_range = 0;
};

class GpFtl {
 public:
  static constexpr unsigned kZoneSplit = 576;
  static constexpr unsigned kBytesPerBlock = 64 * 2048;

  // `raw` = NAND image with spare (TC58BVG0S3HTA00 layout). Returns the
  // logical volume (sectors of 512 bytes, unmapped areas read as 0xFF).
  // page_map (optional): for every volume page (2,048 bytes), the raw NAND page whose data it holds
  // (the copy that won), or -1. Used to write edits back in place (rom_editor.h).
  static std::vector<uint8_t> rebuild(const uint8_t* raw, size_t len, FtlStats* stats,
                                      std::vector<int>* vblock_to_phys = nullptr,
                                      std::vector<int32_t>* page_map = nullptr);
};

}  // namespace furby
