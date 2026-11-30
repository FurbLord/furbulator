#include "furby/fw_index.h"

#include <algorithm>
#include <set>

namespace furby::fw {

std::vector<std::pair<uint32_t, unsigned>> stock_jump_tables() { return {{0x09A3C7, 30}, {0x09A403, 239}, {0x09A5E1, 157}}; }

void Index::build(const std::vector<uint16_t>& W, uint32_t b, const std::vector<std::pair<uint32_t, unsigned>>& jt) {
  base = b;
  entry = b + 0x20;
  insns.clear();
  funcs.clear();
  refs.clear();
  calls.clear();
  auto has = [&](uint32_t a) { return a >= base && a - base < W.size(); };
  auto at = [&](uint32_t a) { return W[a - base]; };
  std::vector<std::pair<uint32_t, std::string>> seeds = {{entry, "entry"}};
  // interrupt handlers: >= 8 consecutive two-word far gotos (op & 0xFFC0 == 0xFE80)
  for (size_t i = 0; i + 16 <= W.size(); ++i) {
    size_t n = 0;
    while (i + 2 * n + 1 < W.size() && (W[i + 2 * n] & 0xFFC0) == 0xFE80) ++n;
    if (n >= 8) {
      for (size_t k = 0; k < n; ++k) {
        const uint32_t t = uint32_t(W[i + 2 * k] & 0x3F) << 16 | W[i + 2 * k + 1];
        if (has(t) && t >= entry) seeds.push_back({t, "isr"});
      }
      i += 2 * n;
    }
  }
  auto looks_like_func = [&](uint32_t t) { return has(t) && (at(t) & 0xF1C7) == 0xD080; };  // push ... to [SP]
  for (size_t i = 0; i + 6 <= W.size();) {
    size_t run = 0;
    while (i + 2 * run + 1 < W.size()) {
      const uint16_t lo = W[i + 2 * run], pg = W[i + 2 * run + 1];
      const uint32_t t = uint32_t(pg) << 16 | lo;
      if (pg > 0x3F || !looks_like_func(t)) break;
      ++run;
    }
    if (run >= 3) {
      for (size_t k = 0; k < run; ++k) seeds.push_back({uint32_t(W[i + 2 * k + 1]) << 16 | W[i + 2 * k], "table"});
      i += 2 * run;
    } else {
      ++i;
    }
  }
  for (auto [ta, n] : jt)
    for (unsigned k = 0; k < n; ++k)
      if (has(ta + 2 * k + 1)) seeds.push_back({uint32_t(at(ta + 2 * k + 1) & 0x3F) << 16 | at(ta + 2 * k), "jump table"});
  for (size_t k = 0x20; k + 2 < W.size(); ++k)
    if (W[k] == 0xDA88 && W[k + 1] == 0x0B08 && W[k + 2] == 0x0001) seeds.push_back({base + uint32_t(k), "prologue"});
  for (const auto& [t, why] : seeds) funcs.emplace(t, why);
  std::vector<uint32_t> work;
  for (const auto& s : seeds) work.push_back(s.first);
  while (!work.empty()) {
    uint32_t pc = work.back();
    work.pop_back();
    while (has(pc) && !insns.count(pc)) {
      const unsp::Insn ins = unsp::decode(W, base, pc);
      for (uint32_t t : ins.targets) {
        refs[t].push_back(pc);
        if (ins.flow == unsp::Insn::Call) funcs.emplace(t, "call");
        if (has(t)) work.push_back(t);
      }
      const auto flow = ins.flow;
      const unsigned size = ins.size;
      insns.emplace(pc, ins);
      if (flow == unsp::Insn::End || flow == unsp::Insn::Jump || flow == unsp::Insn::Indirect || flow == unsp::Insn::Bad) break;
      pc += size;
    }
  }
  for (auto& [t, v] : refs) {
    std::sort(v.begin(), v.end());
    v.erase(std::unique(v.begin(), v.end()), v.end());
  }
  for (const auto& [pc, ins] : insns)
    if (ins.flow == unsp::Insn::Call)
      for (uint32_t t : ins.targets) calls[owner(pc)].push_back(t);
  for (auto& [f, v] : calls) {
    std::sort(v.begin(), v.end());
    v.erase(std::unique(v.begin(), v.end()), v.end());
  }
}

uint32_t Index::owner(uint32_t a) const {
  auto it = funcs.upper_bound(a);
  if (it == funcs.begin()) return 0;
  return std::prev(it)->first;
}

uint32_t Index::function_end(uint32_t e) const {
  auto nf = funcs.upper_bound(e);
  const uint32_t limit = nf == funcs.end() ? UINT32_MAX : nf->first;
  uint32_t end = e;
  for (auto it = insns.lower_bound(e); it != insns.end() && it->first < limit; ++it) end = it->first + it->second.size;
  return end;
}

std::vector<std::pair<uint32_t, std::string>> Index::strings(const std::vector<uint16_t>& W, unsigned min_len) const {
  std::vector<std::pair<uint32_t, std::string>> out;
  std::string cur;
  size_t start = 0;
  for (size_t i = 0; i < W.size(); ++i) {
    const uint16_t w = W[i];
    if (w >= 0x20 && w < 0x7F) {
      if (cur.empty()) start = i;
      cur += char(w);
      continue;
    }
    if (w == 0 && cur.size() >= min_len && !insns.count(base + uint32_t(start))) out.push_back({base + uint32_t(start), cur});
    cur.clear();
  }
  return out;
}

}  // namespace furby::fw
