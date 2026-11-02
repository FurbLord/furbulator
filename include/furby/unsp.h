// Sunplus / GeneralPlus u'nSP CPU core (ISA 1.2 and 2.0).
//
// Sources (datasets/unsp-docs/):
//   [ISA]   "unSP ISA-1.2 Manual", Sunplus 2004 - encodings, flags, semantics.
//   [GUIDE] "unSP Programmer's Guide" V1.0, GeneralPlus 2007 - ISA 2.0 additions
//           (R8-R15, 0xFF80 extended group, BITOP [A16]), interrupt model.
//
// Implemented only where the documents define the behaviour. These are
// documented-but-underspecified and therefore NOT implemented; executing them
// stops the core with a Trap (reason says why):
//   * DIVS / DIVQ           - only the algorithm name is given, not register-level effects
//   * MULS (inner product)  - final Rd/Rs pointer values and accumulate-vs-assign unclear
// Interpreted from worked examples (see unsp.cpp): ASROR / LSLOR / LSROR.
// Interpreted from firmware usage (see unsp.cpp): 2.0 extended PUSH/POP.
// Other gaps (also listed in README):
//   * Carry after the multi-cycle ASR/LSL/LSR shift is not specified: C is left unchanged.
//   * Cycle counts are not modelled (wait states of this board are unknown);
//     the core counts instructions.
#pragma once

#include <cstdint>
#include <string>

#include "furby/bus.h"

namespace furby {

enum class UnspIsa { V1_2, V2_0 };

class Unsp {
 public:
  // Register numbers as encoded in instruction fields [ISA "Registers Bank"].
  enum Reg : int { SP = 0, R1, R2, R3, R4, BP, SR, PC, R8, R9, R10, R11, R12, R13, R14, R15 };

  // SR flag bits [ISA "Status Register"].
  static constexpr uint16_t kFlagC = 1 << 6, kFlagS = 1 << 7, kFlagZ = 1 << 8, kFlagN = 1 << 9;

  // FR fields [ISA "Flag Register"].
  static constexpr uint16_t kFrAq = 1 << 14, kFrBnk = 1 << 13, kFrFra = 1 << 12, kFrFir = 1 << 11,
                            kFrFiq = 1 << 6, kFrIrq = 1 << 5, kFrIne = 1 << 4;

  enum class Status { Ok, Trap };
  struct Trap {
    uint32_t addr = 0;  // 22-bit address of the trapping instruction
    uint16_t op = 0;
    std::string reason;
  };

  explicit Unsp(Bus& bus, UnspIsa isa = UnspIsa::V2_0);

  // Hardware reset: registers cleared, FR = PRI 1000b, PC <- [RESET vector].
  void reset();
  // Start execution at a 22-bit address (used when no boot ROM is available).
  void set_pc22(uint32_t addr);

  Status step();
  // Up to n instructions in a tight loop; stops early on a trap or right after an
  // instruction that sets *stop (e.g. an I/O access). After every completed instruction
  // `cycles` is added to *acc1 and *acc2 (so time is exact even when an I/O access in the
  // middle of the batch reads it). Returns how many completed.
  uint64_t run_batch(uint64_t n, const bool* stop, uint64_t cycles, uint64_t* acc1, uint64_t* acc2);
  bool trapped() const { return trapped_; }
  const Trap& trap() const { return trap_; }
  uint64_t instructions() const { return insns_; }

  // Interrupt inputs (level). Priority: BREAK > FIQ > IRQ0 > ... > IRQ7.
  void set_fiq(bool level) { fiq_line_ = level; }
  void set_irq(int n, bool level);
  // TEST[1:0] pins select the vector table base [GUIDE Table 1.8].
  void set_test_pins(unsigned test) { test_ = test & 3; }

  // R0-R7 and R8-R15 live in r_[0..15]. With FR.BNK set, R1-R4 are the secondary bank
  // SR1-SR4 [ISA "Registers Bank"]: the banks are swapped when BNK changes (apply_fr), so
  // register access itself is a plain index.
  uint16_t reg(int i) const { return r_[i & 15]; }
  void set_reg(int i, uint16_t v) { r_[i & 15] = v; }
  uint16_t fr() const { return fr_; }
  void set_fr(uint16_t v) { apply_fr(v); }
  uint32_t pc22() const { return (uint32_t(cs()) << 16) | r_[PC]; }
  uint32_t insn_addr() const { return insn_addr_; }  // address of the instruction being executed
  unsigned cs() const { return r_[SR] & 0x3F; }
  unsigned ds() const { return r_[SR] >> 10; }
  unsigned sb() const { return (fr_ >> 7) & 0xF; }

