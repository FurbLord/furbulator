#include "furby/gpl_nand_ctrl.h"

namespace furby {

namespace {
constexpr uint16_t kReqf = 0x8000, kAdr4 = 1 << 11, kAdr3 = 1 << 10, kAdr2 = 1 << 9;
constexpr uint16_t kNfbf = 0x8000, kNf16 = 0x4000;
int err_index(uint16_t a) {
  switch (a) {
    case 0x785E: return 0;
    case 0x785F: return 1;
    case 0x784E: return 2;
    case 0x784F: return 3;
    default: return -1;
  }
}
bool is_parity(uint16_t a) {  // line/column parity and check registers
  return (a >= 0x7848 && a <= 0x784D) || (a >= 0x7858 && a <= 0x785D);
}
}  // namespace

void GplNandController::reset() {
  ctrl_ = 0x00FF;
  addr_l_ = 0;
  int_ctrl_ = 0x1600;
  for (auto& e : err_) e = kErrFree;
}

bool GplNandController::io_read(uint16_t a, uint16_t* v) {
  switch (a) {
    case P_NF_Ctrl:
      *v = uint16_t((ctrl_ & 0x7FFF) | (ready() ? kNfbf : 0));
      return true;
    case P_NF_Data:
      ++data_reads;
      if (ctrl_ & kNf16) sixteen_bit_used = true;
      *v = nand_ ? nand_->read_data() : 0xFF;
      if (ready()) int_ctrl_ |= kReqf;
      return true;
    case P_NF_INT_Ctrl:
      *v = int_ctrl_;
      return true;
    case P_NF_CMD: case P_NF_AddrL: case P_NF_AddrH:
      *v = 0;  // write-only
      return true;
    case P_ECC_Ctrl:
      *v = 0;  // write-only bits
      return true;
    default:
      break;
  }
  if (const int i = err_index(a); i >= 0) {
    *v = err_[i];
    return true;
  }
  if (is_parity(a) && a != 0x785B && a != 0x785C && a != 0x785D && a != 0x784B && a != 0x784C && a != 0x784D) {
    *v = 0;  // computed parity: algorithm not documented
    return true;
  }
  return false;  // check registers (R/W) and checksum regs use the latch
}

bool GplNandController::io_write(uint16_t a, uint16_t v) {
  switch (a) {
    case P_NF_Ctrl:
      ctrl_ = uint16_t((ctrl_ & kNfbf) | (v & 0x7FFF));
      return true;
    case P_NF_CMD:
      ++commands;
      if (nand_) nand_->command(uint8_t(v));
      if (ready()) int_ctrl_ |= kReqf;
      return true;
    case P_NF_AddrL:
      addr_l_ = v;
      return true;
    case P_NF_AddrH:
      ++address_sends;
      if (nand_) {
        nand_->address(uint8_t(addr_l_));
        if (int_ctrl_ & kAdr2) nand_->address(uint8_t(addr_l_ >> 8));
        if (int_ctrl_ & kAdr3) nand_->address(uint8_t(v));
        if (int_ctrl_ & kAdr4) nand_->address(uint8_t(v >> 8));
      }
      if (ready()) int_ctrl_ |= kReqf;
      return true;
    case P_NF_Data:
      ++data_writes;
      if (ctrl_ & kNf16) sixteen_bit_used = true;
      if (nand_) nand_->write_data(uint8_t(v));
      if (ready()) int_ctrl_ |= kReqf;
      return true;
    case P_NF_INT_Ctrl:
      // bit 15: write 1 to clear; bits 14..9 R/W; bit 12 reserved (keeps reset value)
      int_ctrl_ = uint16_t((int_ctrl_ & kReqf & ~(v & kReqf)) | (v & 0x6E00) | (int_ctrl_ & 0x1000));
      return true;
    case P_ECC_Ctrl:
      if (v & 1) {  // ERST
        for (auto& e : err_) e = kErrFree;
      }
      if (v & 2) {  // CKP: stored data is reproduced exactly, so no error is reported
        for (auto& e : err_) e = kErrFree;
      }
      return true;
    default:
      break;
  }
  if (err_index(a) >= 0) return true;  // read-only
  return false;
}

}  // namespace furby
