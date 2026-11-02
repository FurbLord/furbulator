// NAND flash controller of the GeneralPlus SoC (registers 0x7848-0x785F, 0x7830-0x7833).
//
// Source: GPL162002A/162003A Programming Guide, chapter 17 "NAND Flash Interface"
// (datasets/generalplus-docs/) - the SIBLING chip. The GPL162004A firmware uses
// the same register addresses; this chip's own NAND chapter is not available.
//
// Implemented (as documented in ch. 17.3):
//   P_NF_Ctrl     0x7850  [15] NFBF ready (read-only, from the device), [14] 8/16-bit, [7:0] timing (latched)
//   P_NF_CMD      0x7851  write -> command cycle to the NAND
//   P_NF_AddrL    0x7852  cycles 1 (bits 7:0) and 2 (bits 15:8), latched
//   P_NF_AddrH    0x7853  cycles 3 and 4; writing it sends the address: cycle 1 always,
//                         cycle 2/3/4 if ADR2EN/ADR3EN/ADR4EN ("write dummy values to
//                         P_NF_AddrH ... otherwise the address will not be sent")
//   P_NF_Data     0x7854  8-bit mode: data in bits 7:0
//   P_NF_INT_Ctrl 0x7855  [15] REQF set after command/address/data when ready, write 1 to clear;
//                         [11:9] ADR4EN/ADR3EN/ADR2EN; reset 0x1600
//   P_ECC_Ctrl    0x7857  ERST resets the ECC state; CKP sets the error-flag registers
//   P_ECC_ERRx    0x784E/F, 0x785E/F  reset / check result 0x07FF (no 1ERR/2ERR)
// Not implemented (behaviour not specified): ECC line/column parity values (the
// parity bit layout is not given - they read 0), checksum algorithm (0x7830-0x7833
// latch), DMA requests (DMAEN), interrupt requests (INTEN -> IRQ5/FIQ), 16-bit NAND
// data access (the Furby part is x8). Register 0x7856 is not documented and is left
// to the generic latch.
#pragma once

#include <cstdint>

#include "furby/gpl162004a.h"
#include "furby/nand_tc58bvg0s3.h"

namespace furby {

class GplNandController : public GplIoHandler {
 public:
  enum : uint16_t {
    P_ECC_ERR0_HB = 0x784E, P_ECC_ERR1_HB = 0x784F,
    P_NF_Ctrl = 0x7850, P_NF_CMD = 0x7851, P_NF_AddrL = 0x7852, P_NF_AddrH = 0x7853,
    P_NF_Data = 0x7854, P_NF_INT_Ctrl = 0x7855, P_ECC_Ctrl = 0x7857,
    P_ECC_ERR0_LB = 0x785E, P_ECC_ERR1_LB = 0x785F,
  };
  static constexpr uint16_t kErrFree = 0x07FF;

  explicit GplNandController(NandTc58bvg0s3* nand = nullptr) : nand_(nand) { reset(); }
  void attach(NandTc58bvg0s3* nand) { nand_ = nand; }
  void reset();

  bool io_read(uint16_t addr, uint16_t* value) override;
  bool io_write(uint16_t addr, uint16_t value) override;

  // Statistics for the CLI.
  uint64_t commands = 0, address_sends = 0, data_reads = 0, data_writes = 0;
  bool sixteen_bit_used = false;

 private:
  bool ready() const { return !nand_ || nand_->ready(); }
  NandTc58bvg0s3* nand_;
  uint16_t ctrl_ = 0x00FF, addr_l_ = 0, int_ctrl_ = 0x1600;
  uint16_t err_[4] = {kErrFree, kErrFree, kErrFree, kErrFree};
};

}  // namespace furby
