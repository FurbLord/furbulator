#include "furby/nand_tc58bvg0s3.h"

#include <algorithm>
#include <fstream>

namespace furby {

constexpr uint8_t NandTc58bvg0s3::kId[5];

NandTc58bvg0s3::NandTc58bvg0s3() : mem_(kImageSize, 0xFF), reg_(kPageSize, 0xFF) {}

bool NandTc58bvg0s3::load(const std::string& path, std::string* err) {
  std::ifstream f(path, std::ios::binary);
  if (!f) {
    if (err) *err = "cannot open " + path;
    return false;
  }
  f.seekg(0, std::ios::end);
  if (size_t(f.tellg()) != kImageSize) {
    if (err) *err = path + ": expected " + std::to_string(kImageSize) + " bytes (raw dump with spare area)";
    return false;
  }
  f.seekg(0);
  f.read(reinterpret_cast<char*>(mem_.data()), std::streamsize(kImageSize));
  return bool(f);
}

bool NandTc58bvg0s3::load(const std::vector<uint8_t>& image, std::string* err) {
  if (image.size() != kImageSize) {
    if (err) *err = "NAND image: expected " + std::to_string(kImageSize) + " bytes (raw dump with spare area)";
    return false;
  }
  std::copy(image.begin(), image.end(), mem_.begin());
  return true;
}

bool NandTc58bvg0s3::save(const std::string& path, std::string* err) const {
  std::ofstream f(path, std::ios::binary);
  f.write(reinterpret_cast<const char*>(mem_.data()), std::streamsize(mem_.size()));
  if (!f && err) *err = "cannot write " + path;
  return bool(f);
}

uint8_t NandTc58bvg0s3::status() const {
  uint8_t s = 0x60;            // I/O6, I/O7: ready
  if (fail_) s |= 0x01;        // I/O1: fail
  if (!wp_low_) s |= 0x80;     // I/O8: 1 = not protected
  return s;
}

void NandTc58bvg0s3::load_register(unsigned page) {
  std::copy_n(mem_.begin() + std::ptrdiff_t(size_t(page) * kPageSize), kPageSize, reg_.begin());
}

void NandTc58bvg0s3::command(uint8_t cmd) {
  switch (cmd) {
    case 0xFF:  // Reset
      mode_ = Mode::Idle;
      pending_ = Pending::None;
      fail_ = false;
      break;
    case 0x00:  // Read (first set); also leaves status mode back to data output
      pending_ = Pending::Read;
      addr_.clear();
      if (mode_ == Mode::Status) mode_ = Mode::Data;
      break;
    case 0x30:  // Read confirm
    case 0x35:  // Read for copy-back confirm
      if (pending_ == Pending::Read && addr_.size() == 4) {
        col_ = addr_[0] | ((addr_[1] & 0x0F) << 8);
        row_ = addr_[2] | (addr_[3] << 8);
        load_register(row_);
        out_idx_ = col_;
        mode_ = Mode::Data;
        copyback_ = (cmd == 0x35);
        if (on_page_read) on_page_read(row_);
      }
      pending_ = Pending::None;
      break;
    case 0x05:  // Column change in serial data output
      pending_ = Pending::ColOut;
      addr_.clear();
      break;
    case 0xE0:
      if (pending_ == Pending::ColOut && addr_.size() == 2) {
        out_idx_ = addr_[0] | ((addr_[1] & 0x0F) << 8);
        mode_ = Mode::Data;
      }
      pending_ = Pending::None;
      break;
    case 0x80:  // Serial data input: register preset to FF, then address + data
      pending_ = Pending::Program;
      addr_.clear();
      std::fill(reg_.begin(), reg_.end(), 0xFF);
      copyback_ = false;
      mode_ = Mode::Idle;
      break;
    case 0x85:  // Column change in serial data input / copy-back program address
      pending_ = Pending::ColIn;
      addr_.clear();
      mode_ = Mode::Idle;
      break;
    case 0x10:  // Auto page program
      if (pending_ == Pending::Program || pending_ == Pending::ColIn) {
        fail_ = false;
        if (!wp_low_) {  // programming can only clear bits
          ++pages_programmed;
          uint8_t* p = mem_.data() + size_t(row_) * kPageSize;
          for (unsigned i = 0; i < kPageSize; ++i) p[i] &= reg_[i];
        }
      }
      pending_ = Pending::None;
      mode_ = Mode::Status;  // the datasheet sequence reads status (70h) next
      break;
    case 0x60:  // Auto block erase: 2 row cycles
      pending_ = Pending::Erase;
      addr_.clear();
      break;
    case 0xD0:
      if (pending_ == Pending::Erase && addr_.size() == 2) {
        const unsigned page = addr_[0] | (addr_[1] << 8);
        const unsigned block = page / kPagesPerBlock;
        fail_ = false;
        if (!wp_low_) ++blocks_erased;
        if (!wp_low_)
          std::fill_n(mem_.begin() + std::ptrdiff_t(size_t(block) * kPagesPerBlock * kPageSize),
                      size_t(kPagesPerBlock) * kPageSize, 0xFF);
      }
      pending_ = Pending::None;
      mode_ = Mode::Status;
      break;
    case 0x90:
      pending_ = Pending::Id;
      addr_.clear();
      break;
    case 0x70:
      mode_ = Mode::Status;
      break;
    case 0x7A:
      mode_ = Mode::Ecc;
      out_idx_ = 0;
      break;
    default:
      break;  // not in the command table: ignored
  }
}

void NandTc58bvg0s3::address(uint8_t a) {
  if (pending_ == Pending::None) return;
  addr_.push_back(a);
  switch (pending_) {
    case Pending::Id:
      if (addr_.size() == 1) {
        mode_ = Mode::Id;
        out_idx_ = 0;
        pending_ = Pending::None;
      }
      break;
    case Pending::Program:
      if (addr_.size() == 4) {
        col_ = addr_[0] | ((addr_[1] & 0x0F) << 8);
        row_ = addr_[2] | (addr_[3] << 8);
      }
      break;
    case Pending::ColIn:
      // 2 cycles: column change; 4 cycles: copy-back program to a new page.
      if (addr_.size() >= 2) col_ = addr_[0] | ((addr_[1] & 0x0F) << 8);
      if (addr_.size() == 4) row_ = addr_[2] | (addr_[3] << 8);
      break;
    default:
      break;
  }
}

void NandTc58bvg0s3::write_data(uint8_t d) {
  if (pending_ != Pending::Program && pending_ != Pending::ColIn) return;
  if (col_ < kPageSize) reg_[col_++] = d;
}

uint8_t NandTc58bvg0s3::read_data() {
  switch (mode_) {
    case Mode::Data:
      return out_idx_ < kPageSize ? reg_[out_idx_++] : 0xFF;
    case Mode::Status:
      return status();
    case Mode::Id:
      return out_idx_ < 5 ? kId[out_idx_++] : 0xFF;
    case Mode::Ecc: {  // one byte per 528-byte sector: [7:4] sector, [3:0] 0000 = no error
      if (out_idx_ >= 4) return 0xFF;
      return uint8_t(out_idx_++ << 4);
    }
    default:
      return 0xFF;
  }
}

std::vector<uint8_t> NandTc58bvg0s3::read_page(unsigned page, unsigned column, unsigned n) {
  command(0x00);
  address(uint8_t(column));
  address(uint8_t(column >> 8));
  address(uint8_t(page));
  address(uint8_t(page >> 8));
  command(0x30);
  std::vector<uint8_t> out(n);
  for (auto& b : out) b = read_data();
  return out;
}

}  // namespace furby