 private:
  // Execution helpers
  uint16_t fetch() {
    const uint16_t w = rd16(pc22());
    // CS is incremented when PC wraps [ISA "Status Register"].
    if (++r_[PC] == 0) set_cs(cs() + 1);
    return w;
  }
  void apply_fr(uint16_t v) {
    if ((fr_ ^ v) & kFrBnk)
      for (int i = 0; i < 4; ++i) {
        const uint16_t t = r_[R1 + i];
        r_[R1 + i] = sec_[i];
        sec_[i] = t;
      }
    fr_ = v;
  }
  uint16_t rd16(uint32_t a) { return bus_.cpu_read(a); }
  void wr16(uint32_t a, uint16_t v) { bus_.cpu_write(a, v); }
  void set_cs(unsigned v) { r_[SR] = (r_[SR] & ~0x003F) | (v & 0x3F); }
  void set_ds(unsigned v) { r_[SR] = (r_[SR] & 0x03FF) | uint16_t((v & 0x3F) << 10); }
  void set_sb(unsigned v) { fr_ = (fr_ & ~(0xF << 7)) | uint16_t((v & 0xF) << 7); }
  bool flag(uint16_t f) const { return r_[SR] & f; }
  void push(uint16_t v);
  uint16_t pop();
  uint32_t vector(uint16_t base) const;

  void exec(uint16_t op);
  void exec_e(uint16_t op);
  void exec_f(uint16_t op);
  void exec_ext(uint16_t ext);
  void exec_misc(uint16_t op);

  bool alu(unsigned op, uint16_t a, uint16_t b, uint16_t* out, bool* writeback, bool flags);
  void alu_to_reg(unsigned op, int rd, uint16_t a, uint16_t b);
  void alu_to_mem(unsigned op, uint32_t addr, uint16_t a, uint16_t b);
  void alu_mem_operand(unsigned op, int rd, uint32_t addr);  // Rd op= [addr] / STORE
  void indirect(unsigned op, int rd, int rs, bool d, unsigned at);
  uint16_t shift_operand(uint16_t v, unsigned sft, unsigned n);
  void lsft(int rd, unsigned type, int rs);
  void bitop(unsigned bop, uint16_t* v, unsigned bit);
  void branch(unsigned cond, bool backward, unsigned imm);
  void push_regs(int rh, unsigned n, int rs);
  void pop_regs(int rd, unsigned n, int rs);
  void call(uint32_t target);
  void reti();
  void mul(int rd, int rs, bool sd, bool ss);
  bool check_interrupts();
  void enter_interrupt(uint16_t vec_base, int irq);  // irq = -1 for FIQ/BREAK

  void undefined(const char* what = "undefined opcode");
  void unsupported(const char* what);
  void muls(int rd, int rs, bool sd, bool ss, unsigned n);

  Bus& bus_;
  UnspIsa isa_;
  uint16_t r_[16] = {};   // SP R1 R2 R3 R4 BP SR PC, R8-R15 (ISA 2.0)
  uint16_t sec_[4] = {};  // the R1-R4 bank not currently selected by FR.BNK (ISA 1.2+)
  uint16_t fr_ = 0;

  bool fiq_line_ = false;
  uint8_t irq_lines_ = 0;
  unsigned test_ = 0;
  bool in_brk_ = false, in_fiq_ = false;
  unsigned irq_depth_ = 0;
  // "FIQ, IRQ and user routine has their own shift buffers" [GUIDE 2.3.2]:
  // SB banks, swapped into FR[10:7] when the CPU changes mode.
  uint8_t sb_bank_[3] = {};
  unsigned sb_mode() const { return in_fiq_ ? 2 : (irq_depth_ > 0 ? 1 : 0); }
  void sb_save() { sb_bank_[sb_mode()] = uint8_t(sb()); }
  void sb_load() { set_sb(sb_bank_[sb_mode()]); }

  uint32_t insn_addr_ = 0;
  uint16_t insn_op_ = 0;
  bool trapped_ = false;
  Trap trap_;
  uint64_t insns_ = 0;
};

}  // namespace furby
