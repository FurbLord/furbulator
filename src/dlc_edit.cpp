#include "furby/dlc_edit.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <fstream>
#include <iterator>

#include "furby/rom_editor.h"  // png, eyegfx

namespace furby::dlcedit {

namespace {
constexpr uint32_t kTable = 0x28, kEntry = 38, kEntries = 16, kData = 0x288;
constexpr unsigned kCelBytes = 3072, kPalBytes = 128;

uint32_t le32(const std::vector<uint8_t>& d, size_t o) {
  return uint32_t(d[o] | d[o + 1] << 8 | d[o + 2] << 16 | uint32_t(d[o + 3]) << 24);
}
void put32(std::vector<uint8_t>& d, size_t o, uint32_t v) {
  for (int i = 0; i < 4; ++i) d[o + size_t(i)] = uint8_t(v >> (8 * i));
}
std::string upper(std::string s) {
  for (char& c : s) c = char(std::toupper(static_cast<unsigned char>(c)));
  return s;
}
bool slurp(const std::string& p, std::vector<uint8_t>* out, std::string* err) {
  std::ifstream f(p, std::ios::binary);
  if (!f) return *err = "cannot read " + p, false;
  out->assign(std::istreambuf_iterator<char>(f), {});
  return true;
}
}  // namespace

Section* File::find(const std::string& q) {
  const std::string u = upper(q);
  for (auto& s : sections)
    if (upper(s.name) == u) return &s;
  const std::string ext = u[0] == '.' ? u : "." + u;
  for (auto& s : sections) {
    const std::string n = upper(s.name);
    if (n.size() >= ext.size() && n.compare(n.size() - ext.size(), ext.size(), ext) == 0) return &s;
  }
  return nullptr;
}

bool read(const std::vector<uint8_t>& d, File* out, std::string* err) {
  static const uint8_t kFurby[10] = {'F', 0, 'U', 0, 'R', 0, 'B', 0, 'Y', 0};
  if (d.size() < kData || !std::equal(kFurby, kFurby + 10, d.begin())) return *err = "not a FURBY DLC", false;
  for (size_t i = 10; i < 0x20; ++i)
    if (d[i]) return *err = "unexpected bytes after \"FURBY\" in the header", false;
  File f;
  f.magic = le32(d, 0x20);
  f.word24 = le32(d, 0x24);
  size_t off = kData;
  for (uint32_t i = 0; i < kEntries; ++i) {
    const size_t e = kTable + i * kEntry;
    bool blank = true;
    for (size_t k = 0; k < kEntry; ++k) blank &= d[e + k] == 0;
    if (blank) continue;
    Section s;
    s.index = i;
    for (size_t k = 0; k < 26; k += 2) {
      const uint16_t c = uint16_t(d[e + k] | d[e + k + 1] << 8);
      if (!c) break;
      s.name += char(c < 0x80 ? c : '?');
    }
    s.id = le32(d, e + 26);
    const uint32_t size = le32(d, e + 30);
    s.pad = le32(d, e + 34);
    if (off + size > d.size()) {
      char b[96];
      std::snprintf(b, sizeof b, "section %s runs past the end of the file", s.name.c_str());
      return *err = b, false;
    }
    s.data.assign(d.begin() + long(off), d.begin() + long(off + size));
    off += size;
    f.sections.push_back(std::move(s));
  }
  if (off != d.size()) {
    char b[96];
    std::snprintf(b, sizeof b, "%zu bytes after the last section (not kept)", d.size() - off);
    *err = b;  // a warning: the file is still read
  }
  *out = std::move(f);
  return true;
}

std::vector<uint8_t> write(const File& f) {
  std::vector<uint8_t> d(kData, 0);
  const char* furby = "FURBY";
  for (int i = 0; i < 5; ++i) d[size_t(2 * i)] = uint8_t(furby[i]);
  put32(d, 0x20, f.magic);
  put32(d, 0x24, f.word24);
  for (const auto& s : f.sections) {
    const size_t e = kTable + (s.index % kEntries) * kEntry;
    for (size_t k = 0; k < s.name.size() && k < 13; ++k) d[e + 2 * k] = uint8_t(s.name[k]);
    put32(d, e + 26, s.id);
    put32(d, e + 30, uint32_t(s.data.size()));
    put32(d, e + 34, s.pad);
  }
  for (const auto& s : f.sections) d.insert(d.end(), s.data.begin(), s.data.end());
  return d;
}

bool read_file(const std::string& path, File* out, std::string* err) {
  std::vector<uint8_t> d;
  if (!slurp(path, &d, err)) return false;
  std::string warn;
  if (!read(d, out, &warn)) return *err = path + ": " + warn, false;
  return true;
}

bool write_file(const std::string& path, const File& f, std::string* err) {
  const auto d = write(f);
  std::ofstream o(path, std::ios::binary);
  if (!o.write(reinterpret_cast<const char*>(d.data()), std::streamsize(d.size()))) return *err = "cannot write " + path, false;
  return true;
}

bool check_firmware_payload(const File& f, uint32_t* payload_size, std::string* err) {
  const Section* code = nullptr;
  for (const auto& s : f.sections)
    if (upper(s.name) == "DLCCODE.BIN") code = &s;
  if (!code) return *err = "a firmware DLC needs a DLCCode.bin section", false;
  File probe;
  if (!make_firmware(code->data, &probe, err)) return *err = "DLCCode.bin: " + *err, false;
  if (payload_size) *payload_size = uint32_t(code->data.size());
  return true;
}

bool make_firmware(const std::vector<uint8_t>& gc, File* out, std::string* err) {
  static const char kHdr[] = "PGpssiipps";  // "GPspispisp" as 16-bit words, low byte first
  if (gc.size() < 0x40 || !std::equal(kHdr, kHdr + 10, gc.begin()))
    return *err = "not a GameCode image (no GPspispisp boot header)", false;
  if (gc.size() & 1) return *err = "a GameCode image is whole 16-bit words (odd size)", false;
  // The boot ROM copies the image from the 1 MiB SPI boot flash (GPR25L081B); a larger one can't be
  // booted whatever applies the update, so refuse it here rather than stage it on a Furby.
  if (gc.size() > kMaxFirmwareBytes)
    return *err = "the image is " + std::to_string(gc.size()) + " bytes; the boot flash holds at most " +
                  std::to_string(kMaxFirmwareBytes), false;
  File f;
  f.magic = kMagicFirmware;
  Section s;
  s.index = 0;
  s.name = "DLCCode.bin";
  s.id = kFirmwareId;
  s.data = gc;
  f.sections.push_back(std::move(s));
  *out = std::move(f);
  return true;
}

bool replace_section(File& f, const std::string& name, std::vector<uint8_t> data, std::string* err) {
  Section* s = f.find(name);
  if (!s) return *err = "no section " + name, false;
  s->data = std::move(data);
  return true;
}

std::vector<amf::Clip> clips(const File& f) {
  Section* s = const_cast<File&>(f).find("AMF");
  return s ? amf::scan(s->data) : std::vector<amf::Clip>{};
}

bool replace_clip(File& f, int clip, const std::vector<int16_t>& pcm, std::string* note, std::string* err) {
  Section* s = f.find("AMF");
  if (!s) return *err = "this DLC has no .AMF (sound) section", false;
  const auto cl = amf::scan(s->data);
  if (clip < 0 || size_t(clip) >= cl.size()) return *err = "clip " + std::to_string(clip) + " doesn't exist (" + std::to_string(cl.size()) + " clips)", false;
  const auto& c = cl[size_t(clip)];
  const auto enc = amf::encode(pcm, c.frames);
  if (enc.size() != c.bytes()) return *err = "encoder returned the wrong size", false;
  std::copy(enc.begin(), enc.end(), s->data.begin() + c.data());
  char b[160];
  const double in_s = double(pcm.size()) / amf::kRate;
  if (in_s > c.seconds() + 0.02) std::snprintf(b, sizeof b, "clip %d: %.2f s of audio cut to the clip's %.2f s", clip, in_s, c.seconds());
  else if (in_s < c.seconds() - 0.02) std::snprintf(b, sizeof b, "clip %d: %.2f s of audio padded with silence to %.2f s", clip, in_s, c.seconds());
  else std::snprintf(b, sizeof b, "clip %d: replaced (%.2f s)", clip, c.seconds());
  if (note) *note = b;
  return true;
}

unsigned cel_count(const File& f) {
  Section* s = const_cast<File&>(f).find("CEL");
  return s ? unsigned(s->data.size() / kCelBytes) : 0;
}
unsigned palette_count(const File& f) {
  Section* s = const_cast<File&>(f).find("PAL");
  return s ? unsigned(s->data.size() / kPalBytes) : 0;
}

bool replace_cel(File& f, int cel, const std::vector<uint32_t>& argb, int pal, std::string* err) {
  Section* c = f.find("CEL");
  Section* p = f.find("PAL");
  if (!c || !p) return *err = "this DLC has no .CEL / .PAL sections", false;
  if (cel < 0 || unsigned(cel) >= cel_count(f)) return *err = "cel " + std::to_string(cel) + " doesn't exist (" + std::to_string(cel_count(f)) + " cels)", false;
  if (pal < 0 || unsigned(pal) >= palette_count(f)) return *err = "palette " + std::to_string(pal) + " doesn't exist (" + std::to_string(palette_count(f)) + " palettes)", false;
  if (argb.size() != 64 * 64) return *err = "a cel is 64x64 pixels", false;
  uint16_t pal64[64];
  for (int i = 0; i < 64; ++i) pal64[i] = uint16_t(p->data[size_t(pal) * kPalBytes + 2 * size_t(i)] | p->data[size_t(pal) * kPalBytes + 2 * size_t(i) + 1] << 8);
  uint8_t idx[4096];
  for (size_t i = 0; i < 4096; ++i) idx[i] = eyegfx::nearest(pal64, argb[i]);
  eyegfx::encode_cel(idx, c->data.data() + size_t(cel) * kCelBytes);
  return true;
}

uint32_t adler32(const std::vector<uint8_t>& d) {
  uint32_t a = 1, b = 0;
  for (uint8_t x : d) {
    a = (a + x) % 65521;
    b = (b + a) % 65521;
  }
  return b << 16 | a;
}

std::string upload_name(const std::string& path) {
  std::string base = path.substr(path.find_last_of("/\\") + 1);
  const size_t dot = base.find_last_of('.');
  std::string stem = upper(dot == std::string::npos ? base : base.substr(0, dot)), clean;
  for (char ch : stem)
    if (std::isalnum(static_cast<unsigned char>(ch)) || ch == '_') clean += ch;
  if (clean.empty()) clean = "CUSTOM";
  if (clean.size() > 8) clean.resize(8);
  std::string n = clean + ".DLC";
  while (n.size() < 12) n = "_" + n;
  return n;
}

bool apply_edit(File& f, const std::string& edit, std::string* log, std::string* err) {
  auto trim = [](std::string s) {
    while (!s.empty() && std::isspace(static_cast<unsigned char>(s.back()))) s.pop_back();
    size_t i = 0;
    while (i < s.size() && std::isspace(static_cast<unsigned char>(s[i]))) ++i;
    return s.substr(i);
  };
  const std::string e = trim(edit);
  const size_t eq = e.find('=');
  if (eq == std::string::npos) return *err = "\"" + e + "\": expected KIND [N|NAME]=FILE", false;
  const std::string lhs = trim(e.substr(0, eq)), file = trim(e.substr(eq + 1));
  const size_t sp = lhs.find(' ');
  const std::string kind = upper(lhs.substr(0, sp)), arg = sp == std::string::npos ? "" : trim(lhs.substr(sp + 1));
  auto number = [&](int* v) {
    char* end = nullptr;
    const long n = std::strtol(arg.c_str(), &end, 0);
    if (arg.empty() || *end) return false;
    *v = int(n);
    return true;
  };
  if (kind == "FIRMWARE") {
    std::vector<uint8_t> gc;
    const std::string lo = upper(file);
    if (lo.size() > 6 && lo.compare(lo.size() - 6, 6, ".FCROM") == 0) {  // a ROM pack: its built GameCode
      rompack::Pack pk;
      if (!rompack::read(file, &pk, err)) return false;
      const auto* img = pk.find(rompack::Section::SpiImage);
      if (!img) return *err = file + ": the pack has no SPI image (GameCode.bin)", false;
      gc = *img;
    } else if (!slurp(file, &gc, err)) {
      return false;
    }
    File fw;
    if (!make_firmware(gc, &fw, err)) return *err = file + ": " + *err, false;
    f = std::move(fw);
    if (log) *log = "firmware DLC from " + file + " (" + std::to_string(gc.size()) + " bytes)";
    return true;
  }
  if (kind == "ADD") {  // a new section (e.g. game data next to a firmware): next free table slot
    std::vector<uint8_t> d;
    if (!slurp(file, &d, err)) return false;
    if (arg.empty() || arg.size() > 13) return *err = "add: the section name must be 1-13 characters", false;
    if (f.find(arg)) return *err = "add: there is already a section " + arg, false;
    unsigned idx = 0;
    for (const auto& s : f.sections) idx = std::max(idx, s.index + 1);
    if (idx >= 16) return *err = "add: all 16 sections are used", false;
    Section s;
    s.index = idx;
    s.name = arg;
    s.data = std::move(d);
    if (log) *log = "section " + arg + " added (" + std::to_string(s.data.size()) + " bytes, table slot " + std::to_string(idx) + ")";
    f.sections.push_back(std::move(s));
    return true;
  }
  if (kind == "SECTION") {
    std::vector<uint8_t> d;
    if (!slurp(file, &d, err)) return false;
    const size_t n = d.size();
    if (!replace_section(f, arg, std::move(d), err)) return false;
    if (log) *log = "section " + arg + " <- " + file + " (" + std::to_string(n) + " bytes)";
    return true;
  }
  if (kind == "CLIP") {
    int n;
    if (!number(&n)) return *err = "\"" + e + "\": clip needs a number", false;
    std::vector<int16_t> pcm;
    if (!amf::read_wav(file, &pcm, err)) return false;
    std::string note;
    if (!replace_clip(f, n, pcm, &note, err)) return false;
    if (log) *log = note + " <- " + file;
    return true;
  }
  if (kind == "CEL") {
    int n;
    if (!number(&n)) return *err = "\"" + e + "\": cel needs a number", false;
    std::string png = file;
    int pal = 0;
    if (const size_t at = file.find_last_of('@'); at != std::string::npos && file.find_first_of("/\\", at) == std::string::npos) {
      pal = std::atoi(file.c_str() + at + 1);
      png = file.substr(0, at);
    }
    unsigned w = 0, h = 0;
    std::vector<uint32_t> px;
    if (!png::read(png, &w, &h, &px, err)) return false;
    if (w != 64 || h != 64) return *err = png + ": a cel PNG must be 64x64", false;
    if (!replace_cel(f, n, px, pal, err)) return false;
    if (log) *log = "cel " + std::to_string(n) + " <- " + png + " (palette " + std::to_string(pal) + ")";
    return true;
  }
  return *err = "\"" + e + "\": unknown edit (clip, cel, section, add, firmware)", false;
}

}  // namespace furby::dlcedit
