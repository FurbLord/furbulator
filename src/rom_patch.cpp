#include "furby/rom_patch.h"

#include <cstdio>
#include <cstring>
#include <map>
#include <set>

#include "miniz.h"

namespace furby::patch {

uint32_t crc32(const uint8_t* p, size_t n) { return uint32_t(mz_crc32(MZ_CRC32_INIT, p, n)); }

namespace {
void put32(std::vector<uint8_t>& o, uint32_t v) {
  for (int k = 0; k < 4; ++k) o.push_back(uint8_t(v >> (8 * k)));
}
struct Reader {
  const std::vector<uint8_t>& d;
  size_t at = 0;
  bool ok = true;
  uint32_t u32() {
    if (at + 4 > d.size()) return ok = false, 0;
    const uint32_t v = uint32_t(d[at] | d[at + 1] << 8 | d[at + 2] << 16 | uint32_t(d[at + 3]) << 24);
    at += 4;
    return v;
  }
  uint16_t u16() {
    if (at + 2 > d.size()) return ok = false, 0;
    const uint16_t v = uint16_t(d[at] | d[at + 1] << 8);
    at += 2;
    return v;
  }
  uint8_t u8() {
    if (at + 1 > d.size()) return ok = false, 0;
    return d[at++];
  }
  const uint8_t* bytes(size_t n) {
    if (at + n > d.size()) return ok = false, nullptr;
    const uint8_t* p = d.data() + at;
    at += n;
    return p;
  }
};
}  // namespace

bool make(const RomImage& base, const RomImage& mod, std::vector<uint8_t>* out, Summary* sum, std::string* err) {
  Summary s;
  std::vector<uint8_t> o = {'F', 'C', 'P', 'A', 'T', 'C', 'H', '2'};
  put32(o, 0);  // file count, filled in below
  uint32_t nfiles = 0;
  for (const auto& f : mod.files()) {
    const RomImage::File* bf = nullptr;
    for (const auto& b : base.files())
      if (b.path == f.path) bf = &b;
    if (!bf) continue;
    std::vector<uint8_t> a, b;
    if (!base.read(f.path, &a, err) || !mod.read(f.path, &b, err)) return false;
    // a resized file's new bytes start as 0 (RomImage::resize), so compare against the base padded with 0
    auto A = [&](size_t i) { return i < a.size() ? a[i] : uint8_t(0); };
    std::vector<std::pair<uint32_t, uint32_t>> runs;  // offset, length
    for (size_t i = 0; i < b.size();) {
      if (A(i) == b[i]) { ++i; continue; }
      size_t last = i;  // last differing byte; gaps of up to 16 equal bytes stay in the run
      for (size_t j = i + 1; j < b.size() && j - last <= 16; ++j)
        if (A(j) != b[j]) last = j;
      const size_t end = last + 1;
      runs.push_back({uint32_t(i), uint32_t(end - i)});
      i = end;
    }
    if (runs.empty() && a.size() == b.size()) continue;
    ++nfiles;
    o.push_back(uint8_t(f.path.size()));
    o.push_back(uint8_t(f.path.size() >> 8));
    o.insert(o.end(), f.path.begin(), f.path.end());
    put32(o, bf->size);
    put32(o, crc32(a.data(), a.size()));
    put32(o, f.size);
    put32(o, uint32_t(runs.size()));
    for (auto [off, len] : runs) {
      put32(o, off);
      put32(o, len);
      o.insert(o.end(), b.begin() + off, b.begin() + off + len);
      s.bytes += len;
    }
    s.runs += runs.size();
  }
  s.files = nfiles;
  for (int k = 0; k < 4; ++k) o[8 + k] = uint8_t(nfiles >> (8 * k));
  s.firmware = mod.guard != base.guard || mod.sleep_halfsec != base.sleep_halfsec || mod.script != base.script;
  o.push_back(s.firmware ? 1 : 0);
  if (s.firmware) {
    o.push_back(mod.guard ? 1 : 0);
    put32(o, mod.sleep_halfsec);
    put32(o, uint32_t(mod.script.size()));
    o.insert(o.end(), mod.script.begin(), mod.script.end());
  }
  put32(o, crc32(o.data(), o.size()));
  *out = std::move(o);
  if (sum) *sum = s;
  return true;
}

bool apply(RomImage& img, const std::vector<uint8_t>& d, bool force, Summary* sum, std::string* err) {
  if (d.size() < 17 || std::memcmp(d.data(), "FCPATCH2", 8)) return *err = "not a furbulator patch (.fcpatch, version 2)", false;
  {
    Reader t{d, d.size() - 4};
    if (t.u32() != crc32(d.data(), d.size() - 4)) return *err = "the patch file is damaged (CRC mismatch)", false;
  }
  struct Run {
    uint32_t off, len;
    const uint8_t* data;
  };
  struct FilePatch {
    std::string path;
    uint32_t size = 0, new_size = 0;
    std::vector<Run> runs;
  };
  std::vector<FilePatch> fps;
  Summary s;
  Reader r{d, 8};
  const uint32_t nf = r.u32();
  for (uint32_t i = 0; i < nf && r.ok; ++i) {
    FilePatch fp;
    const uint16_t pl = r.u16();
    const uint8_t* pp = r.bytes(pl);
    if (!r.ok) break;
    fp.path.assign(reinterpret_cast<const char*>(pp), pl);
    const uint32_t size = r.u32(), crc = r.u32(), nsize = r.u32(), nr = r.u32();
    fp.size = size;
    fp.new_size = nsize;
    for (uint32_t k = 0; k < nr && r.ok; ++k) {
      Run run;
      run.off = r.u32();
      run.len = r.u32();
      run.data = r.bytes(run.len);
      if (r.ok && uint64_t(run.off) + run.len > nsize) return *err = "patch run outside " + fp.path, false;
      fp.runs.push_back(run);
      s.bytes += run.len;
    }
    if (!r.ok) break;
    // check the target file
    const RomImage::File* f = nullptr;
    for (const auto& x : img.files())
      if (x.path == fp.path) f = &x;
    if (!f) return *err = "this ROM has no " + fp.path, false;
    if (f->size != size) return *err = fp.path + " has a different size here: the patch is for another ROM", false;
    if (!force) {
      std::vector<uint8_t> cur;
      if (!img.read(fp.path, &cur, err)) return false;
      if (crc32(cur.data(), cur.size()) != crc)
        return *err = fp.path + " is not the one this patch was made against (already modified, or another ROM)", false;
    }
    s.runs += fp.runs.size();
    fps.push_back(std::move(fp));
  }
  const uint8_t has_fw = r.u8();
  uint8_t guard = 0;
  uint32_t sleep = 120;
  std::string script;
  if (has_fw) {
    guard = r.u8();
    sleep = r.u32();
    const uint32_t sl = r.u32();
    const uint8_t* sp = r.bytes(sl);
    if (r.ok) script.assign(reinterpret_cast<const char*>(sp), sl);
  }
  if (!r.ok || r.at != d.size() - 4) return *err = "the patch file is truncated or malformed", false;
  int64_t grow = 0;
  for (const auto& fp : fps) grow += int64_t(fp.new_size) - int64_t(fp.size);
  if (grow > 0 && uint64_t(grow) > img.free_bytes())
    return *err = "the patch needs " + std::to_string(grow / 1024) + " KB more space than the Furby's filesystem has free", false;
  for (const auto& fp : fps) {
    if (fp.new_size != fp.size && !img.resize(fp.path, fp.new_size, err)) return false;
    for (const auto& run : fp.runs)
      if (!img.write_range(fp.path, run.off, run.data, run.len, err)) return false;
  }
  if (has_fw) {
    img.guard = guard != 0;
    img.sleep_halfsec = sleep;
    img.script = script;
    if (!img.rebuild()) return *err = img.build_error, false;
    s.firmware = true;
  }
  s.files = fps.size();
  if (sum) *sum = s;
  return true;
}

}  // namespace furby::patch

