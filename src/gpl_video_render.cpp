// See gpl_video_render.h: ported from MAME, not from documentation.
#include "furby/gpl_video_render.h"

#include <cmath>
#include <cstdio>

namespace furby {

bool GplVideoMem::io_read(uint16_t a, uint16_t* v) {
  if (a >= 0x7300 && a <= 0x73FF) {
    *v = palette[((io_.peek(0x703A) & 0x000C) << 6 | (a - 0x7300)) & 0x3FF];
    return true;
  }
  if (a >= 0x7400 && a <= 0x77FF) {
    const uint16_t bank = io_.peek(0x707E);
    *v = bank <= 1 ? spriteram[(a - 0x7400) + (bank ? 0x400 : 0)] : 0;
    return true;
  }
  return false;
}

bool GplVideoMem::io_write(uint16_t a, uint16_t v) {
  if (a >= 0x7300 && a <= 0x73FF) {
    palette[((io_.peek(0x703A) & 0x000C) << 6 | (a - 0x7300)) & 0x3FF] = v;
    ++palette_writes;
    return true;
  }
  if (a >= 0x7400 && a <= 0x77FF) {
    const uint16_t bank = io_.peek(0x707E);
    if (bank <= 1) spriteram[(a - 0x7400) + (bank ? 0x400 : 0)] = v;
    ++sprite_writes;
    return true;
  }
  return false;
}

void GplSpriteRenderer::strip(uint32_t gfx, uint32_t tile, unsigned tile_w, unsigned tile_h, unsigned row, int drawx,
                              bool flip_x, bool flip_y, uint32_t pal_off, unsigned bpp, unsigned bits_per_row,
                              uint32_t words_per_tile, unsigned screen_w, unsigned xmask) {
  const unsigned yflip = flip_y ? tile_h - 1 : 0;
  uint32_t m = gfx + words_per_tile * tile + bits_per_row * (row ^ yflip);
  uint32_t bits = 0, nbits = 0;
  for (unsigned i = 0; i < tile_w; ++i) {
    const unsigned x = flip_x ? tile_w - 1 - i : i;
    const int pos = int((unsigned(drawx) + x) & xmask);
    bits <<= bpp;
    if (nbits < bpp) {
      uint16_t b = bus_.read(m++ & kPhysAddrMask);
      b = uint16_t((b << 8) | (b >> 8));
      bits |= uint32_t(b) << (bpp - nbits);
      nbits += 16;
    }
    nbits -= bpp;
    const uint32_t pal = pal_off + (bits >> 16);
    bits &= 0xFFFF;
    if (pos >= 0 && unsigned(pos) < screen_w) {
      const uint16_t rgb = mem_.palette[pal & 0x3FF];
      if (!(rgb & 0x8000)) line_[pos] = rgb;  // blending not ported: opaque
    }
  }
}

void GplSpriteRenderer::draw_sprite(unsigned n, unsigned scanline, unsigned priority, uint32_t gfx_base, bool highres) {
  const uint16_t* sr = mem_.spriteram;
  const unsigned base = 4 * n;
  uint32_t tile = sr[base + 0];
  int16_t x = int16_t(sr[base + 1]);
  int16_t y = int16_t(sr[base + 2]);
  const uint16_t attr = sr[base + 3];
  if (!tile || ((attr & 0x3000) >> 12) != priority) return;
  const unsigned screen_w = highres ? 640 : 320, screen_h = highres ? 512 : 256;
  const unsigned xmask = highres ? 0x3FF : 0x1FF, ymask = xmask;
  const unsigned tile_h = 8u << ((attr & 0x00C0) >> 6), tile_w = 8u << ((attr & 0x0030) >> 4);
  const uint16_t r42 = io_.peek(0x7042);
  if (!(r42 & 0x0002)) {
    x = int16_t((int(screen_w) / 2 + x) - int(tile_w) / 2);
    y = int16_t((int(screen_h) / 2 - y) - int(tile_h) / 2);
  }
  const unsigned ux = unsigned(x) & xmask, uy = unsigned(y) & ymask;
  const bool flip_x = hflip && (attr & 0x0004), flip_y = attr & 0x0008;
  const unsigned bpp = ((attr & 3) + 1) << 1;
  const unsigned bits_per_row = bpp * tile_w / 16;
  uint32_t words_per_tile = bits_per_row * tile_h;
  tile |= uint32_t(sr[(base / 4) + 0x400] & 0x00FF) << 16;  // extended tile bits (MAME "regular extended mode")
  if (r42 & 0x0010)
    words_per_tile = 8;  // direct addressing
  else
    tile &= 0xFFFF;
  uint32_t pal_off = (attr & 0x0F00) >> 4;
  if (io_.peek(0x703A) & 1) pal_off |= 0x100;
  if (attr & 0x8000) pal_off |= 0x200;
  pal_off = (pal_off >> bpp) << bpp;
  const unsigned first = uy, last = (uy + tile_h - 1) & ymask;
  auto try_row = [&](int f, int l) {
    const int row = int(scanline) - f;
    if (row >= 0 && int(scanline) <= l) {
      strip(gfx_base, tile, tile_w, tile_h, unsigned(row), int(ux), flip_x, flip_y, pal_off, bpp, bits_per_row,
            words_per_tile, screen_w, xmask);
      if (row == 0) ++sprites_drawn;
    }
  };
  if (first < last) {
    try_row(int(first), int(last));
  } else {  // wraps vertically
    try_row(int(first) - int(screen_h << 1), int(last));
    try_row(int(first), int(last + (screen_h << 1)));
  }
}

void GplSpriteRenderer::draw_page(unsigned page, unsigned scanline, unsigned priority, unsigned screen_w) {
  static const uint16_t kScroll[4] = {0x7010, 0x7016, 0x7000, 0x7008};
  static const uint16_t kRegs[4] = {0x7012, 0x7018, 0x7004, 0x700C};
  static const uint16_t kLsb[4] = {0x7020, 0x7021, 0x7023, 0x7024};
  static const uint16_t kMsb[4] = {0x702B, 0x702C, 0x702E, 0x702F};
  const uint16_t attr = io_.peek(kRegs[page]), ctrl = io_.peek(uint16_t(kRegs[page] + 1));
  if (!(ctrl & 0x0008) || ((attr & 0x3000) >> 12) != priority) return;
  const uint16_t r7f = io_.peek(0x707F), msb = io_.peek(kMsb[page]);
  const uint32_t gfx = (r7f & 0x0040) ? ((uint32_t(msb & 0x07FF) << 16) | io_.peek(kLsb[page]))
                                      : uint32_t(io_.peek(kLsb[page])) * 0x40;
  const uint16_t xscroll = io_.peek(kScroll[page]), yscroll = io_.peek(uint16_t(kScroll[page] + 1));
  const uint32_t map = io_.peek(uint16_t(kRegs[page] + 2)), exmap = io_.peek(uint16_t(kRegs[page] + 3));
  auto rd = [&](uint32_t a) { return bus_.read(a & kPhysAddrMask); };
  ++page_lines_drawn;
  if (ctrl & 0x0001) {  // linemap / bitmap mode: one screen-wide strip per line
    const unsigned line = (scanline + yscroll) & 0xFF;
    uint32_t src = rd(map + line);
    uint16_t pal = rd(exmap + line / 2);
    pal = (scanline & 1) ? uint16_t(pal >> 8) : uint16_t(pal & 0xFF);
    src = (src | (uint32_t(pal) << 16)) + gfx;
    if (ctrl & 0x0080) {  // high colour
      for (unsigned i = 0; i < 320 && i < screen_w; ++i) {
        const uint16_t d = rd(src + i);
        if (!(d & 0x8000)) line_[i] = d & 0x7FFF;
      }
      return;
    }
    const unsigned bpp = ((attr & 3) + 1) << 1;
    uint32_t pal_off = (attr & 0x0F00) >> 4;
    pal_off = (pal_off >> bpp) << bpp;
    uint32_t bits = 0, nbits = 0;
    for (unsigned i = 0; i < screen_w; ++i) {
      bits <<= bpp;
      if (nbits < bpp) {
        uint16_t b = rd(src++);
        b = uint16_t((b << 8) | (b >> 8));
        bits |= uint32_t(b) << (bpp - nbits);
        nbits += 16;
      }
      nbits -= bpp;
      const uint16_t rgb = mem_.palette[(pal_off + (bits >> 16)) & 0x3FF];
      bits &= 0xFFFF;
      if (!(rgb & 0x8000)) line_[i] = rgb;
    }
    return;
  }
  if (ctrl & 0x0040) return;  // vertical compression: not ported
  unsigned total_w = 512, ymask = 0x100;
  if (attr & 0x8000) { total_w = 1024; ymask = 0x200; }
  if (attr & 0x4000) ymask <<= 1;
  --ymask;
  const unsigned tw_log = (attr & 0x0030) >> 4;
  const unsigned tile_h = 8u << ((attr & 0x00C0) >> 6), tile_w = 8u << tw_log;
  const unsigned tiles_x = total_w / tile_w;
  const unsigned by = (scanline + yscroll) & ymask, y0 = by / tile_h, row = by % tile_h;
  const unsigned bpp = ((attr & 3) + 1) << 1, bits_per_row = bpp * tile_w / 16;
  const uint32_t words_per_tile = (r7f & 0x0004) ? 8 : bits_per_row * tile_h;
  int xs = xscroll;
  if (ctrl & 0x0010) xs += int16_t(io_.peek(uint16_t(0x7100 + (scanline & 0xFF))));  // row scroll
  const int upper = xs >> (tw_log + 3);
  const unsigned end = (screen_w + tile_w) / tile_w;
  for (unsigned x0 = 0; x0 < end; ++x0) {
    const unsigned rx = unsigned(int(x0) + upper) & (tiles_x - 1);
    const uint32_t ta = rx + tiles_x * y0;
    uint32_t tile = (ctrl & 0x0004) ? rd(map) : rd(map + ta);
    if (!tile && (r7f & 0x0002)) continue;
    uint16_t tattr = attr;
    if (r7f & 0x0004) {  // TX_DIRECT: attribute byte = extra address bits
      uint16_t ex = (ctrl & 0x0004) ? rd(exmap) : rd(exmap + ta / 2);
      ex = (rx & 1) ? uint16_t(ex >> 8) : uint16_t(ex & 0xFF);
      tile |= uint32_t(ex) << 16;
    } else if (!(ctrl & 0x0002)) {  // per-tile attribute byte: -(1) blend(1) flip(2) palette(4)
      uint16_t ex = (ctrl & 0x0004) ? rd(exmap) : rd(exmap + ta / 2);
      ex = (rx & 1) ? uint16_t(ex >> 8) : uint16_t(ex & 0xFF);
      tattr = uint16_t((tattr & ~0x000C) | ((ex >> 2) & 0x000C));
      tattr = uint16_t((tattr & ~0x0F00) | ((ex << 8) & 0x0F00));
    }
    uint32_t pal_off = (tattr & 0x0F00) >> 4;
    if (msb & 0x8000) pal_off |= 0x200;
    pal_off = (pal_off >> bpp) << bpp;
    const int drawx = int(x0 * tile_w) - (xs & int(tile_w - 1));
    strip(gfx, tile, tile_w, tile_h, row, drawx, (tattr & 0x0004) != 0, (tattr & 0x0008) != 0, pal_off, bpp,
          bits_per_row, words_per_tile, screen_w, total_w - 1);
  }
}

// RGB555 -> RGB888 with the engine's saturation (0x703C, 0x20 = unchanged) and fade (0x7030:
// subtracted from each 8-bit channel, 0 = unchanged), as MAME's update_palette_lookup.
uint32_t GplSpriteRenderer::colour(uint16_t c) const {
  int r = int((c >> 10) & 31) * 255 / 31, g = int((c >> 5) & 31) * 255 / 31, b = int(c & 31) * 255 / 31;
  if (sat_ != 0x20) {
    const float k = float(0xFF - sat_) / float(0xFF - 0x20);
    const float rf = float(r) / 255.0f, gf = float(g) / 255.0f, bf = float(b) / 255.0f;
    const float luma = rf * 0.299f + gf * 0.587f + bf * 0.114f;
    auto adj = [&](float v) {
      const int i = int(std::floor((luma + (v - luma) * k) * 255.0f));
      return i > 255 ? 255 : (i < 0 ? 0 : i);
    };
    r = adj(rf);
    g = adj(gf);
    b = adj(bf);
  }
  if (fade_) {
    r = r >= fade_ ? r - fade_ : 0;
    g = g >= fade_ ? g - fade_ : 0;
    b = b >= fade_ ? b - fade_ : 0;
  }
  return uint32_t(r << 16 | g << 8 | b);
}

std::vector<uint32_t> GplSpriteRenderer::render(unsigned* width, unsigned* height) {
  sat_ = io_.peek(0x703C) & 0xFF;
  if (!sat_ && !io_.peek(0x703C)) sat_ = 0x20;  // register never written: MAME's reset value
  fade_ = io_.peek(0x7030) & 0xFF;
  const uint16_t r7f = io_.peek(0x707F), r42 = io_.peek(0x7042);
  const bool highres = r7f & 0x0010;
  const unsigned w = highres ? 640 : 320, h = highres ? 480 : 240;
  const uint32_t gfx = (r7f & 0x0040) ? ((uint32_t(io_.peek(0x702D) & 0x07FF) << 16) | io_.peek(0x7022))
                                       : uint32_t(io_.peek(0x7022)) * 0x40;
  std::vector<uint32_t> px(size_t(w) * h, 0);
  line_.assign(w, 0);
  sprites_drawn = 0;
  page_lines_drawn = 0;
  unsigned limit = (r42 & 0xFF00) >> 8;
  if (!limit) limit = 0x100;
  for (unsigned y = 0; y < h; ++y) {
    std::fill(line_.begin(), line_.end(), 0);
    for (unsigned prio = 0; prio < 4; ++prio) {
      for (unsigned p = 0; p < 4; ++p) draw_page(p, y, prio, w);
      if (r42 & 0x0001)
        for (unsigned n = 0; n < limit; ++n) draw_sprite(n, y, prio, gfx, highres);
    }
    for (unsigned x = 0; x < w; ++x) px[size_t(y) * w + x] = colour(line_[x]);
  }
  *width = w;
  *height = h;
  return px;
}

bool GplSpriteRenderer::write_ppm(const std::string& path, const std::vector<uint32_t>& px, unsigned w, unsigned h) {
  FILE* f = std::fopen(path.c_str(), "wb");
  if (!f) return false;
  std::fprintf(f, "P6\n%u %u\n255\n", w, h);
  for (uint32_t p : px) {
    const unsigned char c[3] = {uint8_t(p >> 16), uint8_t(p >> 8), uint8_t(p)};
    std::fwrite(c, 1, 3, f);
  }
  return std::fclose(f) == 0;
}

}  // namespace furby
