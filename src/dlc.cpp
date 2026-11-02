#include "furby/dlc.h"

namespace furby {

bool Dlc::parse(const std::vector<uint8_t>& d, std::string* err) {
  static const uint8_t kFurby[10] = {'F', 0, 'U', 0, 'R', 0, 'B', 0, 'Y', 0};
  if (d.size() < kData || !std::equal(kFurby, kFurby + 10, d.begin())) {
    if (err) *err = "not a FURBY DLC";
    return false;
  }
  auto le32 = [&](size_t o) {
    return uint32_t(d[o] | (d[o + 1] << 8) | (d[o + 2] << 16) | (uint32_t(d[o + 3]) << 24));
  };
  magic = le32(0x20);
  sections.clear();
  uint32_t off = kData;
  for (uint32_t i = 0; i < kEntries; ++i) {
    const size_t e = kTable + i * kEntry;
    bool blank = true;
    for (size_t k = 0; k < kEntry; ++k) blank &= d[e + k] == 0;
    if (blank) continue;
    std::string name;
    for (size_t k = 0; k < 26; k += 2) {
      const uint16_t c = uint16_t(d[e + k] | (d[e + k + 1] << 8));
      if (c == 0) break;
      name += (c >= 0x20 && c < 0x7F) ? char(c) : '?';
    }
    const uint32_t id = le32(e + 26), size = le32(e + 30);
    sections.push_back({i, name, id, off, size});
    off += size;
  }
  return true;
}

}  // namespace furby
