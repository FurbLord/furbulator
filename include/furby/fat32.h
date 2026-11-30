// Read-only FAT32 (Microsoft FAT specification) with long file names.
// Used for the Furby Connect NAND volume rebuilt by GpFtl.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace furby {

class Fat32 {
 public:
  struct Entry {
    std::string name;   // long name if present, else 8.3
    std::string short_name;
    bool dir = false;
    uint32_t cluster = 0;
    uint32_t size = 0;
    uint64_t dirent = 0;  // volume offset of the 32-byte short directory entry (0 for the root)
  };

  bool open(const std::vector<uint8_t>* volume, std::string* err);
  // Paths use '/', are case-insensitive, and match long or 8.3 names.
  bool list(const std::string& path, std::vector<Entry>* out, std::string* err) const;
  bool read(const std::string& path, std::vector<uint8_t>* out, std::string* err) const;
  bool stat(const std::string& path, Entry* out, std::string* err) const;
  // Volume byte offset of each cluster of a file, in file order (for in-place edits).
  bool extents(const std::string& path, std::vector<uint64_t>* cluster_offsets, uint32_t* size,
               std::string* err) const;

  uint32_t cluster_count() const { return clusters_; }
  uint32_t bytes_per_cluster() const { return bps_ * spc_; }
  // For writers (RomImage::resize): where things are in the volume.
  uint64_t cluster_offset(uint32_t c) const;
  uint32_t next_cluster(uint32_t c) const;
  uint64_t fat_entry_offset(unsigned fat, uint32_t c) const { return (uint64_t(reserved_) + uint64_t(fat) * fatsz_) * bps_ + uint64_t(c) * 4; }
  unsigned fat_count() const { return nfats_; }
  uint64_t fsinfo_offset() const { return uint64_t(fsinfo_) * bps_; }  // 0 if none

 private:
  bool read_chain(uint32_t first, uint64_t limit, std::vector<uint8_t>* out) const;
  bool read_dir(uint32_t cluster, std::vector<Entry>* out) const;

  const std::vector<uint8_t>* v_ = nullptr;
  uint32_t bps_ = 0, spc_ = 0, reserved_ = 0, nfats_ = 0, fatsz_ = 0, root_ = 0;
  uint32_t total_ = 0, clusters_ = 0, fsinfo_ = 0;
  uint64_t data_off_ = 0;
};

}  // namespace furby
