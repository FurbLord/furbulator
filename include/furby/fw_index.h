// Firmware code index for the ROM Creator's firmware editor: a C++ port of analyze() in
// tools/unsp_disasm.py (recursive descent over GameCode from its seeds), run on the firmware as built
// (stock code + guard + script), so edits show up at once.
//
// Seeds, as in the Python original: the entry (base + 0x20); the interrupt handlers (here from the
// block of far gotos the boot code copies to the SRAM vector slots, e.g. 0x05008E in the stock image,
// instead of an SRAM dump); far-pointer tables in data (>= 3 {lo, page} pairs pointing at
// "push ... to [SP]"); the known jump tables; the compiler prologue (DA88 0B08 0001).
#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include "furby/unsp_dis.h"

namespace furby::fw {

struct Index {
  uint32_t base = 0, entry = 0;
  std::map<uint32_t, unsp::Insn> insns;            // every reachable instruction
  std::map<uint32_t, std::string> funcs;           // function entry -> why (entry, isr, call, prologue, table ...)
  std::map<uint32_t, std::vector<uint32_t>> refs;  // flow target -> instructions that branch / call / jump there
  std::map<uint32_t, std::vector<uint32_t>> calls; // function -> functions it calls

  // jump_tables: {address, count} of {lo, SR} pairs whose targets need not look like functions.
  void build(const std::vector<uint16_t>& code, uint32_t base, const std::vector<std::pair<uint32_t, unsigned>>& jump_tables);
  uint32_t owner(uint32_t addr) const;             // the function an address belongs to (nearest entry below), or 0
  uint32_t function_end(uint32_t entry) const;     // first address after the function's last instruction
  // Text strings: runs of >= min_len printable ASCII words ending in a 0 word (the firmware stores one
  // character per 16-bit word).
  std::vector<std::pair<uint32_t, std::string>> strings(const std::vector<uint16_t>& code, unsigned min_len = 4) const;
};

// The stock firmware's dispatch tables (the published listing was made with them; see listing.asm).
std::vector<std::pair<uint32_t, unsigned>> stock_jump_tables();

}  // namespace furby::fw
