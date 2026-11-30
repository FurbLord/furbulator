// ROM editor core: edit a ROM pack (.fcrom) - NAND files, eye graphics, firmware code - and save it.
//
// Files on the NAND are edited in place: the GeneralPlus FTL is rebuilt with a page map (gp_ftl.h),
// the FAT32 volume gives each file's clusters (fat32.h), and changed bytes are written back to the raw
// NAND pages that hold them. Files keep their size (no allocation). The spare area is left unchanged:
// the emulator's NAND controller does not check ECC; a real toy would (ECC is not modelled here).
//
// Firmware (GameCode.bin, the pack's SPI image) is rebuilt on every change from the original image:
//   original -> static glitch guard / no visual glitch (optional, bonus/mod-rom.md) -> sleep timeout ->
//   patch script.
// The original, the script source and the settings are stored in the pack (sections 6-8 below), so a
// saved pack can be reopened and re-edited; readers that don't know these sections ignore them.
//
// Eye graphics (personality CEL/PAL files; format from ctxis-Furby/furby.py, checked on the NAND files):
// a cel is 64x64 pixels at 6 bits (4 pixels in 3 bytes, MSB first), 3,072 bytes; a palette is 64
// RGB555 colours (bit 15 = transparent), 128 bytes. An eye frame is 4 cels (2x2, 128x128), e.g. Base
// cels 5-8 with palettes 1-4 (four colourings). Which cels the animations use (the SPR file) is only
// partly decoded, so the editor works on cels and palettes directly.
#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include "furby/fat32.h"
#include "furby/rom_pack.h"

namespace furby {

namespace png {
bool write(const std::string& path, unsigned w, unsigned h, const std::vector<uint32_t>& rgba, std::string* err);
// 8-bit grey / RGB / RGBA / palette, non-interlaced. Output: 0xAARRGGBB per pixel.
bool read(const std::string& path, unsigned* w, unsigned* h, std::vector<uint32_t>* argb, std::string* err);
}  // namespace png

namespace eyegfx {
constexpr size_t kCelBytes = 3072, kCelSide = 64, kPalBytes = 128;
void decode_cel(const uint8_t* src, uint8_t idx[4096]);
void encode_cel(const uint8_t idx[4096], uint8_t* dst);
uint32_t to_argb(uint16_t rgb555);  // transparent -> alpha 0
uint16_t from_rgb(uint8_t r, uint8_t g, uint8_t b);
// Nearest opaque palette entry (squared RGB distance); alpha < 128 -> a transparent entry if any.
uint8_t nearest(const uint16_t* pal64, uint32_t argb);
// HSV adjust of one colour (hue in degrees, saturation/value as factors); transparency kept.
uint16_t adjust(uint16_t rgb555, float hue_deg, float sat, float val);

// .SPR sprite tables, as the firmware reads them (F_06D8D3 frames, F_06D996 palette, F_06DCEC sprites):
// the file starts with one 7-word record per sprite ID
//   w0 frame count, w1|w2<<16 word offset of the frame-pointer list (2 words per frame: lo, hi),
//   w3 palette word offset in the .PAL (palette = w3/64), w4 palette RAM slot (16-colour units),
//   w5 colour count (64), w6 (not read by those functions)
// and each frame is up to 4 [cel, attr] pairs (0xFFFF ends it early) + 0xFFFF. The quadrants are drawn
// at (0,0) (64,0) (0,64) (64,64); only the flip bits of attr are used (0x0004 H, 0x0008 V), the rest of
// the hardware attribute comes from the eye layer.
struct SprFrame {
  uint16_t cel[4] = {0, 0, 0, 0}, attr[4] = {0, 0, 0, 0};
  int n = 0;        // quadrants present
  uint32_t at = 0;  // word offset of the frame data in the file (cel q at at+2q, attr at at+2q+1)
};
struct SprRecord {
  std::vector<SprFrame> frames;
  uint32_t at = 0;  // word offset of the record (w3 = palette offset at at+3)
  uint16_t pal_off = 0, slot = 0, colours = 0, w6 = 0;
  int palette() const { return pal_off / 64; }
};
bool parse_spr(const std::vector<uint8_t>& bytes, std::vector<SprRecord>* out, std::string* err);
// The inverse: records, then every frame's data (record order), then the frame-pointer lists. This is the
// layout of all seven stock .SPR files (they serialize back byte for byte). Records need >= 1 frame.
std::vector<uint8_t> serialize_spr(const std::vector<SprRecord>& recs);
constexpr uint16_t kFlipH = 0x0004, kFlipV = 0x0008;
// Copy a 64x64 cel into quadrant q of a 128x128 eye, flipped as attr says; take_cel is the inverse.
void place_cel(const uint8_t idx[4096], unsigned q, uint16_t attr, uint8_t* eye128);
void take_cel(const uint8_t* eye128, unsigned q, uint16_t attr, uint8_t idx[4096]);

// Cel remap rules (the sprite composer's Remap dialog). Pairs separated by commas or new lines:
//   12,40        cel 12 becomes 40          12-15,40     cels 12-15 all become 40
//   12-15,+100   add 100                    12-15,-3     subtract 3
//   12-15,M200   move the range to start at 200 (12->200, 13->201, ...)
// Numbers are decimal, or hex with 0x. Sources always mean the values before remapping; when several
// rules match, the last one wins.
struct RemapRule {
  enum Op { Set, Add, Move } op = Set;
  int lo = 0, hi = 0, v = 0;
};
bool parse_remap(const std::string& text, std::vector<RemapRule>* out, std::string* err);
int apply_remap(const std::vector<RemapRule>& rules, int cel);  // unchanged if no rule matches
}  // namespace eyegfx

class RomImage {
 public:
  RomImage() = default;
  RomImage(const RomImage&) = delete;  // the FAT reader points at vol_: load in place, don't copy/move
  RomImage& operator=(const RomImage&) = delete;
  RomImage& operator=(RomImage&& o) noexcept {  // only for resetting to empty
    pack_ = rompack::Pack();
    nand_.clear(); vol_.clear(); page_map_.clear(); files_.clear(); orig_.clear(); code_.clear();
    raw_to_file_.clear(); located_ = false; fat_ = Fat32(); journal.clear();
    path.clear(); name.clear(); script.clear(); build_error.clear(); labels.clear(); comments.clear();
    dirty = false; guard = false; novis = false; sleep_halfsec = 120; script_words = 0;
    (void)o;
    return *this;
  }
  enum : uint32_t { kPatchScript = 6, kOriginalCode = 7, kEditorState = 8 };  // extra pack sections
  static constexpr uint32_t kCodeBase = 0x050000;    // GameCode.bin load address (words)
  // Sleep needs two timers past 120 half-seconds (F_06EFxx, measured in the emulator): time since 0x50B1
  // ("cmp R4 = R4, #0x0078" at 06EFF8) and since 0x4F77 (the same at 06F020; the microphone analyser
  // resets it). The sleep setting writes both immediates.
  static constexpr uint32_t kSleepCmp = 0x06EFF9, kSleepCmp2 = 0x06F021;

