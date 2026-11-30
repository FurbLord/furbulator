#include "furby/fw_c.h"

#include <cctype>
#include <cstdio>
#include <sstream>

namespace furby::fwc {

namespace {
const char* const kC = ";;==== C source ====";
const char* const kGen = ";;==== built from the C source ====";
const char* const kEnd = ";;==== end of C ====";
std::string hex6(uint32_t a) {
  char b[16];
  std::snprintf(b, sizeof b, "0x%06X", a);
  return b;
}
}  // namespace

HookPlan plan_hook(const fw::Index& ix, uint32_t at) {
  HookPlan h;
  h.at = at;
  if (!ix.insns.count(at)) return h.why_not = "not a decoded instruction", h;
  const uint32_t own = ix.owner(at), end = own ? ix.function_end(own) : at + 8;
  uint32_t a = at;
  while (h.words < 2) {  // "goto L_xxxxxx" is 2 words
    auto it = ix.insns.find(a);
    if (it == ix.insns.end() || a >= end) return h.why_not = "the function ends before 2 words of instructions", h;
    const auto& ins = it->second;
    if (ins.flow != unsp::Insn::Next && ins.flow != unsp::Insn::Call)
      return h.why_not = "\"" + ins.text + "\" changes the flow (branch / jump / return): hook one instruction earlier or later", h;
    if (ins.text.find("PC") != std::string::npos) return h.why_not = "\"" + ins.text + "\" uses PC, so it can't run from elsewhere", h;
    if (a != at && ix.refs.count(a)) {
      char b[96];
      std::snprintf(b, sizeof b, "code elsewhere jumps to %06X, inside the 2 words a hook needs", a);
      return h.why_not = b, h;
    }
    h.moved.push_back(ins.text);
    h.words += ins.size;
    a += ins.size;
  }
  h.back = a;
  return h;
}

Section split(const std::string& script) {
  Section s;
  const size_t c = script.find(kC);
  if (c == std::string::npos) {
    s.assembly = script;
    return s;
  }
  s.assembly = script.substr(0, c);
  while (!s.assembly.empty() && s.assembly.back() == '\n') s.assembly.pop_back();
  if (!s.assembly.empty()) s.assembly += "\n";
  const size_t g = script.find(kGen, c);
  const size_t e = script.find(kEnd, c);
  std::istringstream in(script.substr(c, (g == std::string::npos ? script.size() : g) - c));
  std::string l;
  std::getline(in, l);  // the marker
  while (std::getline(in, l)) {
    if (l.rfind(";;c", 0) == 0) s.c_source += (l.size() > 4 ? l.substr(4) : std::string()) + "\n";
  }
  if (g != std::string::npos) {
    const size_t from = script.find('\n', g);
    const size_t to = e == std::string::npos ? script.size() : e;
    if (from != std::string::npos && from < to) s.generated = script.substr(from + 1, to - from - 1);
  }
  if (e != std::string::npos) {  // anything after the C section belongs to the assembly part
    const size_t after = script.find('\n', e);
    if (after != std::string::npos) s.assembly += script.substr(after + 1);
  }
  return s;
}

std::string join(const Section& s) {
  std::string out = s.assembly;
  bool any = false;
  for (char ch : s.c_source) any |= !std::isspace(static_cast<unsigned char>(ch));
  if (!any) return out;
  if (!out.empty() && out.back() != '\n') out += "\n";
  out += std::string(kC) + "\n";
  std::istringstream in(s.c_source);
  std::string l;
  while (std::getline(in, l)) out += ";;c " + l + "\n";
  out += std::string(kGen) + "\n" + s.generated;
  if (!s.generated.empty() && s.generated.back() != '\n') out += "\n";
  out += std::string(kEnd) + "\n";
  return out;
}

Built build(const std::string& c_source, const std::map<uint32_t, std::string>& labels, const fw::Index& ix) {
  Built b;
  fcc::Env env;
  for (const auto& [a, n] : labels) env.labels[n] = a;
  b.unit = fcc::compile(c_source, env);
  if (!b.unit.ok()) {
    b.errors = b.unit.errors;
    return b;
  }
  b.ram_used = b.unit.ram_used;
  std::string g = ".cave\n" + b.unit.asm_text;
  for (const auto& f : b.unit.functions) {
    if (f.replaces) {
      const uint32_t a = f.replace_addr;
      if (!ix.funcs.count(a) || !ix.insns.count(a)) {
        b.errors.push_back("line " + std::to_string(f.line) + ": " + f.name + ": no firmware function starts at " + hex6(a));
        continue;
      }
      const auto& first = ix.insns.at(a);
      if (first.size < 2) {  // the goto's second word lands on the next instruction: nothing may jump there
        if (ix.refs.count(a + 1) || ix.funcs.count(a + 1)) {
          b.errors.push_back("line " + std::to_string(f.line) + ": " + f.name + ": code jumps to " + hex6(a + 1) +
                             ", where the replacement's goto needs its second word");
          continue;
        }
      }
      g += "; " + f.name + " replaced by C\n.org " + hex6(a) + "\ngoto " + f.label + "\n";
      b.notes.push_back(f.name + " replaces the firmware function at " + hex6(a));
    }
    if (f.hook) {
      const HookPlan h = plan_hook(ix, f.hook_addr);
      if (!h.why_not.empty()) {
        b.errors.push_back("line " + std::to_string(f.line) + ": __hook(" + hex6(f.hook_addr) + "): " + h.why_not);
        continue;
      }
      char nm[32];
      std::snprintf(nm, sizeof nm, "hkc_%06X", f.hook_addr);
      g += "; C hook at " + hex6(f.hook_addr) + " -> " + f.name + "\n.org " + hex6(f.hook_addr) + "\ngoto " + nm + "\n";
      for (unsigned k = 2; k < h.words; ++k) g += "nop\n";
      g += ".cave\n" + std::string(nm) + ":\npush R1-SR to [SP]\nadd R1 = SP, #0x0001\npush R1-R1 to [SP]\ncall " + f.label +
           "\nadd SP, #1\npop R1-SR from [SP]\n";
      for (const auto& m : h.moved) g += m + "\n";
      char back[32];
      std::snprintf(back, sizeof back, "goto L_%06X\n", h.back);
      g += back;
      b.notes.push_back(f.name + " runs at " + hex6(f.hook_addr));
    }
  }
  for (const auto& [n, a] : b.unit.globals) b.notes.push_back(n + " is RAM word " + hex6(a));
  b.generated = g;
  return b;
}

}  // namespace furby::fwc
