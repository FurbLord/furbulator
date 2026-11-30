#include "furby/rom_editor.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <functional>
#include <sstream>

#include "furby/gp_ftl.h"
#include "furby/nand_tc58bvg0s3.h"
#include "furby/unsp_dis.h"
#include "miniz.h"

namespace furby {

#include "rom_patches.inc"

// ------------------------------------------------------------------ PNG
namespace png {
namespace {
void be32(std::vector<uint8_t>& v, uint32_t x) {
  for (int s = 24; s >= 0; s -= 8) v.push_back(uint8_t(x >> s));
}
uint32_t rd32(const uint8_t* p) { return uint32_t(p[0]) << 24 | uint32_t(p[1]) << 16 | uint32_t(p[2]) << 8 | p[3]; }
void chunk(std::vector<uint8_t>& f, const char* type, const std::vector<uint8_t>& data) {
  be32(f, uint32_t(data.size()));
  std::vector<uint8_t> td(type, type + 4);
  td.insert(td.end(), data.begin(), data.end());
  f.insert(f.end(), td.begin(), td.end());
  be32(f, uint32_t(mz_crc32(MZ_CRC32_INIT, td.data(), td.size())));
}
}  // namespace

bool write(const std::string& path, unsigned w, unsigned h, const std::vector<uint32_t>& px, std::string* err) {
  std::vector<uint8_t> raw;
  raw.reserve(size_t(h) * (1 + w * 4));
  for (unsigned y = 0; y < h; ++y) {
    raw.push_back(0);
    for (unsigned x = 0; x < w; ++x) {
      const uint32_t c = px[size_t(y) * w + x];
      raw.insert(raw.end(), {uint8_t(c >> 16), uint8_t(c >> 8), uint8_t(c), uint8_t(c >> 24)});
    }
  }
  mz_ulong n = mz_compressBound(mz_ulong(raw.size()));
  std::vector<uint8_t> z(n);
  if (mz_compress2(z.data(), &n, raw.data(), mz_ulong(raw.size()), 6) != MZ_OK) return *err = "compression failed", false;
  z.resize(n);
  std::vector<uint8_t> f = {0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A}, ihdr;
  be32(ihdr, w);
  be32(ihdr, h);
  ihdr.insert(ihdr.end(), {8, 6, 0, 0, 0});  // 8-bit RGBA
  chunk(f, "IHDR", ihdr);
  chunk(f, "IDAT", z);
  chunk(f, "IEND", {});
  std::ofstream o(path, std::ios::binary);
  if (!o.write(reinterpret_cast<const char*>(f.data()), std::streamsize(f.size()))) return *err = "cannot write " + path, false;
  return true;
}

bool read(const std::string& path, unsigned* w, unsigned* h, std::vector<uint32_t>* out, std::string* err) {
  std::ifstream in(path, std::ios::binary);
  std::vector<uint8_t> f((std::istreambuf_iterator<char>(in)), {});
  static const uint8_t sig[8] = {0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A};
  if (f.size() < 33 || std::memcmp(f.data(), sig, 8) != 0) return *err = path + ": not a PNG file", false;
  unsigned depth = 0, ctype = 0, inter = 0;
  std::vector<uint8_t> idat, plte, trns;
  for (size_t p = 8; p + 12 <= f.size();) {
    const uint32_t len = rd32(&f[p]);
    if (p + 12 + len > f.size()) return *err = "truncated PNG", false;
    const std::string type(reinterpret_cast<const char*>(&f[p + 4]), 4);
    const uint8_t* d = &f[p + 8];
    if (type == "IHDR") {
      *w = rd32(d);
      *h = rd32(d + 4);
      depth = d[8];
      ctype = d[9];
      inter = d[12];
    } else if (type == "PLTE") {
      plte.assign(d, d + len);
    } else if (type == "tRNS") {
      trns.assign(d, d + len);
    } else if (type == "IDAT") {
      idat.insert(idat.end(), d, d + len);
    }
    p += 12 + len;
  }
  if (depth != 8 || inter != 0) return *err = "only 8-bit, non-interlaced PNGs are supported", false;
  const unsigned bpp = ctype == 0 ? 1 : ctype == 2 ? 3 : ctype == 3 ? 1 : ctype == 4 ? 2 : ctype == 6 ? 4 : 0;
  if (!bpp || *w == 0 || *h == 0 || *w > 4096 || *h > 4096) return *err = "unsupported PNG type", false;
  const size_t stride = size_t(*w) * bpp;
  mz_ulong n = mz_ulong((stride + 1) * *h);
  std::vector<uint8_t> raw(n);
  if (mz_uncompress(raw.data(), &n, idat.data(), mz_ulong(idat.size())) != MZ_OK || n != raw.size())
    return *err = "corrupt PNG data", false;
  std::vector<uint8_t> img(stride * *h), prev(stride, 0);
  for (unsigned y = 0; y < *h; ++y) {
    const uint8_t ft = raw[y * (stride + 1)];
    const uint8_t* s = &raw[y * (stride + 1) + 1];
    uint8_t* d = &img[y * stride];
    for (size_t x = 0; x < stride; ++x) {
      const int a = x >= bpp ? d[x - bpp] : 0, b = prev[x], c = x >= bpp ? prev[x - bpp] : 0;
      int v = s[x];
      if (ft == 1) v += a;
      else if (ft == 2) v += b;
      else if (ft == 3) v += (a + b) / 2;
      else if (ft == 4) {
        const int pp = a + b - c, pa = std::abs(pp - a), pb = std::abs(pp - b), pc = std::abs(pp - c);
        v += (pa <= pb && pa <= pc) ? a : (pb <= pc ? b : c);
      }
      d[x] = uint8_t(v);
    }
    std::copy(d, d + stride, prev.begin());
  }
  out->assign(size_t(*w) * *h, 0);
  for (size_t i = 0; i < out->size(); ++i) {
    const uint8_t* p = &img[i * bpp];
    uint8_t r, g, b, a = 255;
    if (ctype == 0) r = g = b = p[0];
    else if (ctype == 4) { r = g = b = p[0]; a = p[1]; }
    else if (ctype == 2) { r = p[0]; g = p[1]; b = p[2]; }
    else if (ctype == 6) { r = p[0]; g = p[1]; b = p[2]; a = p[3]; }
    else {
      const unsigned k = p[0];
      if (size_t(k) * 3 + 2 >= plte.size()) return *err = "bad PNG palette index", false;
      r = plte[k * 3]; g = plte[k * 3 + 1]; b = plte[k * 3 + 2];
      if (k < trns.size()) a = trns[k];
    }
    (*out)[i] = uint32_t(a) << 24 | uint32_t(r) << 16 | uint32_t(g) << 8 | b;
  }
  return true;
}
}  // namespace png

// ------------------------------------------------------------------ eye graphics
namespace eyegfx {
void decode_cel(const uint8_t* s, uint8_t idx[4096]) {
  for (size_t i = 0, o = 0; i < kCelBytes; i += 3, o += 4) {
    idx[o] = s[i] >> 2;
    idx[o + 1] = uint8_t(((s[i] & 3) << 4) | (s[i + 1] >> 4));
    idx[o + 2] = uint8_t(((s[i + 1] & 15) << 2) | (s[i + 2] >> 6));
    idx[o + 3] = s[i + 2] & 63;
  }
}
void encode_cel(const uint8_t idx[4096], uint8_t* d) {
  for (size_t i = 0, o = 0; o < kCelBytes; i += 4, o += 3) {
    d[o] = uint8_t((idx[i] << 2) | (idx[i + 1] >> 4));
    d[o + 1] = uint8_t(((idx[i + 1] & 15) << 4) | (idx[i + 2] >> 2));
    d[o + 2] = uint8_t(((idx[i + 2] & 3) << 6) | (idx[i + 3] & 63));
  }
}
uint32_t to_argb(uint16_t v) {
  if (v & 0x8000) return 0;
  auto x = [](unsigned c) { return uint32_t(c * 255 / 31); };
  return 0xFF000000u | x((v >> 10) & 31) << 16 | x((v >> 5) & 31) << 8 | x(v & 31);
}
uint16_t from_rgb(uint8_t r, uint8_t g, uint8_t b) {
  auto x = [](unsigned c) { return uint16_t((c * 31 + 127) / 255); };
  return uint16_t(x(r) << 10 | x(g) << 5 | x(b));
}
uint8_t nearest(const uint16_t* pal, uint32_t c) {
  if ((c >> 24) < 128) {
    for (unsigned i = 0; i < 64; ++i)
      if (pal[i] & 0x8000) return uint8_t(i);
  }
  long best = -1;
  uint8_t bi = 0;
  for (unsigned i = 0; i < 64; ++i) {
    if (pal[i] & 0x8000) continue;
    const uint32_t p = to_argb(pal[i]);
    const long dr = long((c >> 16) & 255) - long((p >> 16) & 255), dg = long((c >> 8) & 255) - long((p >> 8) & 255),
               db = long(c & 255) - long(p & 255);
    const long d = dr * dr + dg * dg + db * db;
    if (best < 0 || d < best) { best = d; bi = uint8_t(i); }
  }
  return bi;
}
uint16_t adjust(uint16_t v, float hue, float sat, float val) {
  if (v & 0x8000) return v;
  float r = ((v >> 10) & 31) / 31.f, g = ((v >> 5) & 31) / 31.f, b = (v & 31) / 31.f;
  const float mx = std::max({r, g, b}), mn = std::min({r, g, b}), d = mx - mn;
  float h = 0, s = mx > 0 ? d / mx : 0, vv = mx;
  if (d > 0) {
    if (mx == r) h = 60 * std::fmod((g - b) / d, 6.f);
    else if (mx == g) h = 60 * ((b - r) / d + 2);
    else h = 60 * ((r - g) / d + 4);
  }
  h = std::fmod(h + hue + 720.f, 360.f);
  s = std::clamp(s * sat, 0.f, 1.f);
  vv = std::clamp(vv * val, 0.f, 1.f);
  const float c = vv * s, x = c * (1 - std::fabs(std::fmod(h / 60, 2.f) - 1)), m = vv - c;
  float rr, gg, bb;
  if (h < 60) { rr = c; gg = x; bb = 0; } else if (h < 120) { rr = x; gg = c; bb = 0; }
  else if (h < 180) { rr = 0; gg = c; bb = x; } else if (h < 240) { rr = 0; gg = x; bb = c; }
  else if (h < 300) { rr = x; gg = 0; bb = c; } else { rr = c; gg = 0; bb = x; }
  auto q = [](float f) { return unsigned(std::lround(std::clamp(f, 0.f, 1.f) * 31)); };
  return uint16_t(q(rr + m) << 10 | q(gg + m) << 5 | q(bb + m));
}

bool parse_spr(const std::vector<uint8_t>& bytes, std::vector<SprRecord>* out, std::string* err) {
  out->clear();
  const size_t nw = bytes.size() / 2;
  auto w = [&](size_t i) -> uint32_t { return i < nw ? uint32_t(bytes[2 * i] | bytes[2 * i + 1] << 8) : 0xFFFFFFFFu; };
  size_t limit = nw;  // the header ends where the first frame data starts
  for (size_t r = 0; r * 7 + 7 <= limit; ++r) {
    const size_t b = r * 7;
    SprRecord rec;
    const uint32_t count = w(b), list = w(b + 1) | w(b + 2) << 16;
    if (!count || size_t(list) + 2 * count > nw) break;
    rec.at = uint32_t(b);
    rec.pal_off = uint16_t(w(b + 3));
    rec.slot = uint16_t(w(b + 4));
    rec.colours = uint16_t(w(b + 5));
    rec.w6 = uint16_t(w(b + 6));
    for (uint32_t f = 0; f < count; ++f) {
      const size_t o = size_t(w(list + 2 * f) | w(list + 2 * f + 1) << 16);
      if (o + 8 >= nw) { if (err) *err = "frame outside the file"; return false; }
      limit = std::min(limit, o);
      SprFrame fr;
      fr.at = uint32_t(o);
      for (int q = 0; q < 4; ++q) {
        const uint32_t c = w(o + 2 * q);
        if (c == 0xFFFF) break;
        fr.cel[q] = uint16_t(c);
        fr.attr[q] = uint16_t(w(o + 2 * q + 1));
        fr.n = q + 1;
      }
      rec.frames.push_back(fr);
    }
    out->push_back(std::move(rec));
  }
  if (out->empty() && err) *err = "no sprite records";
  return !out->empty();
}

std::vector<uint8_t> serialize_spr(const std::vector<SprRecord>& recs) {
  std::vector<uint16_t> w(recs.size() * 7, 0);
  std::vector<std::vector<uint32_t>> at(recs.size());
  for (size_t r = 0; r < recs.size(); ++r)
    for (const auto& f : recs[r].frames) {
      at[r].push_back(uint32_t(w.size()));
      for (int q = 0; q < f.n; ++q) {
        w.push_back(f.cel[q]);
        w.push_back(f.attr[q]);
      }
      w.push_back(0xFFFF);
    }
  for (size_t r = 0; r < recs.size(); ++r) {
    const uint32_t list = uint32_t(w.size());
    for (uint32_t o : at[r]) {
      w.push_back(uint16_t(o));
      w.push_back(uint16_t(o >> 16));
    }
    const auto& R = recs[r];
    const uint16_t rec[7] = {uint16_t(R.frames.size()), uint16_t(list), uint16_t(list >> 16), R.pal_off, R.slot, R.colours, R.w6};
    std::copy(rec, rec + 7, w.begin() + std::ptrdiff_t(r * 7));
  }
  std::vector<uint8_t> out(w.size() * 2);
  for (size_t k = 0; k < w.size(); ++k) {
    out[2 * k] = uint8_t(w[k]);
    out[2 * k + 1] = uint8_t(w[k] >> 8);
  }
  return out;
}

void place_cel(const uint8_t idx[4096], unsigned q, uint16_t attr, uint8_t* eye128) {
  const unsigned ox = (q & 1) * 64, oy = (q >> 1) * 64;
  for (unsigned y = 0; y < 64; ++y)
    for (unsigned x = 0; x < 64; ++x) {
      const unsigned sx = (attr & kFlipH) ? 63 - x : x, sy = (attr & kFlipV) ? 63 - y : y;
      eye128[(oy + y) * 128 + ox + x] = idx[sy * 64 + sx];
    }
}

void take_cel(const uint8_t* eye128, unsigned q, uint16_t attr, uint8_t idx[4096]) {
  const unsigned ox = (q & 1) * 64, oy = (q >> 1) * 64;
  for (unsigned y = 0; y < 64; ++y)
    for (unsigned x = 0; x < 64; ++x) {
      const unsigned sx = (attr & kFlipH) ? 63 - x : x, sy = (attr & kFlipV) ? 63 - y : y;
      idx[sy * 64 + sx] = eye128[(oy + y) * 128 + ox + x];
    }
}

bool parse_remap(const std::string& text, std::vector<RemapRule>* out, std::string* err) {
  out->clear();
  std::vector<std::string> tok;
  std::string cur;
  for (char ch : text + ",") {
    if (ch == ',' || ch == '\n' || ch == '\r' || ch == ';') {
      size_t a = cur.find_first_not_of(" \t"), b = cur.find_last_not_of(" \t");
      if (a != std::string::npos) tok.push_back(cur.substr(a, b - a + 1));
      cur.clear();
    } else {
      cur += ch;
    }
  }
  if (tok.size() % 2) return *err = "rules come in pairs: source,destination", false;
  auto num = [](const std::string& s, int* v) {
    if (s.empty()) return false;
    char* e = nullptr;
    const long x = std::strtol(s.c_str(), &e, (s.size() > 2 && s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) ? 16 : 10);
    if (*e || x < 0 || x > 0xFFFF) return false;
    *v = int(x);
    return true;
  };
  for (size_t i = 0; i < tok.size(); i += 2) {
    RemapRule r;
    const std::string& src = tok[i];
    const size_t dash = src.find('-', 1);
    if (dash == std::string::npos) {
      if (!num(src, &r.lo)) return *err = "bad source \"" + src + "\"", false;
      r.hi = r.lo;
    } else if (!num(src.substr(0, dash), &r.lo) || !num(src.substr(dash + 1), &r.hi) || r.hi < r.lo) {
      return *err = "bad range \"" + src + "\"", false;
    }
    std::string dst = tok[i + 1];
    if (dst[0] == '+' || dst[0] == '-') {
      r.op = RemapRule::Add;
      if (!num(dst.substr(1), &r.v)) return *err = "bad offset \"" + dst + "\"", false;
      if (dst[0] == '-') r.v = -r.v;
    } else if (dst[0] == 'M' || dst[0] == 'm') {
      r.op = RemapRule::Move;
      if (!num(dst.substr(1), &r.v)) return *err = "bad move target \"" + dst + "\"", false;
    } else if (!num(dst, &r.v)) {
      return *err = "bad destination \"" + dst + "\"", false;
    }
    out->push_back(r);
  }
  if (out->empty()) return *err = "no rules", false;
  return true;
}

int apply_remap(const std::vector<RemapRule>& rules, int cel) {
  int v = cel;
  for (const auto& r : rules)
    if (cel >= r.lo && cel <= r.hi)
      v = r.op == RemapRule::Set ? r.v : r.op == RemapRule::Add ? cel + r.v : r.v + (cel - r.lo);
  return v;
}
}  // namespace eyegfx

// ------------------------------------------------------------------ RomImage
namespace {
std::vector<uint16_t> to_words(const std::vector<uint8_t>& b) {
  std::vector<uint16_t> w(b.size() / 2);
  for (size_t i = 0; i < w.size(); ++i) w[i] = uint16_t(b[2 * i] | b[2 * i + 1] << 8);
  return w;
}
std::vector<uint8_t> to_bytes(const std::vector<uint16_t>& w) {
  std::vector<uint8_t> b(w.size() * 2);
  for (size_t i = 0; i < w.size(); ++i) { b[2 * i] = uint8_t(w[i]); b[2 * i + 1] = uint8_t(w[i] >> 8); }
  return b;
}
std::string text_of(const std::vector<uint8_t>* v) { return v ? std::string(v->begin(), v->end()) : std::string(); }
}  // namespace

bool RomImage::load(const std::string& p, std::string* err) {
  rompack::Pack pk;
  if (!rompack::read(p, &pk, err)) return false;
  const auto* nand = pk.find(rompack::Section::Nand);
  const auto* img = pk.find(rompack::Section::SpiImage);
  if (!nand) return *err = "the pack has no NAND image", false;
  if (!img) return *err = "the pack has no SPI image (GameCode.bin); packs built from an SPI dump can't be edited yet", false;
  pack_ = std::move(pk);
  path = p;
  journal.clear();
  nand_ = *pack_.find(rompack::Section::Nand);
  pack_.set(rompack::Section::Nand, {});  // one copy in memory (put back on save)
  const auto* orig = pack_.find(rompack::Section(kOriginalCode));
  orig_ = to_words(orig ? *orig : *img);
  code_ = to_words(*img);
  // name
  name.clear();
  std::istringstream info(pack_.info());
  for (std::string l; std::getline(info, l);)
    if (l.rfind("name: ", 0) == 0) name = l.substr(6);
  // settings: stored, else detected from the image
  script = text_of(pack_.find(rompack::Section(kPatchScript)));
  const std::string st = text_of(pack_.find(rompack::Section(kEditorState)));
  const uint32_t cave = kGuardCave - kCodeBase;
  const bool sig = code_.size() > cave + 3 && code_[cave] == 'S' && code_[cave + 1] == 'G' && code_[cave + 2] == 'G' &&
                   code_[cave + 3] == 'D';
  guard = sig;
  auto vgrd_at = [&](uint32_t a) {
    const size_t i = a - kCodeBase;
    return code_.size() > i + 3 && code_[i] == 'V' && code_[i + 1] == 'G' && code_[i + 2] == 'R' && code_[i + 3] == 'D';
  };
  const bool vsig = vgrd_at(kNoVisCaveAlone) || vgrd_at(kNoVisCaveAfterGuard);
  novis = vsig;
  sleep_halfsec = code_.size() > kSleepCmp - kCodeBase ? code_[kSleepCmp - kCodeBase] : 120;
  if (!st.empty()) {
    std::istringstream s(st);
    for (std::string l; std::getline(s, l);) {
      if (l.rfind("guard=", 0) == 0) guard = l[6] == '1';
      if (l.rfind("novis=", 0) == 0) novis = l[6] == '1';
      if (l.rfind("sleep=", 0) == 0) sleep_halfsec = unsigned(std::stoul(l.substr(6)));
      if (l.size() > 13 && l.rfind("label=", 0) == 0) labels[uint32_t(std::stoul(l.substr(6, 6), nullptr, 16))] = l.substr(13);
      if (l.size() > 15 && l.rfind("comment=", 0) == 0) comments[uint32_t(std::stoul(l.substr(8, 6), nullptr, 16))] = l.substr(15);
    }
  }
  if (!orig && sig) {  // a guard ROM made by make_mod_rom.py: recover the original hooks
    for (const auto& h : kGuardHooks)
      for (unsigned k = 0; k < h.n; ++k) orig_[h.addr - kCodeBase + k] = h.orig[k];
    orig_.resize(std::min<size_t>(orig_.size(), cave));
  }
  if (!orig && vsig) {  // a no-visual-glitch ROM made by make_novisglitch_rom.py: recover its hooks too
    for (const auto& h : kNoVisHooksAlone)
      for (unsigned k = 0; k < h.n; ++k) orig_[h.addr - kCodeBase + k] = h.orig[k];
    orig_.resize(std::min<size_t>(orig_.size(), cave));
  }
  dirty = false;
  if (!mount(err)) return false;
  return rebuild() || true;
}

bool RomImage::mount(std::string* err) {
  FtlStats st;
  vol_ = GpFtl::rebuild(nand_.data(), nand_.size(), &st, nullptr, &page_map_);
  raw_to_file_.clear();
  located_ = false;
  if (!fat_.open(&vol_, err)) return *err = "NAND filesystem: " + *err, false;
  refresh_files();
  return true;
}

void RomImage::refresh_files() {
  files_.clear();
  std::function<void(const std::string&)> walk = [&](const std::string& dir) {
    std::vector<Fat32::Entry> es;
    std::string e;
    if (!fat_.list(dir, &es, &e)) return;
    for (const auto& x : es) {
      if (x.name == "." || x.name == "..") continue;
      const std::string p = (dir == "/" ? "/" : dir + "/") + x.name;
      if (x.dir) walk(p);
      else files_.push_back({p, x.size});
    }
  };
  walk("/");
  std::sort(files_.begin(), files_.end(), [](const File& a, const File& b) { return a.path < b.path; });
  raw_to_file_.clear();
  located_ = false;
}

bool RomImage::read(const std::string& p, std::vector<uint8_t>* out, std::string* err) const {
  return fat_.read(p, out, err);
}

bool RomImage::read_range(const std::string& p, uint32_t offset, size_t n, std::vector<uint8_t>* out,
                          std::string* err) const {
  if (p == kVolume) {
    if (uint64_t(offset) + n > vol_.size()) return *err = "read past the end of the volume", false;
    out->assign(vol_.begin() + offset, vol_.begin() + offset + std::ptrdiff_t(n));
    return true;
  }
  std::vector<uint64_t> ext;
  uint32_t size = 0;
  if (!fat_.extents(p, &ext, &size, err)) return false;
  if (uint64_t(offset) + n > size) return *err = "read past the end of " + p, false;
  const uint32_t csize = fat_.bytes_per_cluster();
  out->resize(n);
  size_t done = 0;
  while (done < n) {
    const uint64_t fo = uint64_t(offset) + done;
    const uint64_t vo = ext[size_t(fo / csize)] + fo % csize;
    const size_t run = std::min<size_t>(n - done, csize - size_t(fo % csize));
    std::memcpy(out->data() + done, &vol_[vo], run);
    done += run;
  }
  return true;
}

bool RomImage::revert_journal(size_t from, size_t to, std::string* err) {
  to = std::min(to, journal.size());
  bool vol = false;
  for (size_t i = to; i-- > from;) {
    const Change c = journal[i];  // (copy: the write below appends to the journal)
    vol |= c.path == kVolume;
    if (!write_range(c.path, c.offset, c.before.data(), c.before.size(), err)) return false;
    if (c.path == kVolume) refresh_files();  // file sizes / chains may have changed
  }
  if (vol) refresh_files();
  return true;
}

bool RomImage::vol_put(uint64_t vo, const uint8_t* data, size_t n, std::string* err) {
  using N = NandTc58bvg0s3;
  size_t done = 0;
  while (done < n) {
    const uint64_t at = vo + done;
    const size_t page = size_t(at / N::kMain), in = size_t(at % N::kMain);
    const size_t run = std::min<size_t>(n - done, N::kMain - in);
    if (page >= page_map_.size() || page_map_[page] < 0) return *err = "no NAND page behind the volume there", false;
    std::memcpy(&vol_[at], data + done, run);
    std::memcpy(&nand_[size_t(page_map_[page]) * N::kPageSize + in], data + done, run);
    done += run;
  }
  dirty = true;
  return true;
}

bool RomImage::cluster_backed(uint32_t c) const {
  using N = NandTc58bvg0s3;
  const uint64_t o = fat_.cluster_offset(c);
  for (uint64_t p = o / N::kMain; p <= (o + fat_.bytes_per_cluster() - 1) / N::kMain; ++p)
    if (p >= page_map_.size() || page_map_[size_t(p)] < 0) return false;
  return true;
}

uint64_t RomImage::free_bytes() const {
  uint64_t n = 0;
  for (uint32_t c = 2; c < fat_.cluster_count() + 2; ++c)
    if (fat_.next_cluster(c) == 0 && cluster_backed(c)) ++n;
  return n * fat_.bytes_per_cluster();
}

bool RomImage::resize(const std::string& p, uint32_t nsize, std::string* err) {
  Fat32::Entry e;
  if (!fat_.stat(p, &e, err)) return false;
  if (e.dir || !e.dirent) return *err = p + " is not a file", false;
  if (nsize == e.size) return true;
  const uint32_t cs = fat_.bytes_per_cluster(), eoc = 0x0FFFFFFF;
  std::vector<uint32_t> chain;
  for (uint32_t c = e.cluster, guard = fat_.cluster_count() + 2; c >= 2 && c < 0x0FFFFFF8 && --guard; c = fat_.next_cluster(c))
    chain.push_back(c);
  const size_t need = (size_t(nsize) + cs - 1) / cs;
  std::vector<std::pair<uint32_t, uint32_t>> sets;  // FAT entry -> value
  uint32_t first = chain.empty() ? 0 : chain[0];
  int64_t freed = 0;
  if (need > chain.size()) {
    std::vector<uint32_t> add;
    const uint32_t top = fat_.cluster_count() + 2, start = chain.empty() ? 2 : chain.back() + 1;
    for (uint32_t k = 0; k < top - 2 && add.size() < need - chain.size(); ++k) {
      const uint32_t c = 2 + (start - 2 + k) % (top - 2);  // after the file first, then wrap
      if (fat_.next_cluster(c) == 0 && cluster_backed(c)) add.push_back(c);
    }
    if (add.size() < need - chain.size())
      return *err = "not enough free space on the Furby's filesystem: " + p + " needs " +
                    std::to_string((need - chain.size()) * cs / 1024) + " KB more, " + std::to_string(free_bytes() / 1024) +
                    " KB are free", false;
    std::vector<uint8_t> zero(cs, 0);
    for (uint32_t c : add) {  // new bytes read as 0
      Change ch;
      ch.path = kVolume;
      ch.offset = uint32_t(fat_.cluster_offset(c));
      ch.before.assign(vol_.begin() + std::ptrdiff_t(ch.offset), vol_.begin() + std::ptrdiff_t(ch.offset + cs));
      ch.after = zero;
      if (!vol_put(ch.offset, zero.data(), cs, err)) return false;
      if (journal_on && ch.before != ch.after) journal.push_back(std::move(ch));
    }
    uint32_t prev = chain.empty() ? 0 : chain.back();
    for (uint32_t c : add) {
      if (prev) sets.push_back({prev, c});
      else first = c;
      prev = c;
    }
    sets.push_back({prev, eoc});
    freed = -int64_t(add.size());
  } else if (need < chain.size()) {
    if (need) sets.push_back({chain[need - 1], eoc});
    else first = 0;
    for (size_t k = need; k < chain.size(); ++k) sets.push_back({chain[k], 0});
    freed = int64_t(chain.size() - need);
  }
  auto put32 = [&](uint64_t off, uint32_t v) {
    const uint8_t b[4] = {uint8_t(v), uint8_t(v >> 8), uint8_t(v >> 16), uint8_t(v >> 24)};
    return write_range(kVolume, uint32_t(off), b, 4, err);
  };
  auto get32 = [&](uint64_t off) { return uint32_t(vol_[off] | vol_[off + 1] << 8 | vol_[off + 2] << 16 | uint32_t(vol_[off + 3]) << 24); };
  for (auto [c, v] : sets)
    for (unsigned f = 0; f < fat_.fat_count(); ++f) {
      const uint64_t off = fat_.fat_entry_offset(f, c);
      if (!put32(off, (get32(off) & 0xF0000000u) | v)) return false;
    }
  // directory entry: first cluster (hi at +20, lo at +26) and size (+28)
  const uint8_t hi[2] = {uint8_t(first >> 16), uint8_t(first >> 24)}, lo[2] = {uint8_t(first), uint8_t(first >> 8)};
  if (!write_range(kVolume, uint32_t(e.dirent + 20), hi, 2, err) || !write_range(kVolume, uint32_t(e.dirent + 26), lo, 2, err) ||
      !put32(e.dirent + 28, nsize))
    return false;
  if (const uint64_t fsi = fat_.fsinfo_offset(); fsi && freed && get32(fsi) == 0x41615252u && get32(fsi + 488) != 0xFFFFFFFFu)
    if (!put32(fsi + 488, uint32_t(int64_t(get32(fsi + 488)) + freed))) return false;
  refresh_files();
  return true;
}

bool RomImage::replace_sized(const std::string& p, const std::vector<uint8_t>& data, std::string* err) {
  if (!resize(p, uint32_t(data.size()), err)) return false;
  std::vector<uint8_t> cur;
  if (!read(p, &cur, err)) return false;
  // write only the differing runs (small journal entries when little changed)
  for (size_t i = 0; i < data.size();) {
    if (cur[i] == data[i]) { ++i; continue; }
    size_t last = i;
    for (size_t j = i + 1; j < data.size() && j - last <= 64; ++j)
      if (cur[j] != data[j]) last = j;
    if (!write_range(p, uint32_t(i), data.data() + i, last + 1 - i, err)) return false;
    i = last + 1;
  }
  return true;
}

bool RomImage::write_range(const std::string& p, uint32_t offset, const uint8_t* data, size_t n, std::string* err) {
  if (p == kVolume) {
    if (uint64_t(offset) + n > vol_.size()) return *err = "write past the end of the volume", false;
    if (journal_on) {
      Change c;
      c.path = p;
      c.offset = offset;
      c.before.assign(vol_.begin() + offset, vol_.begin() + offset + std::ptrdiff_t(n));
      c.after.assign(data, data + n);
      if (c.before != c.after) journal.push_back(std::move(c));
    }
    return vol_put(offset, data, n, err);
  }
  std::vector<uint64_t> ext;
  uint32_t size = 0;
  if (!fat_.extents(p, &ext, &size, err)) return false;
  if (uint64_t(offset) + n > size) return *err = "write past the end of " + p, false;
  if (journal_on) {
    Change c;
    c.path = p;
    c.offset = offset;
    if (!read_range(p, offset, n, &c.before, err)) return false;
    c.after.assign(data, data + n);
    if (c.before != c.after) journal.push_back(std::move(c));
  }
  const uint32_t csize = fat_.bytes_per_cluster();
  using N = NandTc58bvg0s3;
  size_t done = 0;
  while (done < n) {
    const uint64_t fo = uint64_t(offset) + done;
    const uint64_t vo = ext[size_t(fo / csize)] + fo % csize;
    const size_t page = size_t(vo / N::kMain), in = size_t(vo % N::kMain);
    const size_t run = std::min<size_t>({n - done, N::kMain - in, csize - size_t(fo % csize)});
    if (page >= page_map_.size() || page_map_[page] < 0) return *err = "no NAND page behind " + p, false;
    std::memcpy(&vol_[vo], data + done, run);
    std::memcpy(&nand_[size_t(page_map_[page]) * N::kPageSize + in], data + done, run);
    done += run;
  }
  dirty = true;
  return true;
}

bool RomImage::replace(const std::string& p, const std::vector<uint8_t>& data, std::string* err) {
  Fat32::Entry e;
  if (!fat_.stat(p, &e, err)) return false;
  if (e.size != data.size())
    return *err = p + " is " + std::to_string(e.size) + " bytes; the new file is " + std::to_string(data.size()) +
                  " (files must keep their size)", false;
  return write_range(p, 0, data.data(), data.size(), err);
}

bool RomImage::locate(unsigned raw_page, std::string* file, uint32_t* offset) {
  using N = NandTc58bvg0s3;
  if (!located_) {
    std::map<size_t, unsigned> vol_to_raw;
    for (size_t vp = 0; vp < page_map_.size(); ++vp)
      if (page_map_[vp] >= 0) vol_to_raw[vp] = unsigned(page_map_[vp]);
    const uint32_t csize = fat_.bytes_per_cluster();
    for (size_t fi = 0; fi < files_.size(); ++fi) {
      std::vector<uint64_t> ext;
      uint32_t size = 0;
      std::string e;
      if (!fat_.extents(files_[fi].path, &ext, &size, &e)) continue;
      for (size_t c = 0; c < ext.size(); ++c)
        for (uint32_t o = 0; o < csize && c * csize + o < size; o += N::kMain) {
          auto it = vol_to_raw.find(size_t((ext[c] + o) / N::kMain));
          if (it != vol_to_raw.end()) raw_to_file_[it->second] = {int(fi), uint32_t(c * csize + o)};
        }
    }
    located_ = true;
  }
  auto it = raw_to_file_.find(raw_page);
  if (it == raw_to_file_.end()) return false;
  *file = files_[size_t(it->second.first)].path;
  *offset = it->second.second;
  return true;
}

bool RomImage::rebuild() {
  build_error.clear();
  script_words = 0;
  std::vector<uint16_t> c = orig_;
  auto put = [&](uint32_t addr, uint16_t w) -> bool {
    if (addr < kCodeBase || addr >= kCodeBase + 0x80000) return false;  // 1 MiB SPI NOR
    const size_t i = addr - kCodeBase;
    if (i >= c.size()) c.resize(i + 1, 0xFFFF);
    c[i] = w;
    return true;
  };
  if (guard) {
    for (const auto& h : kGuardHooks)
      for (unsigned k = 0; k < h.n; ++k)
        if (h.addr - kCodeBase + k >= orig_.size() || orig_[h.addr - kCodeBase + k] != h.orig[k]) {
          build_error = "static glitch guard: this firmware differs at its hook sites";
          return false;
        }
    if (orig_.size() > kGuardCave - kCodeBase) {
      build_error = "static glitch guard: the firmware already uses 0x0C0000";
      return false;
    }
    for (const auto& h : kGuardHooks)
      for (unsigned k = 0; k < h.n; ++k) put(h.addr + k, h.repl[k]);
    for (size_t k = 0; k < sizeof kGuardCode / sizeof kGuardCode[0]; ++k) put(kGuardCave + uint32_t(k), kGuardCode[k]);
  }
  uint32_t nv_cave = 0, nv_end = 0;
  if (novis) {
    const GuardHook* hooks = guard ? kNoVisHooksAfterGuard : kNoVisHooksAlone;
    const uint16_t* code = guard ? kNoVisCodeAfterGuard : kNoVisCodeAlone;
    const size_t n = guard ? sizeof kNoVisCodeAfterGuard / 2 : sizeof kNoVisCodeAlone / 2;
    nv_cave = guard ? kNoVisCaveAfterGuard : kNoVisCaveAlone;
    nv_end = nv_cave + uint32_t(n);
    for (unsigned i = 0; i < 2; ++i)
      for (unsigned k = 0; k < hooks[i].n; ++k)
        if (hooks[i].addr - kCodeBase + k >= orig_.size() || orig_[hooks[i].addr - kCodeBase + k] != hooks[i].orig[k]) {
          build_error = "no visual glitch: this firmware differs at its hook sites";
          return false;
        }
    if (orig_.size() > kGuardCave - kCodeBase) {
      build_error = "no visual glitch: the firmware already uses 0x0C0000";
      return false;
    }
    for (unsigned i = 0; i < 2; ++i)
      for (unsigned k = 0; k < hooks[i].n; ++k) put(hooks[i].addr + k, hooks[i].repl[k]);
    for (size_t k = 0; k < n; ++k) put(nv_cave + uint32_t(k), code[k]);
  }
  for (uint32_t at : {kSleepCmp, kSleepCmp2})
    if (at - kCodeBase < c.size() && orig_[at - kCodeBase] == 0x0078 && c[at - kCodeBase - 1] == 0x490C)
      c[at - kCodeBase] = uint16_t(std::clamp(sleep_halfsec, 2u, 0xFFFFu));
  if (!script.empty()) {
    std::map<std::string, uint32_t> names;
    for (const auto& [a, n] : labels) names[n] = a;
    const auto r = unsp::assemble_script(script, &names);
    if (!r.error.empty()) {
      build_error = "patch script, " + r.error;
      return false;
    }
    const uint32_t gend = kGuardCave + uint32_t(sizeof kGuardCode / sizeof kGuardCode[0]);
    for (const auto& ch : r.chunks) {
      if (guard && ch.addr < gend && ch.addr + ch.words.size() > kGuardCave) {
        build_error = "patch script overlaps the static glitch guard (0x0C0000-0x0C015A)";
        return false;
      }
      if (novis && ch.addr < nv_end && ch.addr + ch.words.size() > nv_cave) {
        char b[96];
        std::snprintf(b, sizeof b, "patch script overlaps the no-visual-glitch patch (0x%06X-0x%06X)", nv_cave, nv_end - 1);
        build_error = b;
        return false;
      }
      for (const GuardHook* h : {&kNoVisHooksAlone[0], &kNoVisHooksAlone[1]})
        if (novis && ch.addr < h->addr + h->n && ch.addr + ch.words.size() > h->addr) {
          build_error = "patch script overwrites a no-visual-glitch hook (0x056286 / 0x05624F)";
          return false;
        }
      for (size_t k = 0; k < ch.words.size(); ++k)
        if (!put(ch.addr + uint32_t(k), ch.words[k])) {
          char b[96];
          std::snprintf(b, sizeof b, "patch script writes outside the firmware image (0x%06X)", ch.addr + unsigned(k));
          build_error = b;
          return false;
        }
      script_words += uint32_t(ch.words.size());
    }
  }
  code_ = std::move(c);
  pack_.set(rompack::Section::SpiImage, to_bytes(code_));
  dirty = true;
  return true;
}

bool RomImage::edit_instruction(uint32_t addr, const std::string& text, std::string* err) {
  if (addr < kCodeBase || addr - kCodeBase >= code_.size()) return *err = "address outside the firmware", false;
  const auto old = unsp::decode(code_, kCodeBase, addr);
  std::vector<uint16_t> w;
  if (!unsp::assemble(text, addr, {}, &w, err)) return false;
  if (w.size() > old.size)
    return *err = "needs " + std::to_string(w.size()) + " words; the old instruction has " + std::to_string(old.size) +
                  " (put longer code in a routine: .cave, then goto/call it)", false;
  char b[48];
  std::snprintf(b, sizeof b, ".org 0x%06X", addr);
  std::string add = std::string("\n; edit at ") + (b + 5) + " (was: " + old.text + ")\n" + b + "\n" + text + "\n";
  for (size_t k = w.size(); k < old.size; ++k) add += "nop\n";
  const std::string before = script;
  script += add;
  if (!rebuild()) {
    *err = build_error;
    script = before;
    rebuild();
    return false;
  }
  return true;
}

void RomImage::save_state() {
  char st[64];
  std::snprintf(st, sizeof st, "guard=%d\nnovis=%d\nsleep=%u\n", guard ? 1 : 0, novis ? 1 : 0, sleep_halfsec);
  std::string s(st);
  char ab[16];
  for (const auto& [a, n] : labels) { std::snprintf(ab, sizeof ab, "%06X", a); s += "label=" + std::string(ab) + " " + n + "\n"; }
  for (const auto& [a, n] : comments) { std::snprintf(ab, sizeof ab, "%06X", a); s += "comment=" + std::string(ab) + " " + n + "\n"; }
  pack_.set(rompack::Section(kEditorState), std::vector<uint8_t>(s.begin(), s.end()));
  pack_.set(rompack::Section(kPatchScript), std::vector<uint8_t>(script.begin(), script.end()));
  pack_.set(rompack::Section(kOriginalCode), to_bytes(orig_));
  // Info: replace the name line
  std::istringstream in(pack_.info());
  std::string info, l;
  bool named = false;
  while (std::getline(in, l)) {
    if (l.rfind("name: ", 0) == 0) { l = "name: " + name; named = true; }
    if (l.rfind("edited: ", 0) == 0) continue;
    info += l + "\n";
  }
  if (!named) info = "name: " + name + "\n" + info;
  info += "edited: furbulator ROM editor\n";
  pack_.set(rompack::Section::Info, std::vector<uint8_t>(info.begin(), info.end()));
}

bool RomImage::save(const std::string& p, int level, std::string* err) {
  save_state();
  pack_.set(rompack::Section::Nand, nand_);
  const bool ok = rompack::write(p, pack_, level, err);
  pack_.set(rompack::Section::Nand, {});
  if (ok) {
    path = p;
    dirty = false;
  }
  return ok;
}

}  // namespace furby
