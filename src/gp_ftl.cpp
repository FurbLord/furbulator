#include "furby/gp_ftl.h"

#include <algorithm>
#include <cstring>
#include <map>

#include "furby/nand_tc58bvg0s3.h"

namespace furby {

std::vector<uint8_t> GpFtl::rebuild(const uint8_t* raw, size_t len, FtlStats* stats,
                                    std::vector<int>* v2p, std::vector<int32_t>* page_map) {
  using N = NandTc58bvg0s3;
  FtlStats st;
  std::vector<uint8_t> out;
  if (len != N::kImageSize) {
    if (stats) *stats = st;
    return out;
  }
  auto oob = [&](unsigned page) { return raw + size_t(page) * N::kPageSize + N::kMain; };

  // volume block -> list of (rewrite counter, physical block)
  std::map<unsigned, std::vector<std::pair<unsigned, unsigned>>> cands;
  for (unsigned b = 0; b < N::kBlocks; ++b) {
    const uint8_t* o = oob(b * N::kPagesPerBlock);
    if (o[0] != 0xFF) { ++st.bad; continue; }
    if (o[1] == 0xFF && o[2] == 0xFF && o[3] == 0xFF) { ++st.erased; continue; }
    if (o[4] != 0xBB && o[4] != 0xFF) { ++st.foreign; continue; }
    const unsigned lb = o[2] | (o[3] << 8);
    if (lb > 511) { ++st.out_of_range; continue; }
    const unsigned zone = b < kZoneSplit ? 0 : 1;
    cands[zone * 512 + lb].emplace_back(o[1], b);
  }
  if (cands.empty()) {
    if (stats) *stats = st;
    return out;
  }
  const unsigned vmax = cands.rbegin()->first + 1;
  out.assign(size_t(vmax) * kBytesPerBlock, 0xFF);
  if (v2p) v2p->assign(vmax, -1);
  if (page_map) page_map->assign(size_t(vmax) * N::kPagesPerBlock, -1);

  for (auto& [vb, list] : cands) {
    std::sort(list.begin(), list.end());  // older (lower counter) first
    if (list.size() > 1) ++st.duplicate_blocks;
    for (const auto& [cnt, pb] : list) {
      (void)cnt;
      for (unsigned i = 0; i < N::kPagesPerBlock; ++i) {
        const unsigned p = pb * N::kPagesPerBlock + i;
        const uint8_t* data = raw + size_t(p) * N::kPageSize;
        const uint8_t* o = oob(p);
        const bool unprog_tag = o[1] == 0xFF && o[2] == 0xFF && o[3] == 0xFF && o[4] == 0xFF;
        if (unprog_tag && std::all_of(data, data + N::kMain, [](uint8_t x) { return x == 0xFF; }))
          continue;
        unsigned lp = o[6] | (o[7] << 8);
        if (lp == 0xFFFF) lp = i;
        if (lp >= N::kPagesPerBlock) continue;
        std::memcpy(out.data() + (size_t(vb) * N::kPagesPerBlock + lp) * N::kMain, data, N::kMain);
        if (page_map) (*page_map)[size_t(vb) * N::kPagesPerBlock + lp] = int32_t(p);
      }
      if (v2p) (*v2p)[vb] = int(pb);
    }
  }
  st.mapped_blocks = unsigned(cands.size());
  if (stats) *stats = st;
  return out;
}

}  // namespace furby
