// Furby ROM pack (.fcrom): one file holding every dump the emulator needs to boot.
//
// File layout (all integers little-endian), format version 1:
//
//   Header, 32 bytes
//     0   char[8]  magic "FURBYROM"
//     8   u16      format version (1)
//     10  u16      header size in bytes (32)
//     12  u32      section count
//     16  u32      flags (0)
//     20  u32      CRC-32 of the whole section table
//     24  u64      reserved (0)
//   Section table, 48 bytes per section, right after the header
//     0   u32      type (Section below)
//     4   u32      flags: bit 0 = data is zlib-compressed
//     8   u64      file offset of the data
//     16  u64      stored size (as in the file)
//     24  u64      original size (after decompression)
//     32  u32      CRC-32 of the original data
//     36  u32      reserved (0)
//     40  u64      reserved (0)
//   Section data, at the offsets given (in table order, no padding).
//
// Section types and their required sizes:
//   1 Info         UTF-8 text, "key: value" lines (name, created, source files, tool)
//   2 Nand         raw TC58BVG0S3 dump with spare area: 65536 pages x 2112 = 138,412,032 bytes
//   3 SpiDump      raw GPR25L081B SPI NOR dump: 1,048,576 bytes
//   4 SpiImage     GameCode.bin: placed at offset 0 of an erased SPI NOR (an assumption, as with
//                  furbyemu --spi-from-image); at most 1,048,576 bytes
//   5 InternalRom  GPL162004A internal ROM 0x008000-0x017FFF: 131,072 bytes (words, little-endian)
//   6, 7, 8        written by the ROM editor (rom_editor.h): patch script source (text), the original
//                  GameCode.bin the firmware is rebuilt from, editor settings (text). Optional.
// A pack needs Nand and one of SpiDump / SpiImage; InternalRom enables the real boot ROM and
// speech decoding. Unknown section types are kept by readers and ignored by the emulator, so later
// versions can add sections without breaking older readers.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace furby::rompack {

enum class Section : uint32_t { Info = 1, Nand = 2, SpiDump = 3, SpiImage = 4, InternalRom = 5 };

const char* section_name(uint32_t type);

struct SectionInfo {  // one section table entry
  uint32_t type = 0, flags = 0, crc = 0;
  uint64_t offset = 0, stored = 0, size = 0;
};

struct Pack {
  struct Entry {
    uint32_t type;
    std::vector<uint8_t> data;
  };
  std::vector<Entry> sections;
  const std::vector<uint8_t>* find(Section s) const;
  void set(Section s, std::vector<uint8_t> data);  // replace or add
  std::string info() const;                         // the Info text, or ""
};

constexpr char kMagic[8] = {'F', 'U', 'R', 'B', 'Y', 'R', 'O', 'M'};
constexpr uint16_t kVersion = 1;

// Checks section sizes and that a bootable set is present (false + *err otherwise).
bool validate(const Pack& p, std::string* err);
// level: zlib level 0-9 (0 = store uncompressed). Sections that don't shrink are stored as-is.
bool write(const std::string& path, const Pack& p, int level, std::string* err);
// Reads and decompresses every section, verifying all CRCs and sizes.
bool read(const std::string& path, Pack* p, std::string* err);
// Reads only the header and section table (fast; no decompression).
bool read_table(const std::string& path, std::vector<SectionInfo>* table, uint16_t* version, std::string* err);
// Pulls what a pack needs out of a raw NAND dump: /GameCode.bin from the NAND's FAT volume (after
// the FTL), and the internal ROM from the save-slot memory dumps (/Slots/*.SLT hold memory from
// word 0 up, so bytes 0x10000-0x2FFFF are the ROM 0x008000-0x017FFF; slots with the ROM reset vector
// 0xF000 at 0x00FFF7 vote, the most common copy wins). Either output may be null. A missing ROM is
// not an error (rom is left empty). *report gets one line per item.
bool extract_from_nand(const std::vector<uint8_t>& nand, std::vector<uint8_t>* gamecode, std::vector<uint8_t>* rom,
                       std::string* report, std::string* err);
// True if the file starts with the pack magic.
bool is_pack(const std::string& path);

uint32_t crc32(const uint8_t* data, size_t n);

}  // namespace furby::rompack
