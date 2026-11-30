// fcc: a C compiler for the Furby Connect's unSP CPU (the ROM Creator's "C mods").
//
// Language: C with 16-bit words. Types u16 / s16 (also unsigned, int, short, char: all one 16-bit word),
// u32 / s32 (long: two words, low first), void, pointers (16-bit, internal RAM / I/O) and one-dimensional
// arrays; const globals with initializers live in code space (read-only tables, indexed directly).
// Statements: if/else, while, do, for, switch, break, continue, return, goto/labels, blocks, asm("...").
// Expressions: all integer operators (* / % via the multiplier and runtime routines), casts, pointers,
// ?:, && ||, compound assignment, ++/--. No floats, structs or function pointers.
//
// Names the firmware already has: g_XXXX (RAM word at 0xXXXX), io_XXXX and the GPL register names
// (I/O words), F_XXXXXX (firmware functions, called with any arguments) and the editor's labels.
// Intrinsics: far_read(u32 addr), far_write(u32 addr, u16 v) (any 22-bit word address, via DS),
// far_addr(const_table) (u32: where the table is, e.g. for video registers or DMA).
// Functions named asm_* are assembly routines in the same patch script (label asm_<name>, same
// calling convention); declare them with a prototype, e.g. void asm_fill(u16 a, u16 n);
//
// Calling convention = the firmware's own compiler (so firmware and C call each other):
//   caller pushes arguments (last first: argument 0 ends at [SP+1]), call, then add SP, #n
//   callee: push BP; sub SP, #locals; BP = SP + 1; locals [BP+0..], arguments [BP+locals+3+i]
//   result in R1 (u32: R1 low, R2 high); R1-R4 are not preserved; return by pop BP-PC from [SP].
//
// Output: assembly text in the patch-script syntax (furby/unsp_dis.h), labels c_<name>, meant for the
// free code area (.cave). RAM globals are placed from Env::ram_lo upward (they start as whatever is in
// RAM: 0 in the measured free area).
#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace furby::fcc {

struct Env {
  std::map<std::string, uint32_t> labels;    // firmware names usable as call targets (editor labels)
  std::map<std::string, uint32_t> io_names;  // extra I/O register names (P_xxx) -> address
  uint32_t ram_lo = 0x6780, ram_hi = 0x6800; // RAM for C globals
};

struct Function {
  std::string name, label;  // C name, assembly label (c_<name>)
  int params = 0;           // argument words
  int line = 0;
  bool replaces = false;    // named F_XXXXXX or after a firmware label: replaces that firmware function
  uint32_t replace_addr = 0;
  bool hook = false;        // __hook(ADDR): called from a hook at ADDR with a pointer to the saved registers
  uint32_t hook_addr = 0;
};

struct Unit {
  std::string asm_text;                       // all functions, runtime routines and constant data
  std::vector<std::string> errors;            // "line N: message"
  std::vector<Function> functions;
  std::map<std::string, uint32_t> globals;    // RAM globals -> address
  uint32_t ram_used = 0;
  bool ok() const { return errors.empty(); }
};

Unit compile(const std::string& source, const Env& env);

}  // namespace furby::fcc