namespace furby::restore {

using patch::Reader;

std::string sidecar(const std::string& pack_path) { return pack_path + ".frestore"; }

namespace {
void put_str(std::vector<uint8_t>& o, const std::string& s) {
  const uint32_t n = uint32_t(s.size());
  for (int k = 0; k < 4; ++k) o.push_back(uint8_t(n >> (8 * k)));
  o.insert(o.end(), s.begin(), s.end());
}
void put_u32(std::vector<uint8_t>& o, uint32_t v) {
  for (int k = 0; k < 4; ++k) o.push_back(uint8_t(v >> (8 * k)));
}
void put_bytes(std::vector<uint8_t>& o, const std::vector<uint8_t>& b) {
  put_u32(o, uint32_t(b.size()));
  o.insert(o.end(), b.begin(), b.end());
}
}  // namespace

bool save(const std::string& path, const RomImage& img, const std::vector<Point>& points, std::string* err) {
  std::vector<uint8_t> raw;
  put_u32(raw, uint32_t(points.size()));
  for (const auto& p : points) {
    put_str(raw, p.desc);
    put_str(raw, p.when);
    put_u32(raw, uint32_t(p.journal));
    raw.push_back(p.guard ? 1 : 0);
    put_u32(raw, p.sleep_halfsec);
    put_str(raw, p.script);
  }
  put_u32(raw, uint32_t(img.journal.size()));
  for (const auto& c : img.journal) {
    put_str(raw, c.path);
    put_u32(raw, c.offset);
    put_bytes(raw, c.before);
    put_bytes(raw, c.after);
  }
  mz_ulong clen = mz_compressBound(mz_ulong(raw.size()));
  std::vector<uint8_t> comp(clen);
  if (mz_compress2(comp.data(), &clen, raw.data(), mz_ulong(raw.size()), 6) != MZ_OK) return *err = "compress failed", false;
  comp.resize(clen);
  std::vector<uint8_t> out = {'F', 'C', 'R', 'E', 'S', 'T', 'O', '1'};
  put_u32(out, uint32_t(raw.size()));
  out.insert(out.end(), comp.begin(), comp.end());
  put_u32(out, patch::crc32(out.data(), out.size()));
  FILE* f = std::fopen(path.c_str(), "wb");
  if (!f) return *err = "can't write " + path, false;
  const bool ok = std::fwrite(out.data(), 1, out.size(), f) == out.size();
  std::fclose(f);
  return ok || (*err = "write failed: " + path, false);
}

bool load(const std::string& path, RomImage& img, std::vector<Point>* points, std::string* err) {
  FILE* f = std::fopen(path.c_str(), "rb");
  if (!f) return *err = "no restore file", false;
  std::vector<uint8_t> d;
  uint8_t b[65536];
  for (size_t n; (n = std::fread(b, 1, sizeof b, f)) > 0;) d.insert(d.end(), b, b + n);
  std::fclose(f);
  if (d.size() < 16 || std::memcmp(d.data(), "FCRESTO1", 8)) return *err = "not a restore file", false;
  {
    Reader t{d, d.size() - 4};
    if (t.u32() != patch::crc32(d.data(), d.size() - 4)) return *err = "the restore file is damaged", false;
  }
  Reader h{d, 8};
  mz_ulong rlen = h.u32();
  std::vector<uint8_t> raw(rlen);
  if (mz_uncompress(raw.data(), &rlen, d.data() + 12, mz_ulong(d.size() - 16)) != MZ_OK || rlen != raw.size())
    return *err = "the restore file is damaged", false;
  Reader r{raw};
  auto str = [&]() {
    const uint32_t n = r.u32();
    const uint8_t* p = r.bytes(n);
    return p ? std::string(reinterpret_cast<const char*>(p), n) : std::string();
  };
  auto bytes = [&]() {
    const uint32_t n = r.u32();
    const uint8_t* p = r.bytes(n);
    return p ? std::vector<uint8_t>(p, p + n) : std::vector<uint8_t>();
  };
  std::vector<Point> pts(r.u32());
  for (auto& p : pts) {
    p.desc = str();
    p.when = str();
    p.journal = r.u32();
    p.guard = r.u8() != 0;
    p.sleep_halfsec = r.u32();
    p.script = str();
    if (!r.ok) break;
  }
  std::vector<RomImage::Change> j(r.ok ? r.u32() : 0);
  for (auto& c : j) {
    c.path = str();
    c.offset = r.u32();
    c.before = bytes();
    c.after = bytes();
    if (!r.ok) break;
  }
  if (!r.ok) return *err = "the restore file is truncated", false;
  for (const auto& p : pts)
    if (p.journal > j.size()) return *err = "the restore file is inconsistent", false;
  // the pack must hold the newest write of every journaled byte (bytes a later resize cut off are skipped)
  std::map<std::string, std::set<uint64_t>> seen;
  for (size_t i = j.size(); i-- > 0;) {
    const auto& c = j[i];
    std::vector<uint8_t> cur;
    std::string e2;
    size_t n = c.after.size();
    if (c.path != RomImage::kVolume) {  // clip to the file's current size (a later resize may have cut it)
      const RomImage::File* f = nullptr;
      for (const auto& x : img.files())
        if (x.path == c.path) f = &x;
      if (!f) return *err = "the restore file names " + c.path + ", which this pack lacks", false;
      n = c.offset >= f->size ? 0 : std::min<size_t>(n, f->size - c.offset);
    }
    if (!n) continue;
    if (!img.read_range(c.path, c.offset, n, &cur, &e2)) return *err = e2, false;
    auto& sn = seen[c.path];
    for (size_t k = 0; k < n; ++k) {
      if (!sn.insert(uint64_t(c.offset) + k).second) continue;
      if (cur[k] != c.after[k])
        return *err = "the pack was changed outside the ROM Creator after its restore points were saved (" + c.path + " at " +
                      std::to_string(uint64_t(c.offset) + k) + ", record " + std::to_string(i) + " of " + std::to_string(j.size()) + ")", false;
    }
  }
  img.journal = std::move(j);
  *points = std::move(pts);
  return true;
}

}  // namespace furby::restore
