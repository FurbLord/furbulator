// Graphics engine memories and a sprite renderer, ported from MAME (NOT documented).
//
// Source: MAME src/devices/machine/generalplus_gpl162xx_soc_video.cpp and
// gpl_renderer.cpp (BSD-3-Clause, D. Haywood / R. Holtz). Unverified for the GPL162004A.
//
// GplVideoMem (I/O handler):
//   0x7300-0x73FF palette RAM, bank = (0x703A & 0x000C) << 6  -> 1024 RGB555 entries
//                 (bit 15 = transparent)
//   0x7400-0x77FF sprite RAM, bank = 0x707E (0 or 1)         -> 2 x 1024 words
// GplSpriteRenderer::render():
//   One frame, 320x240 (640x480 if 0x707F bit 4). For each scanline, sprites of priority
//   0..3 are drawn in list order (sprite count from 0x7042[15:8], enabled by 0x7042[0]).
//   Entry: tile, x, y, attr (pbDD PPPP VVHH FFCC); size 8<<V x 8<<H; bpp 2*(C+1);
//   x/y centred unless 0x7042 bit 1; graphics base = 0x702D:0x7022 when 0x707F bit 6
//   (FREE), else 0x7022 * 0x40; direct addressing (0x7042 bit 4) uses 8 words per tile
//   step and the extended tile bits from the second sprite bank.
//   Pixel words are byte-swapped and read MSB-first, as in MAME.
//   Tilemap ("page") layers 0-3 (MAME draw_page/draw_linemap), drawn before the sprites of
//   each priority. Registers: scroll X/Y, attr, ctrl (bit 3 = enable), tile map address,
//   attribute map address; page 0 at 0x7010-0x7015, page 1 0x7016-0x701B, page 2 0x7000-0x7001
//   + 0x7004-0x7007, page 3 0x7008-0x7009 + 0x700C-0x700F; graphics base lsb 0x7020/0x7021/
//   0x7023/0x7024, msb 0x702B/0x702C/0x702E/0x702F; row scroll 0x7100-0x71FF. The firmware's
//   own use agrees: F_05746E enables a page by setting bit 3 of 0x7013/0x7019/0x7005/0x700D
//   (the LCD debug menu is drawn on page 2).
//   Fade 0x7030 (MAME: "brightness"; subtracted from each 8-bit channel) and saturation 0x703C
//   (0x20 = unchanged), applied as MAME's update_palette_lookup.
// Not ported: blending (blended sprites/tiles are drawn opaque), vertical compression (pages
// using it are skipped), mosaic, rotation/zoom, 'virtual 3D' mode (0x707F bit 9).
#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "furby/bus.h"
#include "furby/gpl162004a.h"

namespace furby {

class GplVideoMem : public GplIoHandler {
 public:
  explicit GplVideoMem(GplIoRegs& io) : io_(io) {}
  bool io_read(uint16_t a, uint16_t* v) override;
  bool io_write(uint16_t a, uint16_t v) override;
  uint16_t palette[0x400] = {};
  uint16_t spriteram[0x800] = {};
  uint64_t palette_writes = 0, sprite_writes = 0;

 private:
  GplIoRegs& io_;
};

class GplSpriteRenderer {
 public:
  GplSpriteRenderer(Bus& bus, GplIoRegs& io, GplVideoMem& mem) : bus_(bus), io_(io), mem_(mem) {}
  // Returns width*height RGB888 pixels.
  std::vector<uint32_t> render(unsigned* width, unsigned* height);
  static bool write_ppm(const std::string& path, const std::vector<uint32_t>& px, unsigned w, unsigned h);
  unsigned sprites_drawn = 0, page_lines_drawn = 0;
  bool hflip = true;  // honour attribute bit 2 as horizontal flip (MAME's reading)

 private:
  void draw_sprite(unsigned n, unsigned scanline, unsigned priority, uint32_t gfx_base, bool highres);
  void draw_page(unsigned page, unsigned scanline, unsigned priority, unsigned screen_w);
  uint32_t colour(uint16_t rgb555) const;
  int sat_ = 0x20, fade_ = 0;
  void strip(uint32_t gfx, uint32_t tile, unsigned tile_w, unsigned tile_h, unsigned row, int drawx,
             bool flip_x, bool flip_y, uint32_t pal_off, unsigned bpp, unsigned bits_per_row,
             uint32_t words_per_tile, unsigned screen_w, unsigned xmask);
  Bus& bus_;
  GplIoRegs& io_;
  GplVideoMem& mem_;
  std::vector<uint16_t> line_;
};

}  // namespace furby
