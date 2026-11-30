// Firmware mods in C: build the ROM Creator's C source (compiled by fcc) into patch-script text.
//
// The C source lives inside the patch script (RomImage::script) so it travels with every save, restore
// point and patch:
//   <assembly part>
//   ;;==== C source ====
//   ;;c <one line of C per line>
//   ;;==== built from the C source ====
//   <generated assembly>
//   ;;==== end of C ====
// What a C unit does to the firmware:
//   - every function goes in the free code area (.cave);
//   - a function named F_XXXXXX (or after an editor label) replaces that firmware function: its entry
//     becomes "goto c_<name>", so every caller gets the C version;
//   - __hook(ADDR) void name(u16* regs): at ADDR the firmware jumps to a stub that saves R1-R4, BP and SR,
//     calls name with a pointer to them (regs[0..5] = R1 R2 R3 R4 BP SR; changes are kept), restores
//     them, runs the instructions the jump displaced and returns to the next instruction.
#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include "furby/fcc.h"
#include "furby/fw_index.h"

namespace furby::fwc {

struct HookPlan {
  uint32_t at = 0, back = 0;
  unsigned words = 0;
  std::vector<std::string> moved;  // instructions displaced by the 2-word goto
  std::string why_not;             // empty = hookable
};
// Where a 2-word goto can go: whole instructions, no branch / jump / return / PC use among them, and
// nothing elsewhere jumping into the middle.
HookPlan plan_hook(const fw::Index& ix, uint32_t at);

struct Section {
  std::string assembly, c_source, generated;
};
Section split(const std::string& script);
std::string join(const Section& s);

struct Built {
  std::string generated;            // assembly for the script's C section
  std::vector<std::string> errors;  // "line N: ..." (C) or "...": (placement)
  std::vector<std::string> notes;   // what it does: replaces / hooks / globals
  uint32_t ram_used = 0;
  fcc::Unit unit;
};
Built build(const std::string& c_source, const std::map<uint32_t, std::string>& labels, const fw::Index& ix);

}  // namespace furby::fwc