  bool load(const std::string& pack_path, std::string* err);
  bool save(const std::string& path, int level, std::string* err);
  bool loaded() const { return !nand_.empty(); }
  std::string path, name;
  bool dirty = false;

  // ---- NAND files
  struct File {
    std::string path;
    uint32_t size;
  };
  const std::vector<File>& files() const { return files_; }
  bool read(const std::string& path, std::vector<uint8_t>* out, std::string* err) const;
  bool read_range(const std::string& path, uint32_t offset, size_t n, std::vector<uint8_t>* out, std::string* err) const;
  bool write_range(const std::string& path, uint32_t offset, const uint8_t* data, size_t n, std::string* err);
  bool replace(const std::string& path, const std::vector<uint8_t>& data, std::string* err);  // same size
  // Changes a file's size: allocates or frees clusters (only clusters with NAND pages behind them: the
  // flash-translation layer's write side isn't known, so the volume can't grow) and updates the FAT copies,
  // the directory entry and FSInfo. New bytes read as 0. Journaled (as "@vol" volume writes).
  bool resize(const std::string& path, uint32_t new_size, std::string* err);
  // resize + write the whole file.
  bool replace_sized(const std::string& path, const std::vector<uint8_t>& data, std::string* err);
  uint64_t free_bytes() const;  // free clusters a file can grow into
  static constexpr const char* kVolume = "@vol";  // journal / read_range / write_range path for raw volume bytes
  // Every NAND file write since load, with the bytes before and after (restore points / undo use it).
  struct Change {
    std::string path;
    uint32_t offset = 0;
    std::vector<uint8_t> before, after;
  };
  std::vector<Change> journal;
  bool journal_on = true;
  // Undoes journal entries [len, end) newest first; the undo writes are journaled too, so every earlier
  // state stays reachable.
  bool revert_journal_to(size_t len, std::string* err) { return revert_journal(len, journal.size(), err); }
  bool revert_journal(size_t from, size_t to, std::string* err);  // entries [from, to), newest first
  // Which file and byte offset a raw NAND page holds (first byte of the page), for pages that belong
  // to a file. Used to find the cels / palettes the firmware is reading (NandTc58bvg0s3::on_page_read).
  bool locate(unsigned raw_page, std::string* file, uint32_t* offset);

  // ---- firmware
  const std::vector<uint16_t>& code() const { return code_; }       // built GameCode (words from kCodeBase)
  const std::vector<uint16_t>& original() const { return orig_; }
  bool guard = false;              // static glitch guard
  bool novis = false;              // no visual glitch: speech decoder frame length bounded (after the guard if both)
  unsigned sleep_halfsec = 120;    // inactivity before sleep, half-seconds (firmware default 120 = 60 s)
  std::string script;              // patch script (unsp_dis.h syntax)
  std::map<uint32_t, std::string> labels, comments;  // the firmware editor's names / notes (editor state)
  std::string build_error;         // from the last rebuild
  uint32_t script_words = 0;       // words placed by the script
  bool rebuild();                  // original -> guard -> sleep -> script; false + build_error on failure
  // Edit one instruction in place: assembles `text` at `addr`; must fit in the old instruction's words
  // (pads with nop). Recorded in the patch script as ".org addr" + text so it survives rebuilds.
  bool edit_instruction(uint32_t addr, const std::string& text, std::string* err);

 private:
  bool mount(std::string* err);
  void refresh_files();
  bool vol_put(uint64_t vo, const uint8_t* data, size_t n, std::string* err);
  bool cluster_backed(uint32_t c) const;
  void save_state();
  rompack::Pack pack_;
  std::vector<uint8_t> nand_, vol_;
  std::vector<int32_t> page_map_;
  Fat32 fat_;
  std::vector<File> files_;
  std::vector<uint16_t> orig_, code_;
  std::map<unsigned, std::pair<int, uint32_t>> raw_to_file_;  // raw page -> (files_ index, file offset)
  bool located_ = false;
};

}  // namespace furby
