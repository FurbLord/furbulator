// Furby Connect DLC container (content DLCs tu*/tr*, firmware DLC fu*, NAND
// slot files). Layout observed on tu003410.dlc, fu001680.dlc and Slots/*.SLT:
//   0x000  "FURBY" UTF-16LE, zero padded to 0x20
//   0x020  u32 magic: 0x12345678 content, 0xD0A6D55C firmware
//   0x028  16 x 38-byte entries: name[26] UTF-16LE, u32 id, u32 size, u32 pad
//   0x288  section data, concatenated in table order (blank entries skipped)
// Section payload formats (CEL/PAL/AMF/...) are not decoded here.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace furby {

struct DlcSection {
  unsigned index;  // table slot 0..15
  std::string name;
  uint32_t id;
  uint32_t offset;
  uint32_t size;
};

struct Dlc {
  static constexpr uint32_t kMagicContent = 0x12345678, kMagicFirmware = 0xD0A6D55C;
  static constexpr uint32_t kTable = 0x28, kEntry = 38, kEntries = 16, kData = 0x288;

  uint32_t magic = 0;
  std::vector<DlcSection> sections;

  // Returns false if `data` is not a FURBY container.
  bool parse(const std::vector<uint8_t>& data, std::string* err);
};

}  // namespace furby
