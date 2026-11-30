#include "furby/rom_pack.h"

#include <algorithm>
#include <cstring>
#include <fstream>
#include <map>

#include "furby/fat32.h"
#include "furby/gp_ftl.h"
#include "furby/nand_tc58bvg0s3.h"
#include "miniz.h"  // zlib-format deflate (third_party/miniz), so no system zlib is needed

namespace furby::rompack {

namespace {

constexpr size_t kHeaderSize = 32, kEntrySize = 48;
constexpr uint32_t kFlagZlib = 1;
constexpr uint64_t kNandSize = 138412032, kSpiSize = 1048576, kRomSize = 131072;

void put16(std::vector<uint8_t>& b, uint16_t v) {
  b.push_back(uint8_t(v));
  b.push_back(uint8_t(v >> 8));
}
void put32(std::vector<uint8_t>& b, uint32_t v) {
  for (int i = 0; i < 4; ++i) b.push_back(uint8_t(v >> (8 * i)));
}
void put64(std::vector<uint8_t>& b, uint64_t v) {
  for (int i = 0; i < 8; ++i) b.push_back(uint8_t(v >> (8 * i)));
}
uint16_t get16(const uint8_t* p) { return uint16_t(p[0] | p[1] << 8); }
uint32_t get32(const uint8_t* p) { return uint32_t(p[0]) | uint32_t(p[1]) << 8 | uint32_t(p[2]) << 16 | uint32_t(p[3]) << 24; }
uint64_t get64(const uint8_t* p) { return uint64_t(get32(p)) | uint64_t(get32(p + 4)) << 32; }

bool parse_table(std::ifstream& f, const std::string& path, std::vector<SectionInfo>* table, uint16_t* version,
                 std::string* err) {
  uint8_t h[kHeaderSize];
  if (!f.read(reinterpret_cast<char*>(h), kHeaderSize) || std::memcmp(h, kMagic, 8) != 0) {
    *err = path + ": not a Furby ROM pack (no FURBYROM header)";
    return false;
  }
  const uint16_t ver = get16(h + 8), hsize = get16(h + 10);
  const uint32_t count = get32(h + 12), table_crc = get32(h + 20);
  if (version) *version = ver;
  if (ver != kVersion) {
    *err = path + ": pack format version " + std::to_string(ver) + " is not supported (this build reads version " +
           std::to_string(kVersion) + ")";
    return false;
  }
  if (hsize < kHeaderSize || count == 0 || count > 1024) {
    *err = path + ": damaged pack header";
    return false;
  }
  f.seekg(std::streamoff(hsize));
  std::vector<uint8_t> t(size_t(count) * kEntrySize);
  if (!f.read(reinterpret_cast<char*>(t.data()), std::streamsize(t.size())) || crc32(t.data(), t.size()) != table_crc) {
    *err = path + ": damaged section table (CRC mismatch)";
    return false;
  }
  f.seekg(0, std::ios::end);
  const uint64_t file_size = uint64_t(f.tellg());
  table->clear();
  for (uint32_t i = 0; i < count; ++i) {
    const uint8_t* e = t.data() + size_t(i) * kEntrySize;
    SectionInfo s;
    s.type = get32(e);
    s.flags = get32(e + 4);
    s.offset = get64(e + 8);
    s.stored = get64(e + 16);
    s.size = get64(e + 24);
    s.crc = get32(e + 32);
    if (s.offset > file_size || s.stored > file_size - s.offset) {
      *err = path + ": section " + std::to_string(i) + " (" + section_name(s.type) + ") runs past the end of the file";
      return false;
    }
    table->push_back(s);
  }
  return true;
}

}  // namespace

uint32_t crc32(const uint8_t* data, size_t n) {
  mz_ulong c = MZ_CRC32_INIT;
  while (n) {
    const size_t chunk = n > 0x40000000 ? 0x40000000 : n;
    c = mz_crc32(c, data, chunk);
    data += chunk;
    n -= chunk;
  }
  return uint32_t(c);
}

const char* section_name(uint32_t type) {
  switch (Section(type)) {
    case Section::Info: return "info";
    case Section::Nand: return "NAND";
    case Section::SpiDump: return "SPI NOR dump";
    case Section::SpiImage: return "SPI image (GameCode.bin)";
    case Section::InternalRom: return "internal ROM";
  }
  switch (type) {  // written by the ROM editor (rom_editor.h)
    case 6: return "patch script (ROM editor)";
    case 7: return "original GameCode (ROM editor)";
    case 8: return "editor settings (ROM editor)";
  }
  return "unknown";
}

const std::vector<uint8_t>* Pack::find(Section s) const {
  for (const auto& e : sections)
    if (e.type == uint32_t(s)) return &e.data;
  return nullptr;
}

void Pack::set(Section s, std::vector<uint8_t> data) {
  for (auto& e : sections)
    if (e.type == uint32_t(s)) {
      e.data = std::move(data);
      return;
    }
  sections.push_back({uint32_t(s), std::move(data)});
}

std::string Pack::info() const {
  const auto* i = find(Section::Info);
  return i ? std::string(i->begin(), i->end()) : std::string();
}

bool validate(const Pack& p, std::string* err) {
  const auto* nand = p.find(Section::Nand);
  const auto* dump = p.find(Section::SpiDump);
  const auto* img = p.find(Section::SpiImage);
  const auto* rom = p.find(Section::InternalRom);
  if (!nand) return *err = "pack has no NAND section", false;
  if (nand->size() != kNandSize) return *err = "NAND section must be 138,412,032 bytes (raw dump with spare area)", false;
  if (!dump && !img) return *err = "pack needs an SPI NOR dump or a GameCode.bin image", false;
  if (dump && dump->size() != kSpiSize) return *err = "SPI NOR dump must be 1,048,576 bytes", false;
  if (img && (img->empty() || img->size() > kSpiSize)) return *err = "SPI image must be 1 to 1,048,576 bytes", false;
  if (rom && rom->size() != kRomSize) return *err = "internal ROM must be 131,072 bytes (0x008000-0x017FFF)", false;
  return true;
}

bool write(const std::string& path, const Pack& p, int level, std::string* err) {
  if (!validate(p, err)) return false;
  struct Out {
    SectionInfo info;
    std::vector<uint8_t> stored;  // empty = store the original
  };
  std::vector<Out> outs;
  uint64_t offset = kHeaderSize + kEntrySize * p.sections.size();
  for (const auto& s : p.sections) {
    Out o;
    o.info.type = s.type;
    o.info.size = s.data.size();
    o.info.crc = crc32(s.data.data(), s.data.size());
    if (level > 0 && !s.data.empty()) {
      mz_ulong n = mz_compressBound(mz_ulong(s.data.size()));
      o.stored.resize(n);
      if (mz_compress2(o.stored.data(), &n, s.data.data(), mz_ulong(s.data.size()), level) != MZ_OK) {
        *err = std::string("zlib could not compress the ") + section_name(s.type) + " section";
        return false;
      }
      o.stored.resize(n);
      if (o.stored.size() < s.data.size()) o.info.flags |= kFlagZlib;
      else o.stored.clear();
    }
    o.info.stored = (o.info.flags & kFlagZlib) ? o.stored.size() : s.data.size();
    o.info.offset = offset;
    offset += o.info.stored;
    outs.push_back(std::move(o));
  }
  std::vector<uint8_t> table;
  for (const auto& o : outs) {
    put32(table, o.info.type);
    put32(table, o.info.flags);
    put64(table, o.info.offset);
    put64(table, o.info.stored);
    put64(table, o.info.size);
    put32(table, o.info.crc);
    put32(table, 0);
    put64(table, 0);
  }
  std::vector<uint8_t> header(kMagic, kMagic + 8);
  put16(header, kVersion);
  put16(header, uint16_t(kHeaderSize));
  put32(header, uint32_t(outs.size()));
  put32(header, 0);
  put32(header, crc32(table.data(), table.size()));
  put64(header, 0);
  std::ofstream f(path, std::ios::binary | std::ios::trunc);
  if (!f) return *err = "cannot create " + path, false;
  f.write(reinterpret_cast<const char*>(header.data()), std::streamsize(header.size()));
  f.write(reinterpret_cast<const char*>(table.data()), std::streamsize(table.size()));
  for (size_t i = 0; i < outs.size(); ++i) {
    const auto& d = (outs[i].info.flags & kFlagZlib) ? outs[i].stored : p.sections[i].data;
    f.write(reinterpret_cast<const char*>(d.data()), std::streamsize(d.size()));
  }
  if (!f.good()) return *err = "write error on " + path, false;
  return true;
}

bool read_table(const std::string& path, std::vector<SectionInfo>* table, uint16_t* version, std::string* err) {
  std::ifstream f(path, std::ios::binary);
  if (!f) return *err = "cannot open " + path, false;
  return parse_table(f, path, table, version, err);
}

bool read(const std::string& path, Pack* p, std::string* err) {
  std::ifstream f(path, std::ios::binary);
  if (!f) return *err = "cannot open " + path, false;
  std::vector<SectionInfo> table;
  if (!parse_table(f, path, &table, nullptr, err)) return false;
  p->sections.clear();
  for (const auto& s : table) {
    if (s.size > (uint64_t(1) << 32)) return *err = path + ": section too large", false;
    std::vector<uint8_t> stored(size_t(s.stored));
    f.clear();
    f.seekg(std::streamoff(s.offset));
    if (!f.read(reinterpret_cast<char*>(stored.data()), std::streamsize(stored.size())))
      return *err = path + ": cannot read the " + section_name(s.type) + " section", false;
    std::vector<uint8_t> data;
    if (s.flags & kFlagZlib) {
      data.resize(size_t(s.size));
      mz_ulong n = mz_ulong(s.size);
      if (mz_uncompress(data.data(), &n, stored.data(), mz_ulong(stored.size())) != MZ_OK || n != s.size)
        return *err = path + ": the " + section_name(s.type) + " section does not decompress", false;
    } else {
      if (s.stored != s.size) return *err = path + ": damaged " + section_name(s.type) + " section", false;
      data = std::move(stored);
    }
    if (crc32(data.data(), data.size()) != s.crc)
      return *err = path + ": the " + section_name(s.type) + " section is damaged (CRC mismatch)", false;
    p->sections.push_back({s.type, std::move(data)});
  }
  return validate(*p, err);
}

bool extract_from_nand(const std::vector<uint8_t>& nand, std::vector<uint8_t>* gamecode, std::vector<uint8_t>* rom,
                       std::string* report, std::string* err) {
  if (nand.size() != NandTc58bvg0s3::kImageSize) return *err = "NAND dump must be 138,412,032 bytes", false;
  FtlStats stats;
  const std::vector<uint8_t> vol = GpFtl::rebuild(nand.data(), nand.size(), &stats);
  Fat32 fat;
  if (!fat.open(&vol, err)) return *err = "NAND filesystem: " + *err, false;
  if (gamecode) {
    if (!fat.read("/GameCode.bin", gamecode, err)) return *err = "GameCode.bin not found in the NAND: " + *err, false;
    *report += "GameCode.bin: " + std::to_string(gamecode->size()) + " bytes from the NAND filesystem\n";
  }
  if (rom) {
    // Save-slot files are memory dumps of 0x000000 upwards (byte offset = word address * 2); the
    // internal ROM 0x008000-0x017FFF is bytes 0x10000-0x2FFFF. Candidates must hold the ROM's reset
    // vector 0xF000 at 0x00FFF7; the copy most slots agree on wins.
    std::vector<Fat32::Entry> slots;
    std::string e2;
    std::map<std::vector<uint8_t>, int> votes;
    int candidates = 0;
    if (fat.list("/Slots", &slots, &e2)) {
      for (const auto& s : slots) {
        if (s.dir || s.size < 0x30000) continue;
        std::vector<uint8_t> d;
        if (!fat.read("/Slots/" + s.name, &d, &e2) || d.size() < 0x30000) continue;
        std::vector<uint8_t> seg(d.begin() + 0x10000, d.begin() + 0x30000);
        const size_t v = 2 * (0xFFF7 - 0x8000);
        if ((seg[v] | seg[v + 1] << 8) != 0xF000) continue;
        ++candidates;
        ++votes[seg];
      }
    }
    if (votes.empty()) {
      *report += "internal ROM: no save slot holds it (the pack will use the HLE boot, without speech)\n";
      rom->clear();
    } else {
      const auto best = std::max_element(votes.begin(), votes.end(),
                                         [](const auto& a, const auto& b) { return a.second < b.second; });
      *rom = best->first;
      *report += "internal ROM: from the save slots, " + std::to_string(best->second) + " of " +
                 std::to_string(candidates) + " candidate copies identical\n";
    }
  }
  return true;
}

bool is_pack(const std::string& path) {
  std::ifstream f(path, std::ios::binary);
  char m[8] = {};
  return f.read(m, 8) && std::memcmp(m, kMagic, 8) == 0;
}

}  // namespace furby::rompack
