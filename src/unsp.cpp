// u'nSP core. Section references are to the documents named in unsp.h.
#include "furby/unsp.h"

namespace furby {

namespace {
// Vector addresses for TEST[1:0] = 00 [GUIDE Table 1.8 / ISA "Software interrupt"].
constexpr uint16_t kVecBreak = 0xFFF5, kVecFiq = 0xFFF6, kVecReset = 0xFFF7, kVecIrq0 = 0xFFF8;

// ALU_OP codes [ISA "ALU operations ..." tables].
enum : unsigned {
  kAdd = 0x0, kAdc = 0x1, kSub = 0x2, kSbc = 0x3, kCmp = 0x4, kNeg = 0x6,
  kXor = 0x8, kLoad = 0x9, kOr = 0xA, kAnd = 0xB, kTest = 0xC, kStore = 0xD,
};
}  // namespace

Unsp::Unsp(Bus& bus, UnspIsa isa) : bus_(bus), isa_(isa) {}

// ---------------------------------------------------------------- registers


void Unsp::set_irq(int n, bool level) {
  if (n < 0 || n > 7) return;
  if (level)
    irq_lines_ |= uint8_t(1u << n);
  else
    irq_lines_ &= uint8_t(~(1u << n));
}

uint32_t Unsp::vector(uint16_t base) const {
  // TEST[1:0]: 00 -> 0xFFFx, 01 -> 0xFFEx, 10 -> 0x7FFx, 11 -> 0x7FEx.
  uint32_t a = base;
  if (test_ & 1) a -= 0x10;
  if (test_ & 2) a -= 0x8000;
  return a;
}

void Unsp::reset() {
  for (auto& v : r_) v = 0;
  for (auto& v : sec_) v = 0;
  // FR defaults [ISA "Flag Register"]: AQ 0, BNK 0, FRA 0, FIR 0 (FIR move ON),
  // SB 0, FIQ/IRQ disabled, INE off, PRI = 1000b.
  fr_ = 0x0008;
  in_brk_ = in_fiq_ = false;
  irq_depth_ = 0;
  for (auto& b : sb_bank_) b = 0;
  trapped_ = false;
  trap_ = {};
  r_[PC] = rd16(vector(kVecReset));  // CS = 0
}

void Unsp::set_pc22(uint32_t addr) {
  r_[PC] = uint16_t(addr);
  set_cs(addr >> 16);
}

// ---------------------------------------------------------------- helpers


void Unsp::push(uint16_t v) {  // stack lives in page 0, grows down
  wr16(r_[SP], v);
  --r_[SP];
}

uint16_t Unsp::pop() {
  ++r_[SP];
  return rd16(r_[SP]);
}

void Unsp::undefined(const char* what) {
  trapped_ = true;
  trap_ = {insn_addr_, insn_op_, what};
}

void Unsp::unsupported(const char* what) {
  trapped_ = true;
  trap_ = {insn_addr_, insn_op_,
           std::string("not implemented (not fully specified in ISA docs): ") + what};
}

// ---------------------------------------------------------------- ALU

// Flags [ISA "Status Register", GUIDE 1.10]: N = bit 15, C = bit 16 (carry),
// S = bit 17 of the 18-bit result (sign of the true signed result), Z = zero.
[[gnu::always_inline]] inline bool Unsp::alu(unsigned op, uint16_t a, uint16_t b, uint16_t* out, bool* wb, bool flags) {
  uint16_t res = 0;
  bool arith = false, writeback = true;
  bool c = false, s = false;
  switch (op) {
    case kAdd: case kAdc: case kSub: case kSbc: case kCmp: {
      const uint16_t bb = (op >= kSub) ? uint16_t(~b) : b;
      unsigned cin = 0;
      if (op == kAdc || op == kSbc) cin = flag(kFlagC) ? 1 : 0;
      if (op == kSub || op == kCmp) cin = 1;
      const uint32_t u = uint32_t(a) + bb + cin;
      const int32_t sres = int32_t(int16_t(a)) + int32_t(int16_t(bb)) + int32_t(cin);
      res = uint16_t(u);
      c = (u >> 16) & 1;
      s = sres < 0;
      arith = true;
      writeback = (op != kCmp);
      break;
    }
    case kNeg: res = uint16_t(~b + 1); break;
    case kXor: res = a ^ b; break;
    case kLoad: res = b; break;
    case kOr: res = a | b; break;
    case kAnd: res = a & b; break;
    case kTest: res = a & b; writeback = false; break;
    default: return false;  // 0101, 0111, STORE (handled by callers), 1110, 1111
  }
  if (flags) {
    uint16_t sr = r_[SR] & ~(kFlagN | kFlagZ);
    if (res & 0x8000) sr |= kFlagN;
    if (res == 0) sr |= kFlagZ;
    if (arith) {
      sr &= ~(kFlagS | kFlagC);
      if (s) sr |= kFlagS;
      if (c) sr |= kFlagC;
    }
    r_[SR] = sr;
  }
  *out = res;
  *wb = writeback;
  return true;
}

[[gnu::always_inline]] inline void Unsp::alu_to_reg(unsigned op, int rd, uint16_t a, uint16_t b) {
  uint16_t res;
  bool wb;
  // "the flags will not be changed if the destination register is PC" [GUIDE 1.10]
  if (!alu(op, a, b, &res, &wb, rd != PC)) return undefined();
  if (wb) set_reg(rd, res);
}

void Unsp::alu_to_mem(unsigned op, uint32_t addr, uint16_t a, uint16_t b) {
  uint16_t res;
  bool wb;
  if (!alu(op, a, b, &res, &wb, true)) return undefined();
  if (wb) wr16(addr, res);
}

[[gnu::always_inline]] inline void Unsp::alu_mem_operand(unsigned op, int rd, uint32_t addr) {
  if (op == kStore) return wr16(addr, reg(rd));
  alu_to_reg(op, rd, reg(rd), rd16(addr));
}

// Indirect addressing {D:}[Rs@] [ISA "ALU operations with indirect memory addressing"].
// at: 0 = [Rs], 1 = [Rs--], 2 = [Rs++], 3 = [++Rs]. With D: the page comes from DS
// and DS follows the pointer across page boundaries; without D: page 0.
void Unsp::indirect(unsigned op, int rd, int rs, bool d, unsigned at) {
  auto step_ptr = [&](int delta) {
    const uint16_t old = reg(rs);
    const uint16_t nv = uint16_t(old + delta);
    set_reg(rs, nv);
    if (d && delta > 0 && nv == 0) set_ds(ds() + 1);
    if (d && delta < 0 && old == 0) set_ds(ds() - 1);
  };
  if (at == 3) step_ptr(+1);
  const uint32_t addr = d ? (uint32_t(ds()) << 16) | reg(rs) : reg(rs);
  if (op == kStore) {
    wr16(addr, reg(rd));
    if (at == 1) step_ptr(-1);
    if (at == 2) step_ptr(+1);
    return;
  }
  const uint16_t operand = rd16(addr);
  if (at == 1) step_ptr(-1);
  if (at == 2) step_ptr(+1);
  alu_to_reg(op, rd, reg(rd), operand);
}

// Shifted register operand with the 4-bit shift buffer SB = FR[10:7]
// [ISA "ALU operations with shifted register operand", bit diagrams].
uint16_t Unsp::shift_operand(uint16_t v, unsigned sft, unsigned n) {
  const unsigned sbv = sb();
  const uint16_t lowmask = uint16_t((1u << n) - 1);
  uint16_t res = v;
  unsigned nsb = sbv;
  switch (sft) {
    case 1:  // ASR
      res = uint16_t(int16_t(v) >> n);
      nsb = (((v & lowmask) << (4 - n)) | (sbv >> n)) & 0xF;
      break;
    case 2:  // LSL
      res = uint16_t(v << n);
      nsb = ((sbv << n) | (v >> (16 - n))) & 0xF;
      break;
    case 3:  // LSR
      res = uint16_t(v >> n);
      nsb = (((v & lowmask) << (4 - n)) | (sbv >> n)) & 0xF;
      break;
    case 4:  // ROL (through SB)
      res = uint16_t((v << n) | (sbv >> (4 - n)));
      nsb = ((sbv << n) | (v >> (16 - n))) & 0xF;
      break;
    case 5:  // ROR (through SB)
      res = uint16_t((v >> n) | ((sbv & lowmask) << (16 - n)));
      nsb = (((v & lowmask) << (4 - n)) | (sbv >> n)) & 0xF;
      break;
  }
  set_sb(nsb);
  return res;
}

// Multi-cycle shift Rd = Rd LSFT Rs [ISA "Shift operations"].
void Unsp::lsft(int rd, unsigned type, int rs) {
  const uint16_t v = reg(rd);
  switch (type) {
    case 0: {  // ASR, count Rs[4:0]
      const unsigned n = reg(rs) & 0x1F;
      set_reg(rd, n >= 16 ? uint16_t((v & 0x8000) ? 0xFFFF : 0) : uint16_t(int16_t(v) >> n));
      break;
    }
    case 2: {  // LSL
      const unsigned n = reg(rs) & 0x1F;
      set_reg(rd, n >= 16 ? 0 : uint16_t(v << n));
      break;
    }
    case 4: {  // LSR
      const unsigned n = reg(rs) & 0x1F;
      set_reg(rd, n >= 16 ? 0 : uint16_t(v >> n));
      break;
    }
    case 6: case 7: {  // ROL / ROR through carry, count Rs[3:0]
      const unsigned n = reg(rs) & 0xF;
      uint16_t x = v;
      bool c = flag(kFlagC);
      for (unsigned i = 0; i < n; ++i) {
        if (type == 6) {
          const bool out = x & 0x8000;
          x = uint16_t((x << 1) | (c ? 1 : 0));
          c = out;
        } else {
          const bool out = x & 1;
          x = uint16_t((x >> 1) | (c ? 0x8000 : 0));
          c = out;
        }
      }
      set_reg(rd, x);
      r_[SR] = c ? (r_[SR] | kFlagC) : (r_[SR] & ~kFlagC);
      break;
    }
    case 1: case 3: case 5: {
      // ASROR / LSLOR / LSROR: 32-bit shift into MR = {R4,R3}. The ISA text only
      // says "the shifted bits and R4/R3 will be applied an OR operation"; the
      // rule below is the one that makes both worked examples in the manual
      // correct 32-bit shifts:
      //   "R4 = R4 LSL R1; MR |= R3 LSL R1"  (DIVQ example: shift dividend left)
      //   "R3 = R3 LSR R1; MR |= R4 ASR R1"  ("32-bits arithmetic right shift")
      // Left:  R3 = low16(Rd << n),  R4 |= high16(Rd << n)
      // Right: R4 = high16((Rd:0) >> n), R3 |= low16((Rd:0) >> n)
      const unsigned n = reg(rs) & 0x1F;
      if (type == 3) {
        const uint64_t x = uint64_t(v) << n;
        set_reg(R3, uint16_t(x));
        set_reg(R4, uint16_t(reg(R4) | uint16_t(x >> 16)));
      } else {
        const int64_t hi = (type == 1) ? int64_t(int16_t(v)) : int64_t(v);
        const uint64_t x = uint64_t((hi * 65536) >> n);  // arithmetic for ASROR (sign-extended)
        set_reg(R4, uint16_t(x >> 16));
        set_reg(R3, uint16_t(reg(R3) | uint16_t(x)));
      }
      break;
    }
  }
}

// TSTB/SETB/CLRB/INVB: Z = 1 if the original bit was 0 [ISA "Bit operations"].
void Unsp::bitop(unsigned bop, uint16_t* v, unsigned bit) {
  const uint16_t m = uint16_t(1u << (bit & 0xF));
  r_[SR] = (*v & m) ? (r_[SR] & ~kFlagZ) : (r_[SR] | kFlagZ);
  switch (bop) {
    case 1: *v |= m; break;
    case 2: *v &= uint16_t(~m); break;
    case 3: *v ^= m; break;
  }
}

// Short branch: target = PC (already past this instruction) +/- IM6 [ISA "Branch operations"].
void Unsp::branch(unsigned cond, bool backward, unsigned imm) {
  const bool C = flag(kFlagC), S = flag(kFlagS), Z = flag(kFlagZ), N = flag(kFlagN);
  bool take = false;
  switch (cond) {
    case 0x0: take = !C; break;              // JCC/JB/JNAE
    case 0x1: take = C; break;               // JCS/JNB/JAE
    case 0x2: take = !S; break;              // JSC/JGE/JNL
    case 0x3: take = S; break;               // JSS/JNGE/JL
    case 0x4: take = !Z; break;              // JNE/JNZ
    case 0x5: take = Z; break;               // JZ/JE
    case 0x6: take = !N; break;              // JPL
    case 0x7: take = N; break;               // JMI
    case 0x8: take = !(!Z && C); break;      // JBE/JNA
    case 0x9: take = !Z && C; break;         // JNBE/JA
    case 0xA: take = !(!Z && !S); break;     // JLE/JNG
    case 0xB: take = !Z && !S; break;        // JNLE/JG
    case 0xC: take = N == S; break;          // JVC
    case 0xD: take = N != S; break;          // JVS
    case 0xE: take = true; break;            // JMP
  }
  if (take) r_[PC] = uint16_t(backward ? r_[PC] - imm : r_[PC] + imm);
}

// PUSH RH..RL to [Rs]: Rd field = RH, N registers, highest first [ISA "Push operation"].
void Unsp::push_regs(int rh, unsigned n, int rs) {
  if (n == 0 || rh - int(n) + 1 < 0) return undefined("PUSH register range");
  for (unsigned i = 0; i < n; ++i) {
    const uint16_t p = reg(rs);
    wr16(p, reg(rh - int(i)));
    set_reg(rs, uint16_t(p - 1));
  }
}

// POP RL..RH from [Rs]: Rd field = RL-1 [ISA "Pop operation"]. No flags (ISA 1.2/2.0).
void Unsp::pop_regs(int rd, unsigned n, int rs) {
  if (n == 0 || rd + int(n) > 7) return undefined("POP register range");
  for (unsigned i = 1; i <= n; ++i) {
    const uint16_t p = uint16_t(reg(rs) + 1);
    set_reg(rs, p);
    set_reg(rd + int(i), rd16(p));
  }
}

// CALL: push PC then SR, jump to 22-bit target [ISA "CALL function ..."].
void Unsp::call(uint32_t target) {
  push(r_[PC]);
  push(r_[SR]);
  set_pc22(target);
}

// MULS: MR = [Rd]*[Rs], N  (inner product) [ISA 1.2 "Inner product operation (MULS)"].
//   Encoding 111 Ss Rd Sd 1 N Rs; N = 0 means 16. Products are summed in a 36-bit
//   unit; FRACTION ON doubles each product; the 4 guard bits go to SB; S is set if the
//   final result overflowed. Sources [Rd], [Rs] are words in page 0.
// Resolved from the Furby firmware (the documents disagree or are silent):
//   * MR is assigned, not accumulated: the ISA example gives MR = X1*C1+...+XN*CN, while
//     the programmer's guide table (symbols lost in the PDF) reads "MR + [Rd][Rs] MR".
//     The firmware's subband filter (0x056367) runs MULS back to back, storing R4 each
//     time and never clearing MR, which is only correct with assignment.
//   * Rd and Rs both advance by N: the same loop rewinds Rd with "sub R1,#10" after each
//     MULS n=10 and walks Rs through its coefficient table in steps of 10.
// Not implemented (trap): FIR_MOV ON with N > 1 (the data move and final pointers are
// not fully specified), pointers crossing 0xFFFF (MDS carry, ISA 2.0), Rd/Rs = PC.
void Unsp::muls(int rd, int rs, bool sd, bool ss, unsigned n) {
  if (rd == PC || rs == PC) return undefined();
  if (n == 0) n = 16;
  if (!(fr_ & kFrFir) && n > 1) return unsupported("MULS with FIR_MOV on (data move not fully specified)");
  const uint16_t pd = reg(rd), ps = reg(rs);
  if (uint32_t(pd) + n > 0x10000 || uint32_t(ps) + n > 0x10000) return unsupported("MULS crossing a page (MDS)");
  int64_t sum = 0;
  for (unsigned i = 0; i < n; ++i) {
    const uint16_t x = rd16(uint16_t(pd + i)), c = rd16(uint16_t(ps + i));
    const int64_t a = sd ? int64_t(int16_t(x)) : int64_t(x);
    const int64_t b = ss ? int64_t(int16_t(c)) : int64_t(c);
    int64_t p = a * b;
    if (fr_ & kFrFra) p *= 2;
    sum += p;
  }
  const bool ovf = (sd || ss) ? (sum > INT32_MAX || sum < INT32_MIN) : (sum > int64_t(UINT32_MAX));
  const uint32_t u = uint32_t(sum);
  set_reg(R3, uint16_t(u));
  set_reg(R4, uint16_t(u >> 16));
  set_sb(unsigned((uint64_t(sum) >> 32) & 0xF));
  r_[SR] = ovf ? uint16_t(r_[SR] | kFlagS) : uint16_t(r_[SR] & ~kFlagS);
  set_reg(rd, uint16_t(pd + n));
  set_reg(rs, uint16_t(ps + n));
}

void Unsp::mul(int rd, int rs, bool sd, bool ss) {
  // MR = {R4,R3}; FRACTION ON shifts the product left by 1 [ISA "Multiplication"].
  const int64_t a = sd ? int64_t(int16_t(reg(rd))) : int64_t(reg(rd));
  const int64_t b = ss ? int64_t(int16_t(reg(rs))) : int64_t(reg(rs));
  int64_t p = a * b;
  if (fr_ & kFrFra) p *= 2;
  const uint32_t u = uint32_t(p);
  set_reg(R3, uint16_t(u));
  set_reg(R4, uint16_t(u >> 16));
}

// ---------------------------------------------------------------- interrupts

void Unsp::enter_interrupt(uint16_t vec_base, int irq) {
  push(r_[PC]);
  push(r_[SR]);
  // IRQ with IRQ_NEST on also saves FR and sets PRI to the IRQ number [GUIDE 1.8.4].
  if (irq >= 0 && (fr_ & kFrIne)) {
    push(fr_);
    fr_ = uint16_t((fr_ & ~0xF) | unsigned(irq));
  }
  r_[PC] = rd16(vector(vec_base));
  set_cs(0);
}

bool Unsp::check_interrupts() {
  // RESET > BREAK > FIQ > IRQ0..7. A request is taken only if it outranks
  // the routine currently being serviced [GUIDE 1.8.4].
  if (fiq_line_ && (fr_ & kFrFiq) && !in_fiq_ && !in_brk_) {
    sb_save();
    enter_interrupt(kVecFiq, -1);
    in_fiq_ = true;
    sb_load();
    return true;
  }
  if (!irq_lines_ || !(fr_ & kFrIrq) || in_fiq_ || in_brk_) return false;
  const unsigned pri = fr_ & 0xF;  // IRQn accepted only if n < PRI [ISA "Flag Register"]
  for (unsigned n = 0; n < 8; ++n) {
    if (!(irq_lines_ & (1u << n)) || n >= pri) continue;
    if (irq_depth_ > 0 && !(fr_ & kFrIne)) return false;
    sb_save();
    enter_interrupt(uint16_t(kVecIrq0 + n), int(n));
    ++irq_depth_;
    sb_load();
    return true;
  }
  return false;
}

void Unsp::reti() {
  // Highest-priority active routine is the one returning [ISA "RETI operation"].
  const bool irq_ctx = !in_brk_ && !in_fiq_ && irq_depth_ > 0;
  sb_save();
  if (irq_ctx && (fr_ & kFrIne)) apply_fr(pop());
  r_[SR] = pop();
  r_[PC] = pop();
  if (in_brk_)
    in_brk_ = false;
  else if (in_fiq_)
    in_fiq_ = false;
  else if (irq_depth_ > 0)
    --irq_depth_;
  sb_load();
}

// ---------------------------------------------------------------- execution

Unsp::Status Unsp::step() {
  if (trapped_) return Status::Trap;
  if (check_interrupts()) return Status::Ok;
  insn_addr_ = pc22();
  insn_op_ = fetch();
  if (isa_ == UnspIsa::V2_0 && insn_op_ == 0xFF80)
    exec_ext(fetch());  // 2.0 extension prefix [GUIDE Table 6.3 note (b)]
  else
    exec(insn_op_);
  if (trapped_) {
    // Leave PC pointing at the faulting instruction.
    set_pc22(insn_addr_);
    return Status::Trap;
  }
  ++insns_;
  return Status::Ok;
}

uint64_t Unsp::run_batch(uint64_t n, const bool* stop, uint64_t cycles, uint64_t* acc1, uint64_t* acc2) {
  uint64_t done = 0;
  while (done < n) {
    if (trapped_) break;
    if (!check_interrupts()) {
      insn_addr_ = pc22();
      insn_op_ = fetch();
      if (isa_ == UnspIsa::V2_0 && insn_op_ == 0xFF80)
        exec_ext(fetch());
      else
        exec(insn_op_);
      if (trapped_) {
        set_pc22(insn_addr_);
        break;
      }
      ++insns_;
    }
    ++done;
    *acc1 += cycles;
    *acc2 += cycles;
    if (*stop) break;
  }
  return done;
}

void Unsp::exec(uint16_t op) {
  const unsigned op0 = op >> 12;
  const int opA = (op >> 9) & 7;
  const unsigned op1 = (op >> 6) & 7;
  const unsigned opN = (op >> 3) & 7;
  const int opB = op & 7;

  // Branches occupy Rd = PC with the [BP+IM6]/IM6 mode bits (00D).
  if (op0 < 0xF && opA == PC && op1 < 2) return branch(op0, op1 & 1, op & 0x3F);
  if (op0 == 0xF) return exec_f(op);
  if (op0 == 0xE) return exec_e(op);

  if (op1 == 2) {  // multi-indirect: PUSH (1101) / POP (1001)
    if (op0 == kStore) return push_regs(opA, opN, opB);
    if (op0 == kLoad) {
      if (op == 0x9A98) return reti();  // RETI; RETF (0x9A90) is POP SR,PC from [SP]
      return pop_regs(opA, opN, opB);
    }
    return undefined();
  }

  switch (op1) {
    case 0:  // [BP+IM6]
      return alu_mem_operand(op0, opA, uint16_t(reg(BP) + (op & 0x3F)));
    case 1:  // IM6
      if (op0 == kStore) return undefined();
      return alu_to_reg(op0, opA, reg(opA), op & 0x3F);
    case 3:  // {D:}[Rs@]
      return indirect(op0, opA, opB, (op >> 5) & 1, (op >> 3) & 3);
    case 7:  // [A6]
      return alu_mem_operand(op0, opA, op & 0x3F);
    default: {  // 4, 5, 6: bit 8 = 1, SFT_OP = bits 7..5, n = bits 4..3
      const unsigned sft = (op >> 5) & 7;
      const unsigned n = (op >> 3) & 3;
      if (sft != 0) {
        if (op0 == kStore) return undefined();
        const uint16_t b = shift_operand(reg(opB), sft, n + 1);
        return alu_to_reg(op0, opA, reg(opA), b);
      }
      switch (n) {
        case 0:  // Rd op= Rs
          if (op0 == kStore) return undefined();
          return alu_to_reg(op0, opA, reg(opA), reg(opB));
        case 1: {  // Rd = Rs op IM16
          if (op0 == kStore) return undefined();
          const uint16_t imm = fetch();
          return alu_to_reg(op0, opA, reg(opB), imm);
        }
        case 2: {  // Rd = Rs op [A16]  (W=0; STORE not defined)
          const uint16_t a16 = fetch();
          if (op0 == kStore) return undefined();
          return alu_to_reg(op0, opA, reg(opB), rd16(a16));
        }
        case 3: {  // [A16] = Rs op Rd  (W=1; LOAD not defined)
          // Operand order: A = Rs field (bits 2..0) as in the W=0 form
          // ("[A16]: X is Rs" [GUIDE Table 2.4]); NEG negates the Rd field
          // ("[A16] = -Rd", operation ~b+1 [ISA table]).
          const uint16_t a16 = fetch();
          if (op0 == kStore) return wr16(a16, reg(opA));
          if (op0 == kLoad) return undefined();
          return alu_to_mem(op0, a16, reg(opB), reg(opA));
        }
      }
    }
  }
}

// Group 1110: bit operations, multi-cycle shift, MUL uu, MULS uu.
void Unsp::exec_e(uint16_t op) {
  const int rd = (op >> 9) & 7;
  const unsigned op1 = (op >> 6) & 7;
  const int rs = op & 7;
  const unsigned bop = (op >> 4) & 3;
  if (rd == PC) return undefined();  // Rd: R0-R6 only
  switch (op1) {
    case 0:
      if (op & 8) {
        if (((op >> 4) & 3) == 0) return mul(rd, rs, false, false);  // MUL uu
        return undefined();
      } else {
        uint16_t v = reg(rd);
        bitop(bop, &v, reg(rs) & 0xF);
        if (bop) set_reg(rd, v);
        return;
      }
    case 1: {
      uint16_t v = reg(rd);
      bitop(bop, &v, op & 0xF);
      if (bop) set_reg(rd, v);
      return;
    }
    case 2: case 3:  // MULS uu (Ss = 0, Sd = 0)
      return muls(rd, rs, false, false, (op >> 3) & 0xF);
    case 4: case 5:
      if (op & 8) return lsft(rd, (op >> 4) & 7, rs);
      [[fallthrough]];
    case 6: case 7: {
      const bool d = (op >> 6) & 1;
      const unsigned bit = (op1 >= 6) ? (op & 0xF) : (reg(rs) & 0xF);
      const uint32_t addr = d ? (uint32_t(ds()) << 16) | reg(rd) : reg(rd);
      uint16_t v = rd16(addr);
      bitop(bop, &v, bit);
      if (bop) wr16(addr, v);
      return;
    }
  }
}

// Group 1111: DS/FR access, MUL us/ss, CALL, GOTO, misc, BITOP [A16] (2.0).
void Unsp::exec_f(uint16_t op) {
  const int opA = (op >> 9) & 7;
  const unsigned op1 = (op >> 6) & 7;
  const int opB = op & 7;
  switch (op1) {
    case 0:
      if (opA == 7) return set_ds(op & 0x3F);                    // DS = IM6
      if ((op & 0x38) == 0x08) return mul(opA, opB, false, true);  // MUL us
      if ((op & 0x30) == 0x20) {                                  // DS access
        if (op & 8) return set_ds(reg(opB) & 0x3F);
        return set_reg(opB, uint16_t(ds()));
      }
      if ((op & 0x30) == 0x30) {  // FR access
        if (op & 8) return set_fr(reg(opB));
        return set_reg(opB, fr_);
      }
      return undefined();
    case 1:
      if (isa_ == UnspIsa::V2_0 && (opA & 1)) {  // BITOP {D:}[A16], offset
        const uint16_t a16 = fetch();
        const bool d = (opA >> 1) & 1;
        const uint32_t addr = d ? (uint32_t(ds()) << 16) | a16 : a16;
        uint16_t v = rd16(addr);
        const unsigned bop = (op >> 4) & 3;
        bitop(bop, &v, op & 0xF);
        if (bop) wr16(addr, v);
        return;
      } else {  // CALL A22
        const uint16_t lo = fetch();
        return call((uint32_t(op & 0x3F) << 16) | lo);
      }
    case 2:
      if (opA == 7) {  // GOTO A22
        const uint16_t lo = fetch();
        return set_pc22((uint32_t(op & 0x3F) << 16) | lo);
      }
      return muls(opA, opB, false, true, (op >> 3) & 0xF);  // MULS us (Ss = 1, Sd = 0)
    case 3:
      if (opA == 7) return set_pc22((uint32_t(reg(R4) & 0x3F) << 16) | reg(R3));  // GOTO MR
      return muls(opA, opB, false, true, (op >> 3) & 0xF);  // MULS us
    case 4:
      if ((op & 0x38) == 0x08) return mul(opA, opB, true, true);  // MUL ss
      return undefined();
    case 5:
      return exec_misc(op);
    default:  // op1 6, 7: MULS ss (Ss = 1, Sd = 1)
      return muls(opA, opB, true, true, (op >> 3) & 0xF);
  }
}

void Unsp::exec_misc(uint16_t op) {
  if ((op & 0x30) == 0x00) {  // operation-mode instructions, bits 3..0
    const unsigned v = op & 0xF;
    auto setf = [&](uint16_t bit, bool on) { apply_fr(uint16_t(on ? (fr_ | bit) : (fr_ & ~bit))); };
    if (v < 4) {  // INT FIQ/IRQ/OFF
      setf(kFrFiq, v & 2);
      setf(kFrIrq, v & 1);
    } else if ((v & 0xE) == 0x4) {
      setf(kFrFir, v & 1);  // FIR_MOV: FIR=0 means ON
    } else if ((v & 0xE) == 0x6) {
      setf(kFrFra, v & 1);
    } else if ((v & 0xE) == 0x8) {
      setf(kFrIrq, v & 1);
    } else if ((v & 0xE) == 0xA) {
      setf(kFrBnk, v & 1);
    } else if ((v & 0x1) == 0) {
      setf(kFrFiq, v & 2);  // 11F0
    } else {
      setf(kFrIne, v & 2);  // 11N1
    }
    return;
  }
  if (op & 0x20) {
    switch (op & 7) {
      case 0:  // BREAK
        enter_interrupt(kVecBreak, -1);
        in_brk_ = true;
        return;
      case 1:  // CALL MR
        return call((uint32_t(reg(R4) & 0x3F) << 16) | reg(R3));
      case 2: return unsupported("DIVS");
      case 3: return unsupported("DIVQ");
      case 4: {  // R2 = EXP R4: number of redundant sign bits
        const uint16_t v = reg(R4);
        const unsigned s = v >> 15;
        unsigned n = 0;
        for (int bit = 14; bit >= 0 && ((v >> bit) & 1) == s; --bit) ++n;
        return set_reg(R2, uint16_t(n));
      }
      case 5: return;  // NOP
    }
  }
  undefined();
}

// ISA 2.0 extended instructions: 0xFF80 followed by this word [GUIDE Table 6.3].
void Unsp::exec_ext(uint16_t e) {
  insn_op_ = e;
  const unsigned op = e >> 12;
  if (!(e & 0x80)) {
    const int ra = ((e >> 9) & 7) | (((e >> 8) & 1) << 3);
    const int rb = e & 0xF;
    switch ((e >> 4) & 7) {
      case 0:  // Ra = Ra op Rb
        if (op == kStore) return undefined();
        return alu_to_reg(op, ra, reg(ra), reg(rb));
      case 2: {
        // Extended PUSH/POP. The GUIDE table leaves W and the meaning of Rx as "x".
        // Interpretation (from the Furby firmware's ISR prologue/epilogue, which pairs
        // ext 0x8E20 with 0x0E20 around a CALL):
        //   W (bit 15) = 1 push, 0 pop; N = SIZE (0 = 8); Rb = pointer; registers wrap in R8..R15.
        //   push: R8+Rx, R8+Rx-1, ... (N registers, downwards)
        //   pop:  R8+Rx+1, R8+Rx+2, ... (N registers, upwards)
        // The pop rule is MAME's unsp_extended.cpp (secondary source), and the firmware
        // confirms it: the DAC refill at 0x08802B/0x08807B pairs "push" 0xA220 (Rx=1, N=2:
        // R9, R8) with "pop" 0x2E20 (Rx=7, N=2), which must restore R8, R9.
        if (e & 0x0100) return undefined();
        const unsigned rx = (e >> 9) & 7;
        const unsigned n = ((e >> 12) & 7) ? ((e >> 12) & 7) : 8;
        if (e & 0x8000) {
          for (unsigned i = 0; i < n; ++i) {
            const uint16_t ptr = reg(rb);
            wr16(ptr, reg(int(8 + ((rx - i) & 7))));
            set_reg(rb, uint16_t(ptr - 1));
          }
        } else {
          for (unsigned i = 0; i < n; ++i) {
            const uint16_t ptr = uint16_t(reg(rb) + 1);
            set_reg(rb, ptr);
            set_reg(int(8 + ((rx + 1 + i) & 7)), rd16(ptr));
          }
        }
        return;
      }
      case 4: {  // Ra = Rb op IMM16
        const uint16_t imm = fetch();
        if (op == kStore) return undefined();
        return alu_to_reg(op, ra, reg(rb), imm);
      }
      case 6: {  // Ra = Rb op [A16]
        const uint16_t a16 = fetch();
        if (op == kStore) return undefined();
        return alu_to_reg(op, ra, reg(rb), rd16(a16));
      }
      case 7: {  // [A16] = Rb op Ra (same operand order as the 1.x W=1 form)
        const uint16_t a16 = fetch();
        if (op == kStore) return wr16(a16, reg(ra));
        if (op == kLoad) return undefined();
        return alu_to_mem(op, a16, reg(rb), reg(ra));
      }
      default:
        return undefined();
    }
  }
  const int rx = 8 + ((e >> 9) & 7);
  const bool b8 = (e >> 8) & 1, b6 = (e >> 6) & 1;
  if (!b8 && !b6) return indirect(op, rx, 8 + (e & 7), (e >> 5) & 1, (e >> 3) & 3);  // DS_Indirect
  if (b8 && !b6) {                                                                   // IM6
    if (op == kStore) return undefined();
    return alu_to_reg(op, rx, reg(rx), e & 0x3F);
  }
  if (!b8 && b6) return alu_mem_operand(op, rx, uint16_t(reg(BP) + (e & 0x3F)));  // [BP+IM6]
  return alu_mem_operand(op, rx, e & 0x3F);                                        // [A6]
}

}  // namespace furby
