#include "furby/fat32.h"

#include <algorithm>
#include <cctype>
#include <cstring>

namespace furby {

namespace {
uint16_t le16(const uint8_t* p) { return uint16_t(p[0] | (p[1] << 8)); }
uint32_t le32(const uint8_t* p) { return uint32_t(p[0] | (p[1] << 8) | (p[2] << 16) | (uint32_t(p[3]) << 24)); }

std::string lower(std::string s) {
  for (auto& c : s) c = char(std::tolower(static_cast<unsigned char>(c)));
  return s;
}

std::vector<std::string> split(const std::string& path) {
  std::vector<std::string> parts;
  std::string cur;
  for (char c : path) {
    if (c == '/' || c == '\\') {
      if (!cur.empty()) parts.push_back(cur);
      cur.clear();
    } else {
      cur += c;
    }
  }
  if (!cur.empty()) parts.push_back(cur);
  return parts;
}

void append_utf8(std::string* s, uint16_t c) {
  if (c < 0x80) {
    *s += char(c);
  } else if (c < 0x800) {
    *s += char(0xC0 | (c >> 6));
    *s += char(0x80 | (c & 0x3F));
  } else {
    *s += char(0xE0 | (c >> 12));
    *s += char(0x80 | ((c >> 6) & 0x3F));
    *s += char(0x80 | (c & 0x3F));
  }
}
}  // namespace

bool Fat32::open(const std::vector<uint8_t>* volume, std::string* err) {
  v_ = volume;
  const auto& v = *volume;
  if (v.size() < 512 || v[510] != 0x55 || v[511] != 0xAA) {
    if (err) *err = "no boot sector signature";
    return false;
  }
  const uint8_t* b = v.data();
  bps_ = le16(b + 11);
  spc_ = b[13];
  reserved_ = le16(b + 14);
  nfats_ = b[16];
  total_ = le16(b + 19) ? le16(b + 19) : le32(b + 32);
  fatsz_ = le16(b + 22) ? le16(b + 22) : le32(b + 36);
  root_ = le32(b + 44);
  fsinfo_ = le16(b + 48);
  if (bps_ == 0 || spc_ == 0 || nfats_ == 0 || fatsz_ == 0 || le16(b + 22) != 0) {
    if (err) *err = "not a FAT32 boot sector";
    return false;
  }
  data_off_ = uint64_t(reserved_ + uint64_t(nfats_) * fatsz_) * bps_;
  clusters_ = uint32_t((uint64_t(total_) * bps_ - data_off_) / (uint64_t(bps_) * spc_));
  return true;
}

uint64_t Fat32::cluster_offset(uint32_t c) const {
  return data_off_ + uint64_t(c - 2) * bps_ * spc_;
}

uint32_t Fat32::next_cluster(uint32_t c) const {
  const uint64_t off = uint64_t(reserved_) * bps_ + uint64_t(c) * 4;
  if (off + 4 > v_->size()) return 0x0FFFFFFF;
  return le32(v_->data() + off) & 0x0FFFFFFF;
}

bool Fat32::read_chain(uint32_t c, uint64_t limit, std::vector<uint8_t>* out) const {
  const uint32_t csize = bps_ * spc_;
  out->clear();
  uint32_t guard = clusters_ + 2;
  while (c >= 2 && c < 0x0FFFFFF8 && out->size() < limit) {
    if (--guard == 0 || c >= clusters_ + 2) return false;
    const uint64_t off = cluster_offset(c);
    if (off + csize > v_->size()) return false;
    out->insert(out->end(), v_->begin() + std::ptrdiff_t(off), v_->begin() + std::ptrdiff_t(off + csize));
    c = next_cluster(c);
  }
  if (out->size() > limit) out->resize(limit);
  return true;
}

bool Fat32::read_dir(uint32_t cluster, std::vector<Entry>* out) const {
  std::vector<uint8_t> d;
  if (!read_chain(cluster, UINT64_MAX, &d)) return false;
  std::vector<uint64_t> coff;  // volume offset of each directory cluster
  {
    uint32_t c = cluster, guard = clusters_ + 2;
    while (c >= 2 && c < 0x0FFFFFF8 && --guard) {
      coff.push_back(cluster_offset(c));
      c = next_cluster(c);
    }
  }
  const uint32_t csize = bps_ * spc_;
  out->clear();
  std::vector<uint16_t> lfn;
  for (size_t i = 0; i + 32 <= d.size(); i += 32) {
    const uint8_t* e = d.data() + i;
    if (e[0] == 0x00) break;
    if (e[0] == 0xE5) { lfn.clear(); continue; }
    if (e[11] == 0x0F) {  // long-name fragment, stored last-first
      const unsigned seq = e[0] & 0x1F;
      if (e[0] & 0x40) lfn.assign(size_t(seq) * 13, 0xFFFF);
      if (seq == 0 || size_t(seq) * 13 > lfn.size()) { lfn.clear(); continue; }
      static const int pos[13] = {1, 3, 5, 7, 9, 14, 16, 18, 20, 22, 24, 28, 30};
      for (int k = 0; k < 13; ++k) lfn[(seq - 1) * 13 + k] = le16(e + pos[k]);
      continue;
    }
    if (e[11] & 0x08) { lfn.clear(); continue; }  // volume label
    Entry ent;
    std::string base(reinterpret_cast<const char*>(e), 8), ext(reinterpret_cast<const char*>(e + 8), 3);
    base.erase(base.find_last_not_of(' ') + 1);
    ext.erase(ext.find_last_not_of(' ') + 1);
    ent.short_name = ext.empty() ? base : base + "." + ext;
    ent.name = ent.short_name;
    if (!lfn.empty()) {
      std::string s;
      for (uint16_t ch : lfn) {
        if (ch == 0x0000 || ch == 0xFFFF) break;
        append_utf8(&s, ch);
      }
      if (!s.empty()) ent.name = s;
    }
    lfn.clear();
    ent.dir = e[11] & 0x10;
    ent.cluster = (uint32_t(le16(e + 20)) << 16) | le16(e + 26);
    ent.size = le32(e + 28);
    if (i / csize < coff.size()) ent.dirent = coff[i / csize] + i % csize;
    if (ent.short_name == "." || ent.short_name == "..") continue;
    out->push_back(ent);
  }
  return true;
}

bool Fat32::stat(const std::string& path, Entry* out, std::string* err) const {
  Entry cur;
  cur.dir = true;
  cur.cluster = root_;
  cur.name = "/";
  for (const auto& part : split(path)) {
    if (!cur.dir) {
      if (err) *err = cur.name + " is not a directory";
      return false;
    }
    std::vector<Entry> ents;
    if (!read_dir(cur.cluster, &ents)) {
      if (err) *err = "corrupt directory";
      return false;
    }
    const std::string want = lower(part);
    auto it = std::find_if(ents.begin(), ents.end(), [&](const Entry& e) {
      return lower(e.name) == want || lower(e.short_name) == want;
    });
    if (it == ents.end()) {
      if (err) *err = "not found: " + path;
      return false;
    }
    cur = *it;
  }
  *out = cur;
  return true;
}

bool Fat32::list(const std::string& path, std::vector<Entry>* out, std::string* err) const {
  Entry e;
  if (!stat(path, &e, err)) return false;
  if (!e.dir) {
    *out = {e};
    return true;
  }
  if (!read_dir(e.cluster, out)) {
    if (err) *err = "corrupt directory";
    return false;
  }
  return true;
}

bool Fat32::read(const std::string& path, std::vector<uint8_t>* out, std::string* err) const {
  Entry e;
  if (!stat(path, &e, err)) return false;
  if (e.dir) {
    if (err) *err = path + " is a directory";
    return false;
  }
  if (e.size == 0) {
    out->clear();
    return true;
  }
  if (!read_chain(e.cluster, e.size, out) || out->size() != e.size) {
    if (err) *err = "broken cluster chain: " + path;
    return false;
  }
  return true;
}

bool Fat32::extents(const std::string& path, std::vector<uint64_t>* offs, uint32_t* size, std::string* err) const {
  Entry e;
  if (!stat(path, &e, err)) return false;
  if (e.dir) {
    if (err) *err = path + " is a directory";
    return false;
  }
  offs->clear();
  const uint32_t csize = bps_ * spc_;
  uint32_t c = e.cluster, guard = clusters_ + 2;
  while (c >= 2 && c < 0x0FFFFFF8 && uint64_t(offs->size()) * csize < e.size) {
    if (--guard == 0 || c >= clusters_ + 2) {
      if (err) *err = "broken cluster chain";
      return false;
    }
    offs->push_back(cluster_offset(c));
    c = next_cluster(c);
  }
  *size = e.size;
  return true;
}

}  // namespace furby
