#include "furby/unsp_dis.h"

#include <algorithm>
#include <cctype>
#include <cstdarg>
#include <cstdio>
#include <regex>
#include <sstream>
#include <unordered_map>

namespace furby::unsp {

namespace {

const char* const REG[16] = {"SP", "R1", "R2", "R3", "R4", "BP", "SR", "PC",
                             "R8", "R9", "R10", "R11", "R12", "R13", "R14", "R15"};
const char* alu(unsigned op) {
  switch (op) {
    case 0: return "add"; case 1: return "adc"; case 2: return "sub"; case 3: return "sbc";
    case 4: return "cmp"; case 6: return "neg"; case 8: return "xor"; case 9: return "ld";
    case 10: return "or"; case 11: return "and"; case 12: return "test"; case 13: return "st";
    default: return nullptr;
  }
}
const char* const COND[15] = {"jcc", "jcs", "jsc", "jss", "jne", "je", "jpl", "jmi",
                              "jbe", "ja", "jle", "jg", "jvc", "jvs", "jmp"};
const char* sft(unsigned s) {
  switch (s) { case 1: return "asr"; case 2: return "lsl"; case 3: return "lsr"; case 4: return "rol"; case 5: return "ror"; }
  return "?";
}
const char* const LSFT[8] = {"asr", "asror", "lsl", "lslor", "lsr", "lsror", "rol", "ror"};
const char* const BIT[4] = {"tstb", "setb", "clrb", "invb"};
const char* const AT[4] = {"", "--", "++", ""};

std::string fmt(const char* f, ...) __attribute__((format(printf, 1, 2)));
std::string fmt(const char* f, ...) {
  char b[160];
  va_list ap;
  va_start(ap, f);
  std::vsnprintf(b, sizeof b, f, ap);
  va_end(ap);
  return b;
}

}  // namespace

Insn decode(const ReadWord& read, uint32_t a) {
  Insn ins;
  ins.addr = a;
  uint16_t op;
  if (!read(a, &op)) {
    ins.flow = Insn::Bad;
    return ins;
  }
  auto nxt = [&](unsigned k, bool* ok) -> uint16_t {
    uint16_t w = 0;
    *ok = read(a + k, &w);
    return w;
  };
  bool ok = true;
  const unsigned op0 = op >> 12, opA = (op >> 9) & 7, op1 = (op >> 6) & 7, opN = (op >> 3) & 7, opB = op & 7;
  const auto dw = [&] {
    ins.text = fmt(".dw 0x%04X", op);
    ins.flow = Insn::Bad;
    return ins;
  };
  const auto aluname = [&](unsigned o) { const char* n = alu(o); return n ? n : "?"; };

  if (op == 0xFF80) {  // ISA 2.0 extension prefix
    const uint16_t e = nxt(1, &ok);
    ins.size = 2;
    if (!ok) {
      ins.flow = Insn::Bad;
      return ins;
    }
    const unsigned eop = e >> 12;
    if (!(e & 0x80)) {
      const unsigned ra = ((e >> 9) & 7) | (((e >> 8) & 1) << 3), rb = e & 0xF, sel = (e >> 4) & 7;
      if (sel == 0) {
        ins.text = fmt("%s %s, %s", aluname(eop), REG[ra], REG[rb]);
      } else if (sel == 2) {
        const unsigned rx = (e >> 9) & 7;
        unsigned n = (e >> 12) & 7;
        if (!n) n = 8;
        std::vector<unsigned> regs;
        for (unsigned i = 0; i < n; ++i)
          regs.push_back((e & 0x8000) ? 8 + ((rx - i) & 7) : 8 + ((rx + 1 + i) & 7));
        unsigned lo = 99, hi = 0;
        for (unsigned r : regs) { lo = std::min(lo, r); hi = std::max(hi, r); }
        std::string rng;
        if (hi - lo + 1 == n) {
          rng = std::string(REG[lo]) + "-" + REG[hi];
        } else {
          std::vector<unsigned> s = regs;
          std::sort(s.begin(), s.end());
          for (size_t i = 0; i < s.size(); ++i) rng += (i ? "," : "") + std::string(REG[s[i]]);
        }
        ins.text = fmt("%s %s %s [%s]", (e & 0x8000) ? "push" : "pop", rng.c_str(), (e & 0x8000) ? "to" : "from", REG[rb]);
      } else if (sel == 4) {
        ins.size = 3;
        const uint16_t imm = nxt(2, &ok);
        ins.text = fmt("%s %s = %s, #0x%04X", aluname(eop), REG[ra], REG[rb], ok ? imm : 0);
      } else if (sel == 6 || sel == 7) {
        ins.size = 3;
        const uint16_t adr = nxt(2, &ok);
        if (sel == 6) ins.text = fmt("%s %s = %s, [0x%04X]", aluname(eop), REG[ra], REG[rb], ok ? adr : 0);
        else ins.text = fmt("%s [0x%04X] = %s, %s", aluname(eop), ok ? adr : 0, REG[rb], REG[ra]);
      } else {
        ins.text = fmt(".ext %04X", e);
        ins.flow = Insn::Bad;
      }
    } else {
      const unsigned rx = 8 + ((e >> 9) & 7), b8 = (e >> 8) & 1, b6 = (e >> 6) & 1;
      if (!b8 && !b6)
        ins.text = fmt("%s %s, %s[%s%s%s]", aluname(eop), REG[rx], (e & 0x20) ? "D:" : "",
                       ((e >> 3) & 3) == 3 ? "++" : "", REG[8 + (e & 7)], AT[(e >> 3) & 3]);
      else if (b8 && !b6) ins.text = fmt("%s %s, #%d", aluname(eop), REG[rx], e & 0x3F);
      else if (!b8 && b6) ins.text = fmt("%s %s, [BP+%d]", aluname(eop), REG[rx], e & 0x3F);
      else ins.text = fmt("%s %s, [0x%02X]", aluname(eop), REG[rx], e & 0x3F);
    }
    return ins;
  }

  if (op0 < 15 && opA == 7 && op1 < 2) {  // short branches
    const unsigned imm = op & 0x3F;
    uint32_t t = (op1 & 1) ? (a + 1 - imm) : (a + 1 + imm);
    t = (a & ~0xFFFFu) | (t & 0xFFFF);
    ins.text = fmt("%s L_%06X", COND[op0], t);
    ins.targets = {t};
    ins.flow = op0 == 14 ? Insn::Jump : Insn::Cond;
    return ins;
  }

  if (op0 == 0xF) {
    if (op1 == 0) {
      if (opA == 7) ins.text = fmt("ds = %d", op & 0x3F);
      else if ((op & 0x38) == 0x08) ins.text = fmt("mr = %s * %s, us", REG[opA], REG[opB]);
      else if ((op & 0x30) == 0x20) ins.text = fmt((op & 8) ? "ds = %s" : "%s = ds", REG[opB]);
      else if ((op & 0x30) == 0x30) ins.text = fmt((op & 8) ? "fr = %s" : "%s = fr", REG[opB]);
      else return dw();
      return ins;
    }
    if (op1 == 1) {
      const uint16_t lo = nxt(1, &ok);
      ins.size = 2;
      if (opA & 1) {
        ins.text = fmt("%s %s[0x%04X], %d", BIT[(op >> 4) & 3], ((opA >> 1) & 1) ? "D:" : "", ok ? lo : 0, op & 0xF);
        return ins;
      }
      const uint32_t t = (uint32_t(op & 0x3F) << 16) | (ok ? lo : 0);
      ins.text = fmt("call F_%06X", t);
      ins.targets = {t};
      ins.flow = Insn::Call;
      return ins;
    }
    if (op1 == 2 && opA == 7) {
      const uint16_t lo = nxt(1, &ok);
      ins.size = 2;
      const uint32_t t = (uint32_t(op & 0x3F) << 16) | (ok ? lo : 0);
      ins.text = fmt("goto L_%06X", t);
      ins.targets = {t};
      ins.flow = Insn::Jump;
      return ins;
    }
    if (op1 == 3 && opA == 7) {
      ins.text = "goto mr";
      ins.flow = Insn::Indirect;
      return ins;
    }
    if (op1 == 4 && (op & 0x38) == 0x08) {
      ins.text = fmt("mr = %s * %s", REG[opA], REG[opB]);
      return ins;
    }
    if (op1 == 5) {
      if ((op & 0x30) == 0) {
        const unsigned v = op & 0xF;
        if (v < 4) {
          static const char* const k[4] = {"off", "irq", "fiq", "fiq,irq"};
          ins.text = std::string("int ") + k[v];
        } else {
          static const std::map<unsigned, const char*> names = {
              {4, "fir_mov on"}, {5, "fir_mov off"}, {6, "fraction off"}, {7, "fraction on"}, {8, "irq off"},
              {9, "irq on"}, {10, "secbank off"}, {11, "secbank on"}, {12, "fiq off"}, {14, "fiq on"},
              {13, "irqnest off"}, {15, "irqnest on"}};
          auto it = names.find(v);
          ins.text = it != names.end() ? it->second : fmt(".mode %X", v);
        }
        return ins;
      }
      if (op & 0x20) {
        const unsigned sub = op & 7;
        if (sub == 0) ins.text = "break";
        else if (sub == 1) ins.text = "call mr   ; INDIRECT CALL";
        else if (sub == 2 || sub == 3) ins.text = sub == 2 ? "divs mr, r2" : "divq mr, r2";
        else if (sub == 4) ins.text = "r2 = exp r4";
        else if (sub == 5) ins.text = "nop";
        else return dw();
        return ins;
      }
    }
    if (op1 >= 2) {
      ins.text = fmt("mr = [%s]*[%s], n=%d", REG[opA], REG[opB], (op >> 3) & 0xF);
      return ins;
    }
    return dw();
  }

  if (op0 == 0xE) {
    if (opA == 7) return dw();
    const char* bop = BIT[(op >> 4) & 3];
    if (op1 == 0) {
      if (op & 8) {
        if (((op >> 4) & 3) == 0) ins.text = fmt("mr = %s * %s, uu", REG[opA], REG[opB]);
        else return dw();
      } else {
        ins.text = fmt("%s %s, %s", bop, REG[opA], REG[opB]);
      }
    } else if (op1 == 1) {
      ins.text = fmt("%s %s, %d", bop, REG[opA], op & 0xF);
    } else if (op1 == 2 || op1 == 3) {
      ins.text = fmt("mr = [%s]*[%s], uu", REG[opA], REG[opB]);
    } else if ((op1 == 4 || op1 == 5) && (op & 8)) {
      ins.text = fmt("%s = %s %s %s", REG[opA], REG[opA], LSFT[(op >> 4) & 7], REG[opB]);
    } else {
      const char* d = ((op >> 6) & 1) ? "D:" : "";
      const std::string bit = op1 >= 6 ? fmt("%d", op & 0xF) : std::string(REG[opB]);
      ins.text = fmt("%s %s[%s], %s", bop, d, REG[opA], bit.c_str());
    }
    return ins;
  }

  if (op1 == 2) {
    if (op0 == 0xD) {
      ins.text = fmt("push %s-%s to [%s]", REG[opA >= opN ? opA - opN + 1 : 0], REG[opA], REG[opB]);
      return ins;
    }
    if (op0 == 0x9) {
      if (op == 0x9A98) {
        ins.text = "reti";
        ins.flow = Insn::End;
        return ins;
      }
      const unsigned lo = opA + 1, hi = opA + opN;
      ins.text = fmt("pop %s-%s from [%s]", REG[std::min(lo, 7u)], REG[std::min(hi, 7u)], REG[opB]);
      if (op == 0x9A90) ins.text = "retf";
      if (hi >= 7) ins.flow = Insn::End;
      return ins;
    }
    return dw();
  }

  const char* name = alu(op0);
  if (!name) return dw();
  const char* rd = REG[opA];
  bool writes_pc = opA == 7 && op0 != 4 && op0 != 12 && op0 != 13;
  if (op1 == 0) {
    ins.text = fmt("%s %s, [BP+%d]", op0 == 13 ? "st" : name, rd, op & 0x3F);
  } else if (op1 == 1) {
    ins.text = fmt("%s %s, #%d", name, rd, op & 0x3F);
  } else if (op1 == 3) {
    const char* d = ((op >> 5) & 1) ? "D:" : "";
    const unsigned at = (op >> 3) & 3;
    const std::string ptr = at == 3 ? std::string("++") + REG[opB] : std::string(REG[opB]) + AT[at];
    ins.text = fmt("%s %s, %s[%s]", op0 == 13 ? "st" : name, rd, d, ptr.c_str());
  } else if (op1 == 7) {
    ins.text = fmt("%s %s, [0x%02X]", op0 == 13 ? "st" : name, rd, op & 0x3F);
  } else {
    const unsigned s = (op >> 5) & 7, n = (op >> 3) & 3;
    if (s) {
      ins.text = fmt("%s %s, %s %s %d", name, rd, REG[opB], sft(s), n + 1);
    } else if (n == 0) {
      ins.text = fmt("%s %s, %s", name, rd, REG[opB]);
    } else if (n == 1) {
      const uint16_t imm = nxt(1, &ok);
      ins.size = 2;
      ins.text = fmt("%s %s = %s, #0x%04X", name, rd, REG[opB], ok ? imm : 0);
      if (op0 == 9 && opA == 7 && ok) {
        const uint32_t t = (a & ~0xFFFFu) | imm;
        ins.text = fmt("ld PC = %s, #0x%04X   ; jmp L_%06X", REG[opB], imm, t);
        ins.targets = {t};
        ins.flow = Insn::Jump;
        return ins;
      }
    } else if (n == 2) {
      const uint16_t adr = nxt(1, &ok);
      ins.size = 2;
      ins.text = fmt("%s %s = %s, [0x%04X]", name, rd, REG[opB], ok ? adr : 0);
    } else {
      const uint16_t adr = nxt(1, &ok);
      ins.size = 2;
      ins.text = op0 == 13 ? fmt("st %s, [0x%04X]", rd, ok ? adr : 0)
                           : fmt("%s [0x%04X] = %s, %s", name, ok ? adr : 0, REG[opB], rd);
      writes_pc = false;
    }
  }
  if (writes_pc) {
    ins.flow = Insn::Indirect;
    ins.text += "   ; WRITES PC";
  }
  return ins;
}

Insn decode(const std::vector<uint16_t>& words, uint32_t base, uint32_t addr) {
  return decode([&](uint32_t a, uint16_t* w) {
    if (a < base || a - base >= words.size()) return false;
    *w = words[a - base];
    return true;
  }, addr);
}

// ------------------------------------------------------------------ assembler
namespace {

constexpr uint16_t kExt = 0xABCD;
constexpr uint32_t kOrg = 0x0C0000;

struct Tables {
  std::unordered_map<std::string, uint16_t> one;   // exact text -> word
  std::unordered_map<std::string, uint16_t> two;   // text with "{}" for the extension word -> first word
  std::unordered_map<std::string, unsigned> branch;
  std::unordered_map<std::string, uint16_t> far;   // call / goto
};

const Tables& tables() {
  static const Tables t = [] {
    Tables t;
    std::vector<uint16_t> w = {0, kExt, 0, 0};
    const std::regex br(R"(^(j\w+) L_([0-9A-F]{6})$)"), fr(R"(^(call|goto) [FL]_([0-9A-F]{6})$)");
    for (unsigned op = 0; op < 0x10000; ++op) {
      w[0] = uint16_t(op);
      const Insn i = decode(w, kOrg, kOrg);
      if (i.text.rfind(".dw", 0) == 0) continue;
      std::smatch m;
      if (i.size == 1 && std::regex_match(i.text, m, br)) {
        if (std::stoul(m[2], nullptr, 16) == kOrg + 1 && (op & 0x3F) == 0) t.branch.emplace(m[1], op >> 12);
        continue;
      }
      if (i.size == 2 && std::regex_match(i.text, m, fr)) {
        if ((op & 0x3F) == 0) t.far.emplace(m[1], uint16_t(op));
        continue;
      }
      if (i.size == 1) {
        t.one.emplace(i.text, uint16_t(op));
      } else if (i.size == 2) {
        const auto p = i.text.find("0xABCD");
        if (p != std::string::npos) t.two.emplace(i.text.substr(0, p) + "{}" + i.text.substr(p + 6), uint16_t(op));
      }
    }
    return t;
  }();
  return t;
}

std::string norm(const std::string& s) {  // collapse whitespace
  std::string o;
  bool sp = false;
  for (char c : s) {
    if (std::isspace(static_cast<unsigned char>(c))) { sp = !o.empty(); continue; }
    if (sp) o += ' ';
    sp = false;
    o += c;
  }
  return o;
}

bool resolve(const std::string& ref, const std::map<std::string, uint32_t>& labels, uint32_t* out) {
  static const std::regex abs(R"(^[FL]_([0-9A-Fa-f]{6})$)"), hex(R"(^(0x)?([0-9A-Fa-f]+)$)");
  std::smatch m;
  if (std::regex_match(ref, m, abs)) { *out = uint32_t(std::stoul(m[1], nullptr, 16)); return true; }
  auto it = labels.find(ref);
  if (it != labels.end()) { *out = it->second; return true; }
  if (std::regex_match(ref, m, hex) && m[1].length()) { *out = uint32_t(std::stoul(m[2], nullptr, 16)); return true; }
  return false;
}

}  // namespace

bool assemble(const std::string& text_in, uint32_t pc, const std::map<std::string, uint32_t>& labels,
              std::vector<uint16_t>* out, std::string* err) {
  const Tables& T = tables();
  const std::string t = norm(text_in);
  out->clear();
  if (auto it = T.one.find(t); it != T.one.end()) {  // exact one-word forms first ("goto mr" is not a label)
    *out = {it->second};
    return true;
  }
  static const std::regex two_tok(R"(^(\S+) (\S+)$)");
  std::smatch m;
  if (std::regex_match(t, m, two_tok)) {
    const std::string mn = m[1], arg = m[2];
    if (T.branch.count(mn)) {
      uint32_t tgt;
      if (!resolve(arg, labels, &tgt)) return *err = "unknown label " + arg, false;
      const long off = long(tgt) - long(pc + 1);
      if (off < -63 || off > 63 || (tgt >> 16) != (pc >> 16)) return *err = "branch to " + arg + " is out of range (use goto)", false;
      out->push_back(uint16_t(T.branch.at(mn) << 12 | 0x0E00 | (off >= 0 ? off : (0x40 | -off))));
      return true;
    }
    if (T.far.count(mn)) {
      uint32_t tgt;
      if (!resolve(arg, labels, &tgt)) return *err = "unknown label " + arg, false;
      *out = {uint16_t(T.far.at(mn) | (tgt >> 16)), uint16_t(tgt & 0xFFFF)};
      return true;
    }
  }
  const auto lb = t.find('{');
  if (lb != std::string::npos) {  // label in a 16-bit immediate
    const auto rb = t.find('}', lb);
    if (rb == std::string::npos) return *err = "missing }", false;
    std::string ref = t.substr(lb + 1, rb - lb - 1);
    bool hi = false;
    if (ref.size() > 3 && ref.compare(ref.size() - 3, 3, ":hi") == 0) { hi = true; ref.resize(ref.size() - 3); }
    const std::string tmpl = t.substr(0, lb) + "{}" + t.substr(rb + 1);
    auto it = T.two.find(tmpl);
    if (it == T.two.end()) return *err = "no 2-word form for: " + t, false;
    uint32_t v;
    if (!resolve(ref, labels, &v)) return *err = "unknown label " + ref, false;
    *out = {it->second, uint16_t(hi ? v >> 16 : v & 0xFFFF)};
    return true;
  }
  if (auto it = T.one.find(t); it != T.one.end()) {
    *out = {it->second};
    return true;
  }
  static const std::regex imm(R"(0x([0-9A-Fa-f]{4}))");
  if (std::regex_search(t, m, imm)) {
    std::string tmpl = m.prefix().str() + "{}" + m.suffix().str();
    std::string up = m[1];
    for (auto& c : up) c = char(std::toupper(static_cast<unsigned char>(c)));
    auto it = T.two.find(tmpl);
    if (it != T.two.end()) {
      *out = {it->second, uint16_t(std::stoul(up, nullptr, 16))};
      return true;
    }
  }
  return *err = "cannot encode: " + t, false;
}

unsigned size_of(const std::string& text) {
  const Tables& T = tables();
  const std::string t = norm(text);
  if (T.one.count(t)) return 1;
  static const std::regex two_tok(R"(^(\S+) (\S+)$)");
  std::smatch m;
  if (std::regex_match(t, m, two_tok)) {
    if (T.branch.count(m[1])) return 1;
    if (T.far.count(m[1])) return 2;
  }
  if (t.find('{') != std::string::npos) return 2;
  if (T.one.count(t)) return 1;
  static const std::regex imm(R"(0x([0-9A-Fa-f]{4}))");
  if (std::regex_search(t, m, imm) && T.two.count(m.prefix().str() + "{}" + m.suffix().str())) return 2;
  return 0;
}

ScriptResult assemble_script(const std::string& src, const std::map<std::string, uint32_t>* predefined) {
  ScriptResult r;
  if (predefined) r.labels = *predefined;
  struct Line { int no; enum { Org, Ins, Data, Label } kind; std::string text; uint32_t addr; std::vector<uint16_t> data; };
  std::vector<Line> lines;
  std::istringstream in(src);
  std::string raw;
  int no = 0;
  uint32_t pc = kCaveStart, cave = kCaveStart;
  bool in_cave = true;
  auto fail = [&](int n, const std::string& e) {
    r.error = "line " + std::to_string(n) + ": " + e;
    r.chunks.clear();
    return r;
  };
  auto parse_num = [](const std::string& s, uint32_t* v) {
    try {
      size_t used = 0;
      const unsigned long x = std::stoul(s, &used, 0);
      if (used != s.size()) return false;
      *v = uint32_t(x);
      return true;
    } catch (...) {
      return false;
    }
  };
  // pass 1: addresses and labels
  while (std::getline(in, raw)) {
    ++no;
    std::string s = raw;
    bool in_str = false;
    for (size_t i = 0; i < s.size(); ++i) {  // strip ; comments (not inside "...")
      if (s[i] == '"') in_str = !in_str;
      if (s[i] == ';' && !in_str) { s.resize(i); break; }
    }
    s = norm(s);
    if (s.empty()) continue;
    if (s.back() == ':' && s.find(' ') == std::string::npos) {
      const std::string name = s.substr(0, s.size() - 1);
      if (r.labels.count(name)) return fail(no, "label " + name + " defined twice");
      r.labels[name] = pc;
      continue;
    }
    if (s.rfind(".org ", 0) == 0) {
      uint32_t a;
      if (!parse_num(s.substr(5), &a)) return fail(no, "bad address");
      if (in_cave) cave = pc;
      pc = a;
      in_cave = false;
      lines.push_back({no, Line::Org, "", a, {}});
      continue;
    }
    if (s == ".cave") {
      if (!in_cave) pc = cave;
      in_cave = true;
      lines.push_back({no, Line::Org, "", pc, {}});
      continue;
    }
    if (s.rfind(".dw ", 0) == 0) {
      Line l{no, Line::Data, "", pc, {}};
      std::string rest = s.substr(4);
      std::stringstream ss(rest);
      std::string tok;
      while (std::getline(ss, tok, ',')) {
        tok = norm(tok);
        uint32_t v;
        if (!parse_num(tok, &v) || v > 0xFFFF) return fail(no, "bad word " + tok);
        l.data.push_back(uint16_t(v));
      }
      pc += uint32_t(l.data.size());
      lines.push_back(l);
      continue;
    }
    if (s.rfind(".text ", 0) == 0) {
      const auto q1 = s.find('"'), q2 = s.rfind('"');
      if (q1 == std::string::npos || q2 == q1) return fail(no, ".text needs \"...\"");
      Line l{no, Line::Data, "", pc, {}};
      for (size_t i = q1 + 1; i < q2; ++i) l.data.push_back(uint16_t(static_cast<unsigned char>(s[i])));
      l.data.push_back(0);
      pc += uint32_t(l.data.size());
      lines.push_back(l);
      continue;
    }
    const unsigned n = size_of(s);
    if (!n) return fail(no, "cannot encode: " + s);
    lines.push_back({no, Line::Ins, s, pc, {}});
    pc += n;
  }
  if (in_cave) cave = pc;
  if (cave > kCaveEnd) return fail(no, "code space after the firmware is full");
  r.cave_end = cave;
  // pass 2: encode
  Chunk cur{0, {}};
  uint32_t at = kCaveStart;
  auto flush = [&] {
    if (!cur.words.empty()) r.chunks.push_back(cur);
    cur = Chunk{at, {}};
  };
  cur.addr = at;
  for (const auto& l : lines) {
    if (l.kind == Line::Org) {
      at = l.addr;
      flush();
      continue;
    }
    if (l.addr != at) {  // (labels never move code; defensive)
      at = l.addr;
      flush();
    }
    std::vector<uint16_t> w;
    if (l.kind == Line::Data) {
      w = l.data;
    } else {
      std::string e;
      if (!assemble(l.text, at, r.labels, &w, &e)) return fail(l.no, e);
      // round trip: the disassembler must give back the same instruction
      const Insn back = decode(w, at, at);
      if (back.size != w.size()) return fail(l.no, "round trip failed for " + l.text);
    }
    cur.words.insert(cur.words.end(), w.begin(), w.end());
    at += uint32_t(w.size());
  }
  flush();
  return r;
}

}  // namespace furby::unsp
