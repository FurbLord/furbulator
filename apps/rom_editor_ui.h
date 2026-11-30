// ROM Creator: the editor panel (header-only; used by furbulator_creator.cpp).
//
// Edits a ROM pack with furby::RomImage (include/furby/rom_editor.h): eye art (cels as PNG), palettes,
// firmware (glitch guard, sleep timeout, patch script, instruction edits) and raw NAND files. The host
// app supplies "test" (boot the edited ROM in its time-limited test emulator) and, while a test runs,
// the machine for "Identify on-screen art".
#pragma once

#include <SDL.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <functional>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <map>
#include <sstream>
#include <set>
#include <string>
#include <vector>

#include "furby/amf_audio.h"
#include "furby/dlc_edit.h"
#include "furby/machine.h"
#include "furby/rom_editor.h"
#include "furby/rom_patch.h"
#include "furby/fw_c.h"
#include "furby/fw_index.h"
#include "furby/unsp_dis.h"
#include "imgui.h"
#include <SDL.h>

// Where the firmware-as-C folders can be: the research tree (relative to the working directory), or
// next to the program as the release ships them (<program dir>/decompiled, <program dir>/recompiled).
inline std::vector<std::string> rom_editor_data_dirs(const char* name) {
  std::vector<std::string> d = {std::string("extracted/firmware/") + name, std::string("../extracted/firmware/") + name,
                                std::string("../../extracted/firmware/") + name};
  if (char* b = SDL_GetBasePath()) {
    d.push_back(std::string(b) + name);
    SDL_free(b);
  }
  d.push_back(name);
  return d;
}

struct RomEditorHost {
  furby::FurbyMachine* m = nullptr;  // the test emulator while a test runs, else nullptr
  SDL_Renderer* ren = nullptr;
  std::string pref;                  // settings folder ("" = current directory)
  std::string default_pack;          // offered when nothing is open
  std::function<void(furby::RomImage&)> test;  // start a test session with the edited ROM
  int* test_len = nullptr;                     // test session length, seconds (Options window)
  std::function<void()> settings_changed;      // after *test_len changed
  std::function<void()> quit;                  // File > Exit
  std::string test_status;                     // shown in the status bar
  // Test emulator debugging (the host's run loop honours it): while paused nothing runs except `step`
  // instructions; with breakpoints (or run_to) set, it runs instruction by instruction.
  struct Debug {
    std::set<uint32_t> breakpoints;
    bool paused = false;
    int step = 0;          // instructions to execute while paused
    uint32_t run_to = 0;   // one-shot breakpoint (step over / run to here), 0 = none
    std::string reason;    // why it paused
  } debug;
};

// ---- Firmware DLC export (the DLC Creator: furbulator-creator --dlc, File > Export firmware DLC)
// A firmware DLC carries one thing: the built GameCode (section DLCCode.bin), plus optional extra sections
// such as a marker the mod finds its own slot by (furbyrip / furbyprank do this). Eye art, sounds and
// NAND files are not part of it: they stay in the ROM pack.
struct FirmwareDlcReport {
  size_t bytes = 0, firmware_bytes = 0;
  uint32_t adler = 0;
  std::string upload, notes;
};
inline bool export_firmware_dlc(furby::RomImage& rom, const std::string& path, const std::string& tag_name,
                                const std::string& tag_text, FirmwareDlcReport* rep, std::string* err) {
  if (!rom.rebuild()) return *err = "the firmware doesn't build: " + rom.build_error, false;
  const std::vector<uint16_t>& c = rom.code();
  std::vector<uint8_t> gc(c.size() * 2);
  for (size_t i = 0; i < c.size(); ++i) { gc[2 * i] = uint8_t(c[i]); gc[2 * i + 1] = uint8_t(c[i] >> 8); }
  // The staged image replaces the 1 MiB SPI boot flash's (emulator model, see bonus/dlc-injection.md): a
  // bigger one can't be a working firmware.
  constexpr size_t kBootFlash = size_t(1) << 20;
  if (gc.size() > kBootFlash)
    return *err = "the firmware is " + std::to_string(gc.size()) + " bytes, more than the 1 MiB boot flash", false;
  furby::dlcedit::File f;
  if (!furby::dlcedit::make_firmware(gc, &f, err)) return false;  // (checks the GPspispisp boot header)
  if (!tag_name.empty()) {
    if (tag_name.size() > 13) return *err = "marker section: the name must be 1-13 characters", false;
    for (char ch : tag_name)
      if (ch < 0x21 || ch > 0x7E) return *err = "marker section: plain ASCII name, no spaces", false;
    if (f.find(tag_name)) return *err = "marker section: there is already a section " + tag_name, false;
    unsigned idx = 0;
    for (const auto& s : f.sections) idx = std::max(idx, s.index + 1);
    furby::dlcedit::Section s;  // the next free table slot, bytes as given (as furbyemu dlc-build --add)
    s.index = idx;
    s.name = tag_name;
    s.data.assign(tag_text.begin(), tag_text.end());
    if (s.data.empty()) s.data.push_back(0);
    while (s.data.size() & 1) s.data.push_back(0);
    f.sections.push_back(std::move(s));
  }
  if (!furby::dlcedit::write_file(path, f, err)) return false;
  const std::vector<uint8_t> bytes = furby::dlcedit::write(f);
  rep->bytes = bytes.size();
  rep->firmware_bytes = gc.size();
  rep->adler = furby::dlcedit::adler32(bytes);
  rep->upload = furby::dlcedit::upload_name(path);
  rep->notes.clear();
  if (!rom.journal.empty())
    rep->notes += "This pack also has NAND edits (eye art, sounds or files). They are NOT in the DLC: a firmware DLC "
                  "only replaces the firmware.\n";
  if (bytes.size() > 1048576) rep->notes += "Over 1 MB: only the two 2 MB slots (0-1) can hold it.\n";
  return true;
}

// The C source pane's Build, as a function: compiles `c` against the firmware without the previous C
// build and puts it into the patch script (kept with the pack). Used by templates and --template.
inline bool apply_c_mod(furby::RomImage& rom, const std::string& c, std::vector<std::string>* errors,
                        std::vector<std::string>* notes, std::string* generated = nullptr) {
  const std::string old = rom.script;
  auto sec = furby::fwc::split(rom.script);
  rom.script = sec.assembly;
  if (!rom.rebuild()) { errors->push_back(rom.build_error); rom.script = old; rom.rebuild(); return false; }
  furby::fw::Index base;
  base.build(rom.code(), furby::RomImage::kCodeBase, furby::fw::stock_jump_tables());
  const auto b = furby::fwc::build(c, rom.labels, base);
  if (!b.errors.empty()) { *errors = b.errors; rom.script = old; rom.rebuild(); return false; }
  sec.c_source = c;
  sec.generated = b.generated;
  rom.script = furby::fwc::join(sec);
  if (!rom.rebuild()) { errors->push_back(rom.build_error); rom.script = old; rom.rebuild(); return false; }
  rom.dirty = true;
  if (notes) *notes = b.notes;
  if (generated) *generated = b.generated;
  return true;
}

// Firmware DLC templates: *.c in templates/firmware-dlc (the source tree, or next to the program).
// "blank.c" first, then the rest by name. {label, path}.
inline std::vector<std::pair<std::string, std::string>> firmware_dlc_templates() {
  std::vector<std::string> dirs = {"templates/firmware-dlc", "../templates/firmware-dlc", "../../templates/firmware-dlc"};
  if (char* b = SDL_GetBasePath()) {
    dirs.push_back(std::string(b) + "templates/firmware-dlc");
    dirs.push_back(std::string(b) + "../templates/firmware-dlc");
    SDL_free(b);
  }
  std::vector<std::pair<std::string, std::string>> out;
  for (const auto& d : dirs) {
    std::error_code ec;
    if (!std::filesystem::is_directory(d, ec)) continue;
    for (const auto& e : std::filesystem::directory_iterator(d, ec)) {
      if (e.path().extension() != ".c") continue;
      std::string label = e.path().stem().string();
      for (char& ch : label) if (ch == '-' || ch == '_') ch = ' ';
      if (!label.empty()) label[0] = char(std::toupper(static_cast<unsigned char>(label[0])));
      out.push_back({label, e.path().string()});
    }
    if (!out.empty()) break;  // the first folder that has templates
  }
  std::sort(out.begin(), out.end(), [](const auto& a, const auto& b) {
    const bool ab = a.first == "Blank", bb = b.first == "Blank";
    return ab != bb ? ab : a.first < b.first;
  });
  return out;
}

class RomEditorUi {
 public:
  bool dlc_mode = false;  // the DLC Creator (furbulator-creator --dlc): firmware DLCs are the output
  int select_tab = -1;  // 0-4: open this tab on the next frame (--tab): eyes, palettes, audio, firmware, files

  // Exercises the eye editor's drawing code on the open ROM (Base cels 5-8): pencil, line, rect, fill,
  // mirror, flips, undo/redo, write to the ROM and read back. Returns "" on success, else what failed.
  std::string selftest() {
    if (!rom_.loaded()) return "no ROM";
    std::string fails = sprite_selftest() + audio_selftest() + shell_selftest() + firmware_selftest();
    sprite_mode_ = false;
    quad_mode_ = true;
    first_cel_ = 5;
    load_buf();
    const auto original = buf_;
    auto at = [&](int x, int y) { return buf_[size_t(y) * 128 + size_t(x)]; };
    snapshot(); brush_ = 1; mirror_ = false; plot(10, 10, 7);
    if (at(10, 10) != 7) fails += "plot; ";
    snapshot(); line(0, 0, 127, 127, 3);
    if (at(0, 0) != 3 || at(64, 64) != 3 || at(127, 127) != 3) fails += "line; ";
    snapshot(); rect(20, 30, 40, 50, 9);
    if (at(20, 30) != 9 || at(40, 50) != 9 || at(30, 30) != 9 || at(20, 40) != 9) fails += "rect; ";
    snapshot(); std::fill(buf_.begin(), buf_.end(), uint8_t(0)); rect(10, 10, 20, 20, 5); fill(15, 15, 6);
    if (at(15, 15) != 6 || at(5, 5) != 0 || at(10, 10) != 5) fails += "fill; ";
    snapshot(); mirror_ = true; plot(3, 4, 8); mirror_ = false;
    if (at(3, 4) != 8 || at(124, 4) != 8) fails += "mirror; ";
    const auto before_undo = buf_;
    do_undo();
    if (buf_ == before_undo) fails += "undo; ";
    do_redo();
    if (buf_ != before_undo) fails += "redo; ";
    if (!write_buf()) fails += "write; ";
    const auto written = buf_;
    buf_key_.person = -1;
    load_buf();
    if (buf_ != written) fails += "readback; ";
    buf_ = original;   // put the art back
    write_buf();
    load_buf();
    if (buf_ != original) fails += "restore; ";
    return fails;
  }
  void open_pack(const std::string& p, RomEditorHost& h) {
    std::snprintf(open_path_, sizeof open_path_, "%s", p.c_str());
    open(p, h);
  }
  // File > New firmware DLC: the stock pack, fresh, with a template's C built in.
  void new_dlc(const std::string& template_path, RomEditorHost& h) {
    if (dirty()) return say("save or undo your changes first: a new firmware DLC starts from the stock pack", true);
    const std::string base = !h.default_pack.empty() ? h.default_pack : rom_.path;
    if (base.empty()) return say("no stock ROM pack to start from: open one first", true);
    std::ifstream f(template_path, std::ios::binary);
    const std::string src((std::istreambuf_iterator<char>(f)), {});
    if (src.empty()) return say("can't read " + template_path, true);
    if (src.size() + 1 > csrc_buf_.size()) return say(template_path + " is too long for the C source pane", true);
    open_pack(base, h);
    if (!rom_.loaded()) return;
    save_target_.clear();  // Save asks for a file: never the stock pack
    std::snprintf(csrc_buf_.data(), csrc_buf_.size(), "%s", src.c_str());
    dlc_mode = true;
    dlc_tag_ = true;
    std::snprintf(dlc_tag_name_, sizeof dlc_tag_name_, "%s", "MYMOD.TAG");
    win_[WFirmware] = true;
    fw_tab_c_ = true;
    if (build_c()) say("new firmware DLC from " + base_name(template_path) + ": edit the C source, F5 to test, Ctrl+E to export");
  }
  furby::RomImage& rom() { return rom_; }
  bool dirty() const { return rom_.loaded() && rom_.dirty; }
  // Draws into the current ImGui window.
  // Draws into the current ImGui window (which must have ImGuiWindowFlags_MenuBar).
  std::string select_windows;  // "5,6": open these windows on the next frame (--windows)
  uint32_t fw_goto = 0;        // show this firmware address in the Firmware window (--fw-goto)
  void draw(RomEditorHost& h) {
    ren_ = h.ren;
    current_host_ = &h;
    if (!prefs_loaded_) { load_prefs(h.pref); prefs_loaded_ = true; }
    static const Win kTabWin[5] = {WMain, WPalette, WSound, WFirmware, WFiles};
    if (select_tab > 0 && select_tab < 5) win_[kTabWin[select_tab]] = true;
    select_tab = -1;
    for (size_t i = 0; i < select_windows.size();) {
      const int w = std::atoi(select_windows.c_str() + i);
      if (w > 0 && w < WCount) win_[w] = true;
      const size_t c = select_windows.find(',', i);
      i = c == std::string::npos ? select_windows.size() : c + 1;
    }
    select_windows.clear();
    if (dlc_mode && rom_.loaded() && !dlc_opened_fw_) { win_[WFirmware] = true; dlc_opened_fw_ = true; }
    tick(h);
    info_.clear();
    menu_bar(h);
    toolbar(h);
    const float sh = ImGui::GetFrameHeightWithSpacing() + 8;
    ImGui::BeginChild("##main", ImVec2(0, -sh));
    main_focused_ = ImGui::IsWindowFocused(ImGuiFocusedFlags_RootAndChildWindows);
    if (!rom_.loaded()) welcome(h);
    else eye_tab(h);
    ImGui::EndChild();
    status_bar(h);
    shortcuts(h);
    windows(h);
    dialogs(h);
  }
  bool prefs_loaded_ = false;

 private:
  furby::RomImage rom_;
  std::string msg_;
  bool msg_err_ = false;
  char open_path_[512] = "", save_path_[512] = "", name_[128] = "";
  // eye art / palettes
  std::vector<std::string> cels_;  // CEL files
  int person_ = 0, first_cel_ = 0, pal_ = 0, pal_edit_ = 0;
  // sprite tables (.SPR next to the .CEL): the firmware's sprite IDs, their frames and palettes
  bool sprite_mode_ = true;
  int sprite_ = 8, frame_ = 0;  // Base sprite 8: an eye animation played after boot (palette 8, cels 5-8 in frame 0)
  std::vector<furby::eyegfx::SprRecord> spr_;
  int spr_person_ = -1;
  std::string spr_err_;
  std::vector<std::pair<int, int>> cel_first_;  // cel -> first (sprite, frame) that shows it, (-1,-1) if none
  std::vector<int> cel_uses_;                   // cel -> number of quadrants (over all frames) that show it
  int pal_auto_cel_ = -1;                       // cel mode: the cel whose default palette was last applied
  char png_path_[512] = "";
  SDL_Texture* tex_ = nullptr;
  float hue_ = 0, sat_ = 1, val_ = 1;
  // identify
  bool watching_ = false;
  double watch_end_ = 0;
  std::set<unsigned> pages_;
  std::map<std::string, std::set<uint32_t>> found_;  // file -> cel / palette numbers
  // firmware
  std::vector<char> script_buf_ = std::vector<char>(1 << 16, 0);
  char addr_[16] = "06F9DE", edit_text_[128] = "";
  uint32_t sel_addr_ = 0;
  // files
  char filter_[64] = "", file_path_[512] = "";
  int file_sel_ = -1;

  void say(const std::string& s, bool err = false) {
    msg_ = s;
    msg_err_ = err;
  }

  static std::string pal_for(const std::string& cel) { return cel.substr(0, cel.size() - 4) + ".PAL"; }
  static std::string spr_for(const std::string& cel) { return cel.substr(0, cel.size() - 4) + ".SPR"; }
  bool has_file(const std::string& p) const {
    for (const auto& f : rom_.files())
      if (f.path == p) return true;
    return false;
  }
  // (Re)reads the .SPR of the selected graphics set. The editor never changes .SPR files.
  void ensure_spr() {
    if (spr_person_ == person_) return;
    spr_person_ = person_;
    spr_.clear();
    spr_err_.clear();
    cel_first_.assign(cel_count(), {-1, -1});
    cel_uses_.assign(cel_count(), 0);
    const std::string p = spr_for(cel_file());
    if (!has_file(p)) { spr_err_ = "no " + p.substr(p.find_last_of('/') + 1); return; }
    std::vector<uint8_t> b;
    if (!rom_.read(p, &b, &spr_err_) || !furby::eyegfx::parse_spr(b, &spr_, &spr_err_)) { spr_.clear(); return; }
    for (size_t s = 0; s < spr_.size(); ++s)
      for (size_t f = 0; f < spr_[s].frames.size(); ++f)
        for (int q = 0; q < spr_[s].frames[f].n; ++q) {
          const uint16_t c = spr_[s].frames[f].cel[q];
          if (c >= cel_uses_.size()) continue;
          if (cel_first_[c].first < 0) cel_first_[c] = {int(s), int(f)};
          ++cel_uses_[c];
        }
  }
  const furby::eyegfx::SprFrame* cur_frame() const {
    if (sprite_ < 0 || sprite_ >= int(spr_.size())) return nullptr;
    const auto& fr = spr_[size_t(sprite_)].frames;
    return frame_ >= 0 && frame_ < int(fr.size()) ? &fr[size_t(frame_)] : nullptr;
  }
  std::string cel_file() const { return cels_.empty() ? "" : cels_[size_t(std::clamp(person_, 0, int(cels_.size()) - 1))]; }
  uint32_t cel_count() const {
    for (const auto& f : rom_.files())
      if (f.path == cel_file()) return f.size / uint32_t(furby::eyegfx::kCelBytes);
    return 0;
  }
  uint32_t pal_count() const {
    for (const auto& f : rom_.files())
      if (f.path == pal_for(cel_file())) return f.size / uint32_t(furby::eyegfx::kPalBytes);
    return 0;
  }

  void open(const std::string& p, RomEditorHost& h) {
    std::string err;
    rom_ = furby::RomImage();  // (loaded in place: the FAT reader points into the image's own buffers)
    if (!rom_.load(p, &err)) {
      rom_ = furby::RomImage();
      return say(err, true);
    }
    cels_.clear();
    for (const auto& f : rom_.files())
      if (f.path.size() > 4 && f.path.compare(f.path.size() - 4, 4, ".CEL") == 0) cels_.push_back(f.path);
    person_ = 0;
    for (size_t i = 0; i < cels_.size(); ++i)
      if (cels_[i].find("/Base/") != std::string::npos) person_ = int(i);
    first_cel_ = 5;
    sprite_mode_ = true;
    sprite_ = 8;  // Base sprite 8: an eye animation the firmware plays after boot (layer 0, with sprite 9 on layer 1)
    frame_ = 0;
    pal_ = pal_edit_ = 8;
    spr_person_ = -1;
    pal_auto_cel_ = -1;
    buf_key_ = BufKey();
    buf_.clear();
    buf_orig_.clear();
    stop_audio();
    amfs_.clear();
    for (const auto& f : rom_.files())
      if (f.path.size() > 4 && f.path.compare(f.path.size() - 4, 4, ".AMF") == 0) amfs_.push_back(f.path);
    amf_sel_ = 0;
    for (size_t i = 0; i < amfs_.size(); ++i)
      if (amfs_[i].find("/Base/") != std::string::npos) amf_sel_ = int(i);
    amf_loaded_.clear();
    clips_.clear();
    aclip_ = 0;
    clip_key_ = -1;
    clip_backup_.clear();
    clip_cache_.clear();
    heard_.clear();
    rundo_.clear();
    rredo_.clear();
    spr_backup_.clear();
    pal_backup_.clear();
    sheet_sel_ = sheet_pal_ = prow_ = -1;
    sheet_page_ = 0;
    sheet_edit_key_ = -1;
    comp_key_ = strip_key_ = sheet_key_ = {};
    an_ = Analysis();
    animate_ = false;
    std::snprintf(name_, sizeof name_, "%s", rom_.name.c_str());
    std::snprintf(save_path_, sizeof save_path_, "%s", (h.pref + "my-furby.fcrom").c_str());
    std::snprintf(script_buf_.data(), script_buf_.size(), "%s", rom_.script.c_str());
    rom_.dirty = false;
    save_target_ = (!h.default_pack.empty() && p == h.default_pack) ? "" : p;  // Save never overwrites the stock pack
    points_.clear();
    std::string rerr;
    const std::string sc = furby::restore::sidecar(p);
    bool had = false;
    if (FILE* f = std::fopen(sc.c_str(), "rb")) { std::fclose(f); had = true; }
    if (had && furby::restore::load(sc, rom_, &points_, &rerr)) {
      say("opened " + p + " (" + std::to_string(rom_.files().size()) + " files, " + std::to_string(points_.size()) + " restore points)");
    } else {
      points_.clear();
      rom_.journal.clear();
      add_point("Opened " + base_name(p));
      say("opened " + p + " (" + std::to_string(rom_.files().size()) + " files)" + (had ? "; restore points not loaded: " + rerr : ""), had);
    }
    push_recent(p, h);
  }

  // ---------------------------------------------------------------- eye editor
  // The editing buffer holds palette indices for a 2x2 eye (cels n..n+3, 128x128) or one cel (64x64).
  // Nothing reaches the ROM until "Write to ROM"; navigation is locked while there are unwritten edits.
  enum Tool { Pencil, Eraser, Fill, Line, Rect, Picker };
  std::vector<uint8_t> buf_, buf_orig_;
  struct BufKey {
    bool spr = false, quad = true;
    int person = -1, first = -1, sprite = -1, frame = -1;
    bool operator==(const BufKey& o) const {
      return spr == o.spr && person == o.person && (spr ? sprite == o.sprite && frame == o.frame
                                                        : quad == o.quad && first == o.first);
    }
  } buf_key_;
  BufKey key_now() const {
    BufKey k;
    k.spr = sprite_mode_ && !spr_.empty();
    k.quad = k.spr || quad_mode_;
    k.person = person_;
    k.first = first_cel_;
    k.sprite = sprite_;
    k.frame = frame_;
    return k;
  }
  int buf_first_ = -1;
  furby::eyegfx::SprFrame buf_frame_;  // sprite mode: the frame the buffer was composed from
  bool buf_quad_ = true, quad_mode_ = true;
  std::vector<std::vector<uint8_t>> undo_, redo_;
  std::vector<uint8_t> clip_;
  bool clip_quad_ = true;
  int tool_ = Pencil, brush_ = 1, zoom_ = 4, cur_ = 1;
  bool mirror_ = false, grid_ = true, stroking_ = false;
  int drag_x0_ = -1, drag_y0_ = -1, last_x_ = -1, last_y_ = -1;
  int copy_src_ = 0, pal_copy_to_ = 0;
  std::vector<uint8_t> pal_orig_;
  int pal_orig_key_ = -1;
  SDL_Texture* ed_tex_ = nullptr;

  int side() const { return buf_quad_ ? 128 : 64; }
  bool buf_dirty() const { return !buf_.empty() && buf_ != buf_orig_; }

  bool read_pal(uint16_t pal[64]) {
    std::vector<uint8_t> pb;
    std::string err;
    if (!rom_.read_range(pal_for(cel_file()), uint32_t(pal_) * 128, 128, &pb, &err)) return false;
    for (int i = 0; i < 64; ++i) pal[i] = uint16_t(pb[2 * i] | pb[2 * i + 1] << 8);
    return true;
  }
  static uint8_t transparent_index(const uint16_t pal[64]) {
    for (int i = 0; i < 64; ++i)
      if (pal[i] & 0x8000) return uint8_t(i);
    return 0;
  }

  bool read_cel(uint32_t c, uint8_t idx[4096]) {
    std::vector<uint8_t> cb;
    std::string err;
    if (c >= cel_count() || !rom_.read_range(cel_file(), c * 3072, 3072, &cb, &err)) return false;
    furby::eyegfx::decode_cel(cb.data(), idx);
    return true;
  }

  void load_buf() {
    ensure_spr();
    buf_key_ = key_now();
    buf_quad_ = buf_key_.quad;
    undo_.clear();
    redo_.clear();
    if (buf_key_.spr) {  // compose the frame the way F_06DCEC lays out the four hardware sprites
      buf_.assign(128 * 128, 0);
      const furby::eyegfx::SprFrame* f = cur_frame();
      buf_frame_ = f ? *f : furby::eyegfx::SprFrame();
      for (int q = 0; q < buf_frame_.n; ++q) {
        uint8_t idx[4096];
        if (read_cel(buf_frame_.cel[q], idx)) furby::eyegfx::place_cel(idx, unsigned(q), buf_frame_.attr[q], buf_.data());
      }
      pal_ = spr_[size_t(sprite_)].palette();
      buf_orig_ = buf_;
      return;
    }
    const int s = side(), n = buf_quad_ ? 4 : 1;
    buf_.assign(size_t(s) * s, 0);
    std::string err;
    for (int k = 0; k < n; ++k) {
      const uint32_t c = uint32_t(first_cel_ + k);
      if (c >= cel_count()) break;
      std::vector<uint8_t> cb;
      if (!rom_.read_range(cel_file(), c * 3072, 3072, &cb, &err)) break;
      uint8_t idx[4096];
      furby::eyegfx::decode_cel(cb.data(), idx);
      const int ox = (k % 2) * 64, oy = (k / 2) * 64;
      for (int y = 0; y < 64; ++y)
        for (int x = 0; x < 64; ++x) buf_[size_t(oy + y) * s + size_t(ox + x)] = idx[y * 64 + x];
    }
    buf_orig_ = buf_;
    buf_first_ = first_cel_;
  }

  bool write_buf() {
    op_begin();
    const bool ok = write_buf_raw();
    op_end("eye drawing");
    return ok;
  }
  bool write_buf_raw() {
    if (buf_key_.spr) return write_sprite_buf();
    const int s = side(), n = buf_quad_ ? 4 : 1;
    if (uint32_t(buf_first_ + n) > cel_count()) return say("not enough cels after the first one", true), false;
    std::string err;
    for (int k = 0; k < n; ++k) {
      uint8_t idx[4096], enc[3072];
      const int ox = (k % 2) * 64, oy = (k / 2) * 64;
      for (int y = 0; y < 64; ++y)
        for (int x = 0; x < 64; ++x) idx[y * 64 + x] = buf_[size_t(oy + y) * s + size_t(ox + x)];
      furby::eyegfx::encode_cel(idx, enc);
      if (!rom_.write_range(cel_file(), uint32_t(buf_first_ + k) * 3072, enc, 3072, &err)) return say(err, true), false;
    }
    buf_orig_ = buf_;
    say("wrote cels " + std::to_string(buf_first_) + "-" + std::to_string(buf_first_ + n - 1) + " to the ROM (Save as or Test ROM to use them)");
    return true;
  }

  // Sprite mode: un-flip each quadrant back into its cel. A cel shown in two quadrants must come out the
  // same from both (else nothing is written); cels are shared with other frames, which also change.
  bool write_sprite_buf() {
    const auto& f = buf_frame_;
    std::map<uint16_t, std::vector<uint8_t>> cels;
    for (int q = 0; q < f.n; ++q) {
      std::vector<uint8_t> idx(4096);
      furby::eyegfx::take_cel(buf_.data(), unsigned(q), f.attr[q], idx.data());
      auto it = cels.find(f.cel[q]);
      if (it != cels.end() && it->second != idx)
        return say("cel " + std::to_string(f.cel[q]) + " is shown in two quadrants of this frame and they now differ: "
                   "draw both the same (Mirror helps when one is the other flipped)", true), false;
      cels[f.cel[q]] = std::move(idx);
    }
    std::string err, list;
    int others = 0;
    for (auto& [c, idx] : cels) {
      uint8_t enc[3072];
      furby::eyegfx::encode_cel(idx.data(), enc);
      if (!rom_.write_range(cel_file(), uint32_t(c) * 3072, enc, 3072, &err)) return say(err, true), false;
      list += (list.empty() ? "" : ", ") + std::to_string(c);
      if (c < cel_uses_.size()) others += cel_uses_[c];
    }
    others -= f.n;
    buf_orig_ = buf_;
    say("wrote cel" + std::string(cels.size() > 1 ? "s " : " ") + list +
        (others > 0 ? " (also shown in " + std::to_string(others) + " other places)" : "") +
        "; Save as or Test ROM to use them");
    return true;
  }

  // Sprite-mode checks on Base: sprite 8 frame 0 = cels 5-8 with palette 8; a flipped quadrant reads and
  // writes mirrored.
  std::string sprite_selftest() {
    std::string fails;
    for (size_t i = 0; i < cels_.size(); ++i)
      if (cels_[i].find("/Base/") != std::string::npos) person_ = int(i);
    ensure_spr();
    if (spr_.size() != 1256) fails += "Base.SPR records " + std::to_string(spr_.size()) + "; ";
    if (spr_.size() <= 48) return fails;
    sprite_mode_ = true;
    sprite_ = 8;
    frame_ = 0;
    load_buf();
    if (pal_ != 8 || buf_frame_.n != 4 || buf_frame_.cel[0] != 5 || buf_frame_.cel[3] != 8) fails += "sprite 8; ";
    // sprite 48 frame 2: cels 375 376 377 119, the last H-flipped
    sprite_ = 48;
    frame_ = 2;
    load_buf();
    if (buf_frame_.cel[3] != 119 || !(buf_frame_.attr[3] & furby::eyegfx::kFlipH)) return fails + "sprite 48 frame; ";
    uint8_t c119[4096];
    read_cel(119, c119);
    const auto original = buf_;
    if (buf_[64 * 128 + 64] != c119[63] || buf_[70 * 128 + 127] != c119[6 * 64]) fails += "flip compose; ";
    const uint8_t v = uint8_t((c119[2 * 64 + 62] + 1) & 63);
    buf_[(64 + 2) * 128 + 64 + 1] = v;  // quadrant 3 x=1,y=2 = cel 119 x=62,y=2
    if (!write_buf()) fails += "flip write; ";
    uint8_t back[4096];
    read_cel(119, back);
    if (back[2 * 64 + 62] != v) fails += "flip readback; ";
    buf_ = original;
    write_buf();
    read_cel(119, back);
    if (std::memcmp(back, c119, 4096) != 0) fails += "flip restore; ";
    return fails;
  }

  void snapshot() {
    undo_.push_back(buf_);
    if (undo_.size() > 100) undo_.erase(undo_.begin());
    redo_.clear();
  }
  void do_undo() {
    if (undo_.empty()) return;
    redo_.push_back(buf_);
    buf_ = undo_.back();
    undo_.pop_back();
  }
  void do_redo() {
    if (redo_.empty()) return;
    undo_.push_back(buf_);
    buf_ = redo_.back();
    redo_.pop_back();
  }

  void plot(int x, int y, uint8_t v) {
    const int s = side(), r = brush_ - 1;
    for (int dy = -r; dy <= r; ++dy)
      for (int dx = -r; dx <= r; ++dx) {
        const int px = x + dx, py = y + dy;
        if (px < 0 || py < 0 || px >= s || py >= s) continue;
        buf_[size_t(py) * s + size_t(px)] = v;
        if (mirror_) buf_[size_t(py) * s + size_t(s - 1 - px)] = v;
      }
  }
  void line(int x0, int y0, int x1, int y1, uint8_t v) {  // Bresenham
    const int dx = std::abs(x1 - x0), dy = -std::abs(y1 - y0), sx = x0 < x1 ? 1 : -1, sy = y0 < y1 ? 1 : -1;
    int err = dx + dy;
    for (;;) {
      plot(x0, y0, v);
      if (x0 == x1 && y0 == y1) break;
      const int e2 = 2 * err;
      if (e2 >= dy) { err += dy; x0 += sx; }
      if (e2 <= dx) { err += dx; y0 += sy; }
    }
  }
  void rect(int x0, int y0, int x1, int y1, uint8_t v) {
    line(x0, y0, x1, y0, v);
    line(x1, y0, x1, y1, v);
    line(x1, y1, x0, y1, v);
    line(x0, y1, x0, y0, v);
  }
  void fill(int x, int y, uint8_t v) {
    const int s = side();
    const uint8_t from = buf_[size_t(y) * s + size_t(x)];
    if (from == v) return;
    std::vector<std::pair<int, int>> st{{x, y}};
    while (!st.empty()) {
      auto [px, py] = st.back();
      st.pop_back();
      if (px < 0 || py < 0 || px >= s || py >= s || buf_[size_t(py) * s + size_t(px)] != from) continue;
      buf_[size_t(py) * s + size_t(px)] = v;
      st.push_back({px + 1, py});
      st.push_back({px - 1, py});
      st.push_back({px, py + 1});
      st.push_back({px, py - 1});
    }
    if (mirror_) {  // mirror the filled region too
      for (int yy = 0; yy < s; ++yy)
        for (int xx = 0; xx < s / 2; ++xx) {
          auto& l = buf_[size_t(yy) * s + size_t(xx)];
          auto& rr = buf_[size_t(yy) * s + size_t(s - 1 - xx)];
          if (x < s / 2) rr = l; else l = rr;
        }
    }
  }

  void eye_tab(RomEditorHost& h) {
    if (cels_.empty()) return (void)ImGui::TextDisabled("No .CEL files in this ROM.");
    const bool dirty = buf_dirty();
    // ---- what to edit
    ImGui::BeginDisabled(dirty);
    ImGui::SetNextItemWidth(250);
    if (ImGui::BeginCombo("##celfile", cel_file().c_str())) {
      for (size_t i = 0; i < cels_.size(); ++i)
        if (ImGui::Selectable(cels_[i].c_str(), int(i) == person_)) {
          person_ = int(i);
          first_cel_ = sprite_ = frame_ = 0;
          pal_ = 0;
          pal_auto_cel_ = -1;
        }
      ImGui::EndCombo();
    }
    ensure_spr();
    const int nc = int(cel_count()), np = int(pal_count());
    ImGui::SameLine();
    ImGui::BeginDisabled(spr_.empty());
    if (ImGui::RadioButton("Sprites", sprite_mode_ && !spr_.empty())) sprite_mode_ = true;
    ImGui::EndDisabled();
    ImGui::SameLine();
    if (ImGui::RadioButton("Cels", !sprite_mode_ || spr_.empty())) sprite_mode_ = false;
    const bool spr_mode = sprite_mode_ && !spr_.empty();
    if (spr_mode) {
      ImGui::SetNextItemWidth(120);
      ImGui::InputInt("Sprite", &sprite_, 1, 10);
      sprite_ = std::clamp(sprite_, 0, int(spr_.size()) - 1);
      const auto& rec = spr_[size_t(sprite_)];
      ImGui::SameLine();
      ImGui::TextDisabled("of %d", int(spr_.size()));
      ImGui::SameLine();
      const int nf = int(rec.frames.size());
      frame_ = std::clamp(frame_, 0, nf - 1);
      ImGui::BeginDisabled(nf < 2);
      ImGui::SetNextItemWidth(160);
      ImGui::SliderInt("Frame", &frame_, 0, std::max(0, nf - 1));
      ImGui::EndDisabled();
      ImGui::SameLine();
      ImGui::TextDisabled("of %d   palette %d (slot %d)", nf, rec.palette(), rec.slot / 16);
    } else {
      ImGui::SetNextItemWidth(120);
      ImGui::InputInt("Cel", &first_cel_, 1, quad_mode_ ? 4 : 1);
      first_cel_ = std::clamp(first_cel_, 0, std::max(0, nc - 1));
      ImGui::SameLine();
      ImGui::TextDisabled("of %d", nc);
      ImGui::SameLine();
      ImGui::Checkbox("2x2", &quad_mode_);
    }
    ImGui::EndDisabled();
    if (!spr_mode) {  // the palette the firmware draws this cel with (its first sprite's), until changed by hand
      if (pal_auto_cel_ != first_cel_ && first_cel_ < int(cel_first_.size()) && cel_first_[size_t(first_cel_)].first >= 0)
        pal_ = spr_[size_t(cel_first_[size_t(first_cel_)].first)].palette();
      pal_auto_cel_ = first_cel_;
      ImGui::SameLine();
      ImGui::SetNextItemWidth(110);
      ImGui::InputInt("Palette", &pal_, 1, 1);
      pal_ = std::clamp(pal_, 0, std::max(0, np - 1));
      ImGui::SameLine();
      ImGui::TextDisabled("of %d", np);
    }
    if (dirty) {
      ImGui::SameLine();
      ImGui::TextColored(ImVec4(1, 0.8f, 0.3f, 1), "unwritten edits");
    }
    if (animate_ && spr_mode && !dirty && sprite_ < int(spr_.size())) {
      anim_t_ += ImGui::GetIO().DeltaTime;
      if (anim_t_ >= 1.0 / anim_fps_) {
        anim_t_ = 0;
        step_frame(1);
      }
    }
    if (!dirty && (!(buf_key_ == key_now()) || buf_.empty())) load_buf();
    if (buf_key_.spr) {
      std::string q = "cels:";
      for (int k = 0; k < buf_frame_.n; ++k) {
        q += " " + std::to_string(buf_frame_.cel[k]);
        const uint16_t a = buf_frame_.attr[k];
        if (a & (furby::eyegfx::kFlipH | furby::eyegfx::kFlipV))
          q += std::string("(") + ((a & furby::eyegfx::kFlipH) ? "H" : "") + ((a & furby::eyegfx::kFlipV) ? "V" : "") + ")";
      }
      ImGui::TextDisabled("%s   (H/V = drawn flipped; edits are flipped back when written)", q.c_str());
    } else if (!spr_err_.empty()) {
      ImGui::TextDisabled("%s: browsing raw cels", spr_err_.c_str());
    }
    uint16_t pal[64];
    if (!read_pal(pal)) return;
    if (pal_orig_key_ != person_ * 1000 + pal_) {  // palette snapshot for "Revert palette"
      pal_orig_.assign(reinterpret_cast<uint8_t*>(pal), reinterpret_cast<uint8_t*>(pal) + 128);
      pal_orig_key_ = person_ * 1000 + pal_;
    }
    const uint8_t clear_idx = transparent_index(pal);
    keys(clear_idx);

    // ---- toolbar
    static const char* const kTools[] = {"Pencil (B)", "Eraser (E)", "Fill (G)", "Line (L)", "Rect (R)", "Pick (I)"};
    for (int t = 0; t < 6; ++t) {
      if (t) ImGui::SameLine();
      if (ImGui::RadioButton(kTools[t], tool_ == t)) tool_ = t;
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(70);
    ImGui::SliderInt("Brush", &brush_, 1, 3);
    ImGui::SameLine();
    ImGui::Checkbox("Mirror", &mirror_);
    ImGui::SameLine();
    ImGui::Checkbox("Grid", &grid_);
    ImGui::SameLine();
    ImGui::SetNextItemWidth(70);
    ImGui::SliderInt("Zoom", &zoom_, 2, 8);

    // ---- canvas
    const int s = side();
    std::vector<uint32_t> px(size_t(s) * s);
    for (int y = 0; y < s; ++y)
      for (int x = 0; x < s; ++x) {
        const uint32_t c = furby::eyegfx::to_argb(pal[buf_[size_t(y) * s + size_t(x)] & 63]);
        px[size_t(y) * s + size_t(x)] = c ? c : (((x / 4 + y / 4) & 1) ? 0xFF505058 : 0xFF404048);
      }
    if (ed_tex_) {
      int w, hh;
      SDL_QueryTexture(ed_tex_, nullptr, nullptr, &w, &hh);
      if (w != s) { SDL_DestroyTexture(ed_tex_); ed_tex_ = nullptr; }
    }
    if (!ed_tex_) ed_tex_ = SDL_CreateTexture(h.ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, s, s);
    SDL_UpdateTexture(ed_tex_, nullptr, px.data(), s * 4);
    const float z = float(zoom_ * (buf_quad_ ? 1 : 2));
    ImGui::BeginGroup();
    const ImVec2 p0 = ImGui::GetCursorScreenPos();
    ImGui::Image(reinterpret_cast<ImTextureID>(ed_tex_), ImVec2(s * z, s * z));
    const bool hovered = ImGui::IsItemHovered();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    if (grid_ && z >= 4)
      for (int i = 1; i < s; ++i) {
        const ImU32 col = (i % 64 == 0) ? IM_COL32(255, 220, 80, 160) : (i % 8 == 0 ? IM_COL32(255, 255, 255, 40) : IM_COL32(255, 255, 255, 14));
        dl->AddLine(ImVec2(p0.x + i * z, p0.y), ImVec2(p0.x + i * z, p0.y + s * z), col);
        dl->AddLine(ImVec2(p0.x, p0.y + i * z), ImVec2(p0.x + s * z, p0.y + i * z), col);
      }
    else if (buf_quad_) {
      dl->AddLine(ImVec2(p0.x + 64 * z, p0.y), ImVec2(p0.x + 64 * z, p0.y + s * z), IM_COL32(255, 220, 80, 160));
      dl->AddLine(ImVec2(p0.x, p0.y + 64 * z), ImVec2(p0.x + s * z, p0.y + 64 * z), IM_COL32(255, 220, 80, 160));
    }
    int mx = -1, my = -1;
    if (hovered) {
      const ImVec2 m = ImGui::GetMousePos();
      mx = int((m.x - p0.x) / z);
      my = int((m.y - p0.y) / z);
      if (mx < 0 || my < 0 || mx >= s || my >= s) mx = my = -1;
    }
    paint(mx, my, hovered, clear_idx, dl, p0, z);
    if (mx >= 0) {
      const uint8_t v = buf_[size_t(my) * s + size_t(mx)];
      const int qd = (my / 64) * 2 + (mx / 64);
      const int cel = buf_key_.spr ? (qd < buf_frame_.n ? buf_frame_.cel[qd] : -1) : buf_first_ + (buf_quad_ ? qd : 0);
      ImGui::Text("x %3d  y %3d   cel %d   colour %d%s", mx % 64, my % 64, cel, v, (pal[v & 63] & 0x8000) ? " (transparent)" : "");
      char ib[96];
      std::snprintf(ib, sizeof ib, "x %d y %d  cel %d  colour %d", mx, my, cel, v);
      info_ = ib;
    } else {
      ImGui::TextDisabled("left: draw   right: pick colour   (cel boundaries in yellow)");
    }
    // write / revert / undo
    ImGui::BeginDisabled(!dirty);
    if (ImGui::Button("Write to ROM", ImVec2(130, 0))) write_buf();
    ImGui::SameLine();
    if (ImGui::Button("Revert", ImVec2(80, 0))) { snapshot(); buf_ = buf_orig_; }
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::BeginDisabled(undo_.empty());
    if (ImGui::Button("Undo")) do_undo();
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::BeginDisabled(redo_.empty());
    if (ImGui::Button("Redo")) do_redo();
    ImGui::EndDisabled();
    ImGui::EndGroup();

    // ---- right column: palette, cel tools, PNG, identify
    ImGui::SameLine();
    ImGui::BeginGroup();
    palette_panel(pal);
    ImGui::Separator();
    cel_tools(clear_idx);
    ImGui::Separator();
    png_tools(h, pal, px);
    ImGui::Separator();
    identify_panel(h);
    ImGui::EndGroup();
  }

  void keys(uint8_t clear_idx) {
    if (ImGui::GetIO().WantTextInput || !main_focused_) return;
    if (ImGui::GetIO().KeyCtrl) return;
    if (ImGui::IsKeyPressed(ImGuiKey_B)) tool_ = Pencil;
    if (ImGui::IsKeyPressed(ImGuiKey_E)) tool_ = Eraser;
    if (ImGui::IsKeyPressed(ImGuiKey_G)) tool_ = Fill;
    if (ImGui::IsKeyPressed(ImGuiKey_L)) tool_ = Line;
    if (ImGui::IsKeyPressed(ImGuiKey_R)) tool_ = Rect;
    if (ImGui::IsKeyPressed(ImGuiKey_I)) tool_ = Picker;
    (void)clear_idx;
  }

  void paint(int mx, int my, bool hovered, uint8_t clear_idx, ImDrawList* dl, ImVec2 p0, float z) {
    const int s = side();
    const uint8_t v = tool_ == Eraser ? clear_idx : uint8_t(cur_);
    if (hovered && mx >= 0 && ImGui::IsMouseClicked(ImGuiMouseButton_Right)) cur_ = buf_[size_t(my) * s + size_t(mx)];
    if (hovered && mx >= 0 && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
      if (tool_ == Picker) {
        cur_ = buf_[size_t(my) * s + size_t(mx)];
        return;
      }
      snapshot();
      stroking_ = true;
      drag_x0_ = last_x_ = mx;
      drag_y0_ = last_y_ = my;
      if (tool_ == Fill) {
        fill(mx, my, v);
        stroking_ = false;
      } else if (tool_ == Pencil || tool_ == Eraser) {
        plot(mx, my, v);
      }
    }
    if (stroking_ && ImGui::IsMouseDown(ImGuiMouseButton_Left) && mx >= 0 && (tool_ == Pencil || tool_ == Eraser)) {
      if (mx != last_x_ || my != last_y_) line(last_x_, last_y_, mx, my, v);
      last_x_ = mx;
      last_y_ = my;
    }
    if (stroking_ && (tool_ == Line || tool_ == Rect) && mx >= 0) {  // preview
      const ImU32 col = IM_COL32(255, 255, 255, 200);
      const ImVec2 a(p0.x + (drag_x0_ + 0.5f) * z, p0.y + (drag_y0_ + 0.5f) * z), b(p0.x + (mx + 0.5f) * z, p0.y + (my + 0.5f) * z);
      if (tool_ == Line) dl->AddLine(a, b, col, 2);
      else dl->AddRect(a, b, col, 0, 0, 2);
      last_x_ = mx;
      last_y_ = my;
    }
    if (stroking_ && ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
      if (tool_ == Line) line(drag_x0_, drag_y0_, last_x_, last_y_, v);
      if (tool_ == Rect) rect(drag_x0_, drag_y0_, last_x_, last_y_, v);
      stroking_ = false;
      if (!undo_.empty() && undo_.back() == buf_) undo_.pop_back();  // nothing changed
    }
  }

  void palette_panel(uint16_t pal[64]) {
    op_begin();
    palette_panel_body(pal);
    op_end("palette " + std::to_string(pal_), "panel:" + std::to_string(person_) + ":" + std::to_string(pal_));
  }
  void palette_panel_body(uint16_t pal[64]) {
    backup(pal_backup_, pal_for(cel_file()));
    ImGui::Text("Palette %d", pal_);
    ImGui::SameLine();
    ImGui::TextDisabled("click: use   double-click: edit");
    bool changed = false;
    for (int i = 0; i < 64; ++i) {
      const uint32_t c = furby::eyegfx::to_argb(pal[i]);
      const ImVec4 col(((c >> 16) & 255) / 255.f, ((c >> 8) & 255) / 255.f, (c & 255) / 255.f, (pal[i] & 0x8000) ? 0.15f : 1.f);
      if (i % 8) ImGui::SameLine(0, 2);
      ImGui::PushID(i);
      if (i == cur_) ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(1, 1, 0.3f, 1));
      if (ImGui::ColorButton("##sw", col, ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_AlphaPreview |
                             (i == cur_ ? 0 : ImGuiColorEditFlags_NoBorder), ImVec2(24, 24)))
        cur_ = i;
      if (i == cur_) ImGui::PopStyleColor();
      if (ImGui::IsItemHovered()) {
        ImGui::SetTooltip("colour %d%s", i, (pal[i] & 0x8000) ? " (transparent)" : "");
        if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) ImGui::OpenPopup("edit");
      }
      if (ImGui::BeginPopup("edit")) {
        float rgb[3] = {col.x, col.y, col.z};
        if (ImGui::ColorPicker3("##pick", rgb, ImGuiColorEditFlags_NoSidePreview)) {
          pal[i] = uint16_t((pal[i] & 0x8000) | furby::eyegfx::from_rgb(uint8_t(rgb[0] * 255), uint8_t(rgb[1] * 255), uint8_t(rgb[2] * 255)));
          changed = true;
        }
        bool tr = pal[i] & 0x8000;
        if (ImGui::Checkbox("transparent", &tr)) {
          pal[i] = uint16_t(tr ? (pal[i] | 0x8000) : (pal[i] & 0x7FFF));
          changed = true;
        }
        ImGui::EndPopup();
      }
      ImGui::PopID();
    }
    std::string err;
    if (changed && !rom_.write_range(pal_for(cel_file()), uint32_t(pal_) * 128, reinterpret_cast<uint8_t*>(pal), 128, &err))
      say(err, true);
    if (ImGui::SmallButton("Revert palette") && pal_orig_.size() == 128) {
      rom_.write_range(pal_for(cel_file()), uint32_t(pal_) * 128, pal_orig_.data(), 128, &err);
      say("palette " + std::to_string(pal_) + " reverted");
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(80);
    ImGui::InputInt("##palto", &pal_copy_to_);
    pal_copy_to_ = std::clamp(pal_copy_to_, 0, std::max(0, int(pal_count()) - 1));
    ImGui::SameLine();
    if (ImGui::SmallButton("Copy palette to")) {
      if (rom_.write_range(pal_for(cel_file()), uint32_t(pal_copy_to_) * 128, reinterpret_cast<uint8_t*>(pal), 128, &err))
        say("palette " + std::to_string(pal_) + " copied to " + std::to_string(pal_copy_to_));
      else say(err, true);
    }
    ImGui::TextDisabled("Palette edits are written at once (they recolour every cel drawn with it).");
  }

  void cel_tools(uint8_t clear_idx) {
    const int s = side();
    ImGui::Text("Cel tools");
    if (ImGui::Button("Clear")) { snapshot(); std::fill(buf_.begin(), buf_.end(), clear_idx); }
    ImGui::SameLine();
    if (ImGui::Button("Fill colour")) { snapshot(); std::fill(buf_.begin(), buf_.end(), uint8_t(cur_)); }
    ImGui::SameLine();
    if (ImGui::Button("Flip H")) {
      snapshot();
      for (int y = 0; y < s; ++y) std::reverse(buf_.begin() + y * s, buf_.begin() + (y + 1) * s);
    }
    ImGui::SameLine();
    if (ImGui::Button("Flip V")) {
      snapshot();
      for (int y = 0; y < s / 2; ++y)
        std::swap_ranges(buf_.begin() + y * s, buf_.begin() + (y + 1) * s, buf_.begin() + (s - 1 - y) * s);
    }
    auto shift = [&](int dx, int dy) {
      snapshot();
      std::vector<uint8_t> n(buf_.size(), clear_idx);
      for (int y = 0; y < s; ++y)
        for (int x = 0; x < s; ++x) {
          const int sx = x - dx, sy = y - dy;
          if (sx >= 0 && sy >= 0 && sx < s && sy < s) n[size_t(y) * s + size_t(x)] = buf_[size_t(sy) * s + size_t(sx)];
        }
      buf_ = n;
    };
    ImGui::Text("Shift");
    ImGui::SameLine();
    if (ImGui::ArrowButton("##l", ImGuiDir_Left)) shift(-1, 0);
    ImGui::SameLine();
    if (ImGui::ArrowButton("##r", ImGuiDir_Right)) shift(1, 0);
    ImGui::SameLine();
    if (ImGui::ArrowButton("##u", ImGuiDir_Up)) shift(0, -1);
    ImGui::SameLine();
    if (ImGui::ArrowButton("##d", ImGuiDir_Down)) shift(0, 1);
    if (ImGui::Button("Copy")) { clip_ = buf_; clip_quad_ = buf_quad_; say("copied"); }
    ImGui::SameLine();
    ImGui::BeginDisabled(clip_.empty() || clip_quad_ != buf_quad_);
    if (ImGui::Button("Paste")) { snapshot(); buf_ = clip_; }
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::SetNextItemWidth(90);
    ImGui::InputInt("##src", &copy_src_);
    copy_src_ = std::clamp(copy_src_, 0, std::max(0, int(cel_count()) - 1));
    ImGui::SameLine();
    if (ImGui::Button(buf_quad_ ? "Start from cels" : "Start from cel")) {  // another cel's art as the start
      const int keep = first_cel_;
      const bool keep_mode = sprite_mode_, keep_quad = quad_mode_;
      const BufKey keep_key = buf_key_;
      const int keep_first = buf_first_;
      auto saved_orig = buf_orig_, saved_buf = buf_;
      auto saved_undo = undo_;
      sprite_mode_ = false;
      quad_mode_ = buf_quad_;
      first_cel_ = copy_src_;
      load_buf();
      auto art = buf_;
      first_cel_ = keep;
      sprite_mode_ = keep_mode;
      quad_mode_ = keep_quad;
      buf_key_ = keep_key;
      buf_quad_ = keep_key.quad;
      buf_first_ = keep_first;
      buf_orig_ = saved_orig;
      buf_ = saved_buf;
      undo_ = saved_undo;
      snapshot();
      buf_ = art;
      say("loaded the art of cel " + std::to_string(copy_src_) + " (write it to keep it here)");
    }
  }

  void png_tools(RomEditorHost& h, const uint16_t pal[64], const std::vector<uint32_t>& px) {
    ImGui::Text("PNG");
    ImGui::SameLine();
    ImGui::TextDisabled("%s", buf_quad_ ? "128x128 (whole eye)" : "64x64 (one cel)");
    if (!png_path_[0]) std::snprintf(png_path_, sizeof png_path_, "%s", (h.pref + "eye.png").c_str());
    ImGui::SetNextItemWidth(330);
    ImGui::InputText("##png", png_path_, sizeof png_path_);
    if (ImGui::Button("Export")) {
      std::string err;
      std::vector<uint32_t> out = px;
      const int s = side();
      for (size_t i = 0; i < out.size(); ++i)
        out[i] = (pal[buf_[i] & 63] & 0x8000) ? 0 : out[i];  // transparent pixels stay transparent
      if (furby::png::write(png_path_, unsigned(s), unsigned(s), out, &err)) say(std::string("exported ") + png_path_);
      else say(err, true);
    }
    ImGui::SameLine();
    if (ImGui::Button("Import")) {
      unsigned w = 0, hh = 0;
      std::vector<uint32_t> in;
      std::string err;
      const int s = side();
      if (!furby::png::read(png_path_, &w, &hh, &in, &err)) return say(err, true);
      if (int(w) != s || int(hh) != s) return say("the PNG must be " + std::to_string(s) + "x" + std::to_string(s), true);
      snapshot();
      for (size_t i = 0; i < in.size(); ++i) buf_[i] = furby::eyegfx::nearest(pal, in[i]);
      say("imported (colours matched to palette " + std::to_string(pal_) + "); Write to ROM to keep it");
    }
  }

  void identify_panel(RomEditorHost& h) {
    ImGui::BeginDisabled(!h.m || buf_dirty());
    if (ImGui::Button(watching_ ? "Watching..." : "Identify on-screen art") && !watching_) start_watch(h);
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::TextDisabled(h.m ? "what the test Furby reads for 1 s" : "needs Test ROM");
    for (const auto& [f, s] : found_) {
      std::string line = f.substr(f.find_last_of('/') + 1) + ":";
      int k = 0;
      for (uint32_t v : s) {
        if (++k > 10) { line += " ..."; break; }
        line += " " + std::to_string(v);
      }
      ImGui::TextWrapped("%s", line.c_str());
      const bool is_cel = f.size() > 4 && f.compare(f.size() - 4, 4, ".CEL") == 0;
      if (is_cel && !s.empty() && !buf_dirty()) {
        ImGui::SameLine();
        if (ImGui::SmallButton(("show##" + f).c_str())) {
          for (size_t i = 0; i < cels_.size(); ++i) if (cels_[i] == f) person_ = int(i);
          first_cel_ = int(*s.begin());
          ensure_spr();
          if (size_t(first_cel_) < cel_first_.size() && cel_first_[size_t(first_cel_)].first >= 0) {
            sprite_mode_ = true;
            sprite_ = cel_first_[size_t(first_cel_)].first;
            frame_ = cel_first_[size_t(first_cel_)].second;
          } else {
            sprite_mode_ = false;
          }
        }
      }
    }
  }

  void start_watch(RomEditorHost& h) {
    pages_.clear();
    found_.clear();
    watching_ = true;
    watch_end_ = h.m->seconds() + 1.0;
    h.m->nand.on_page_read = [this](unsigned p) { if (watching_) pages_.insert(p); };
  }

  void tick(RomEditorHost& h) {
    if (watching_ && !h.m) watching_ = false;  // the test ended
    if (!watching_ || h.m->seconds() < watch_end_) return;
    watching_ = false;
    h.m->nand.on_page_read = nullptr;
    for (unsigned p : pages_) {
      std::string f;
      uint32_t off;
      if (!rom_.loaded() || !rom_.locate(p, &f, &off)) continue;
      const auto ends = [&](const char* e) { return f.size() > 4 && f.compare(f.size() - 4, 4, e) == 0; };
      if (ends(".CEL")) {
        for (uint32_t c = off / 3072; c <= (off + 2047) / 3072; ++c) found_[f].insert(c);
      } else if (ends(".PAL")) {
        for (uint32_t o = off; o < off + 2048; o += 128) found_[f].insert(o / 128);
      } else if (ends(".AMF") && listening_) {
        const auto& cl = clips_for(f);
        for (uint32_t o = off; o < off + 2048; o += 40) {
          const int c = furby::amf::clip_at(cl, o);
          if (c >= 0) heard_[f].insert(uint32_t(c));
        }
      }
    }
    if (listening_) {
      listening_ = false;
      found_.clear();
      if (heard_.empty()) say("no sound clips were read in those 3 s");
      return;
    }
    if (found_.empty()) say("nothing graphical was read in that second (palettes are read at boot)");
    for (auto it = found_.begin(); it != found_.end();)  // (sound reads are for "Identify sound")
      it = (it->first.size() > 4 && it->first.compare(it->first.size() - 4, 4, ".AMF") == 0) ? found_.erase(it) : std::next(it);
  }

  // ================================================================ firmware workspace
  // Code (functions, disassembly with labels, cross-references, decompiled C), Search, Data (words),
  // Strings, Patch script, Settings and Debug (the test emulator). Every change becomes patch-script text
  // (".org ADDR" + code / data), so it survives rebuilds and travels in patches.
  furby::fw::Index fwx_;
  size_t fwx_key_ = 0;
  uint32_t fcur_ = 0, sel_lo_ = 0, sel_hi_ = 0;  // view address, selected instruction range [lo, hi]
  std::vector<uint32_t> back_, fwd_;
  char ffilter_[64] = "", goto_buf_[64] = "", label_buf_[64] = "", comment_buf_[128] = "", search_buf_[96] = "";
  int search_kind_ = 0;  // 0 text, 1 constant / address
  std::vector<uint32_t> search_hits_;
  bool show_c_ = true, fw_scroll_ = false;
  uint32_t data_addr_ = 0x097766, data_edit_ = 0;
  char data_hex_[16] = "", strfilter_[64] = "";
  int str_sel_ = -1;
  char str_buf_[256] = "";
  std::vector<std::pair<uint32_t, std::string>> strs_;
  std::vector<char> edit_buf_ = std::vector<char>(8192, 0), hook_buf_ = std::vector<char>(8192, 0);
  bool dlg_edit_ = false, dlg_hook_ = false, hook_before_ = true;
  std::string edit_err_, hook_err_;
  char watch_buf_[32] = "";
  std::vector<uint32_t> watches_;
  uint32_t mem_addr_ = 0x5400;
  // decompiled C (reference for the stock firmware, extracted/firmware/decompiled)
  std::map<uint32_t, std::string> dec_;
  std::set<uint32_t> dec_bad_;
  bool dec_tried_ = false;
  std::string dec_dir_;

  const std::vector<uint16_t>& code() const { return rom_.code(); }
  bool in_code(uint32_t a) const { return a >= furby::RomImage::kCodeBase && a - furby::RomImage::kCodeBase < code().size(); }
  uint16_t word(uint32_t a) const { return in_code(a) ? code()[a - furby::RomImage::kCodeBase] : 0; }
  uint16_t orig_word(uint32_t a) const {
    const auto& o = rom_.original();
    return a >= furby::RomImage::kCodeBase && a - furby::RomImage::kCodeBase < o.size() ? o[a - furby::RomImage::kCodeBase] : 0xFFFF;
  }
  void ensure_index() {
    const size_t key = std::hash<std::string>()(rom_.script) ^ (rom_.guard ? 0x9E37 : 0) ^ (size_t(rom_.sleep_halfsec) << 20) ^ code().size();
    if (key == fwx_key_ && !fwx_.insns.empty()) return;
    fwx_.build(code(), furby::RomImage::kCodeBase, furby::fw::stock_jump_tables());
    strs_ = fwx_.strings(code());
    fwx_key_ = key;
    if (!fcur_) fcur_ = fwx_.entry;
  }
  std::string aname(uint32_t a) const {
    auto it = rom_.labels.find(a);
    if (it != rom_.labels.end()) return it->second;
    char b[16];
    std::snprintf(b, sizeof b, "%s_%06X", fwx_.funcs.count(a) ? "F" : "L", a);
    return b;
  }
  // Instruction text with F_/L_ targets shown by their labels.
  std::string pretty(const std::string& t) const {
    std::string o;
    for (size_t i = 0; i < t.size();) {
      if ((t[i] == 'F' || t[i] == 'L') && i + 8 <= t.size() && t[i + 1] == '_' && (i == 0 || !std::isalnum(static_cast<unsigned char>(t[i - 1])))) {
        bool hex = true;
        for (size_t k = 2; k < 8; ++k) hex &= std::isxdigit(static_cast<unsigned char>(t[i + k])) != 0;
        if (hex) {
          const uint32_t a = uint32_t(std::stoul(t.substr(i + 2, 6), nullptr, 16));
          o += aname(a);
          i += 8;
          continue;
        }
      }
      o += t[i++];
    }
    return o;
  }
  void go(uint32_t a, bool push = true) {
    if (push && a != fcur_) { back_.push_back(fcur_); fwd_.clear(); }
    fcur_ = a;
    sel_lo_ = sel_hi_ = a;
    fw_scroll_ = true;
  }
  bool parse_addr(const char* s, uint32_t* out) const {
    std::string t = s;
    while (!t.empty() && t.back() == ' ') t.pop_back();
    for (const auto& [a, n] : rom_.labels)
      if (n == t) return *out = a, true;
    if (t.size() > 2 && (t[0] == 'F' || t[0] == 'L') && t[1] == '_') t = t.substr(2);
    char* e = nullptr;
    const unsigned long v = std::strtoul(t.c_str(), &e, 16);
    if (t.empty() || *e) return false;
    *out = uint32_t(v);
    return true;
  }
  void load_decompiled() {
    dec_tried_ = true;
    for (const std::string& d : rom_editor_data_dirs("decompiled")) {
      FILE* f = std::fopen((d + "/seg_05.c").c_str(), "r");
      if (!f) continue;
      std::fclose(f);
      dec_dir_ = d;
      break;
    }
    if (dec_dir_.empty()) return;
    for (int seg = 5; seg <= 9; ++seg) {
      char p[64];
      std::snprintf(p, sizeof p, "/seg_%02d.c", seg);
      FILE* f = std::fopen((dec_dir_ + p).c_str(), "r");
      if (!f) continue;
      std::string cur, pending;
      uint32_t fn = 0;
      char line[4096];
      while (std::fgets(line, sizeof line, f)) {
        const std::string l = line;
        const size_t k = l.find(" F_");
        const bool head = l.size() > 12 && k != std::string::npos && k < 12 && l.find('(') != std::string::npos && l[0] != ' ' && l[0] != '/';
        if (head) {
          if (fn) dec_[fn] = cur;
          fn = uint32_t(std::stoul(l.substr(k + 3, 6), nullptr, 16));
          cur = pending;
          pending.clear();
        }
        if (l.rfind("// ", 0) == 0 && !head) { pending = l; continue; }  // (the summary line right above a function)
        if (fn && !(l.rfind("// ", 0) == 0)) cur += l;
      }
      if (fn) dec_[fn] = cur;
      std::fclose(f);
    }
    if (FILE* f = std::fopen((dec_dir_ + "/verify_mismatches.txt").c_str(), "r")) {
      char line[512];
      while (std::fgets(line, sizeof line, f)) {
        const char* p = std::strstr(line, "F_");
        if (p) dec_bad_.insert(uint32_t(std::strtoul(p + 2, nullptr, 16)));
      }
      std::fclose(f);
    }
  }

  // Appends a block to the patch script and rebuilds; on failure the script is restored.
  bool add_script(const std::string& block, const std::string& what) {
    const std::string old = rom_.script;
    auto sec = furby::fwc::split(rom_.script);
    sec.assembly += (sec.assembly.empty() || sec.assembly.back() == '\n' ? "" : "\n") + block;
    rom_.script = furby::fwc::join(sec);
    if (!rom_.rebuild()) {
      const std::string e = rom_.build_error;
      rom_.script = old;
      rom_.rebuild();
      say(what + ": " + e, true);
      return false;
    }
    std::snprintf(script_buf_.data(), script_buf_.size(), "%s", rom_.script.c_str());
    rom_.dirty = true;
    say(what + " (recorded in the patch script)");
    return true;
  }
  static std::string hex6(uint32_t a) {
    char b[16];
    std::snprintf(b, sizeof b, "0x%06X", a);
    return b;
  }

  // ---- C mode (the default): functions as C (extracted/firmware/recompiled), the C source, hooks in C
  bool fw_legacy_ = false, fw_tab_c_ = false, rec_tried_ = false;
  std::string rec_dir_;
  std::map<uint32_t, std::pair<std::string, std::string>> rec_;  // function -> (check, reason) for functions with C
  std::map<uint32_t, std::string> rec_why_;                       // function -> why there is no C
  std::vector<char> csrc_buf_ = std::vector<char>(1 << 17, 0);
  size_t script_seen_ = 0;
  std::vector<std::string> c_errors_, c_notes_;
  std::string c_generated_;
  void load_recompiled() {
    rec_tried_ = true;
    for (const std::string& d : rom_editor_data_dirs("recompiled")) {
      FILE* f = std::fopen((d + "/index.tsv").c_str(), "r");
      if (!f) continue;
      char line[512];
      if (!std::fgets(line, sizeof line, f)) { std::fclose(f); continue; }  // header
      while (std::fgets(line, sizeof line, f)) {
        std::string l = line;
        while (!l.empty() && (l.back() == '\n' || l.back() == '\r')) l.pop_back();
        std::vector<std::string> c;
        size_t a = 0;
        for (size_t t; (t = l.find('\t', a)) != std::string::npos; a = t + 1) c.push_back(l.substr(a, t - a));
        c.push_back(l.substr(a));
        if (c.size() < 4) continue;
        const uint32_t e = uint32_t(std::strtoul(c[0].c_str(), nullptr, 16));
        if (c[1] == "yes") rec_[e] = {c[2], c[3]};
        else rec_why_[e] = c[3];
      }
      std::fclose(f);
      rec_dir_ = d;
      break;
    }
  }
  std::string rec_text(uint32_t f) const {
    char nm[32];
    std::snprintf(nm, sizeof nm, "/F_%06X.c", f);
    FILE* fp = std::fopen((rec_dir_ + nm).c_str(), "r");
    if (!fp) return "";
    std::string s;
    char b[4096];
    for (size_t n; (n = std::fread(b, 1, sizeof b, fp)) > 0;) s.append(b, n);
    std::fclose(fp);
    return s;
  }
  void sync_script_bufs() {  // the script changed elsewhere (restore, patch, open): reload the editors
    const size_t h = std::hash<std::string>()(rom_.script);
    if (h == script_seen_) return;
    script_seen_ = h;
    const auto sec = furby::fwc::split(rom_.script);
    std::snprintf(script_buf_.data(), script_buf_.size(), "%s", sec.assembly.c_str());
    std::snprintf(csrc_buf_.data(), csrc_buf_.size(), "%s", sec.c_source.c_str());
    c_generated_ = sec.generated;
  }
  bool c_defines(uint32_t f) const {
    char nm[32];
    std::snprintf(nm, sizeof nm, " F_%06X(", f);
    const std::string src = csrc_buf_.data();
    for (size_t p = src.find(nm); p != std::string::npos; p = src.find(nm, p + 1)) {
      const size_t close = src.find(')', p), brace = src.find_first_not_of(" \t\r\n", close + 1);
      if (close != std::string::npos && brace != std::string::npos && src[brace] == '{') return true;
    }
    return false;
  }
  void append_c(const std::string& text) {
    std::string src = csrc_buf_.data();
    if (!src.empty() && src.back() != '\n') src += "\n";
    src += text;
    std::snprintf(csrc_buf_.data(), csrc_buf_.size(), "%s", src.c_str());
    fw_tab_c_ = true;
  }
  void edit_in_c(uint32_t f) {
    if (c_defines(f)) { fw_tab_c_ = true; return; }
    const std::string t = rec_text(f);
    if (t.empty()) return say("no C for this function", true);
    append_c("\n" + t);
    say(aname(f) + " added to the C source: change it there and Build; it then replaces the firmware's version");
  }
  void hook_in_c(uint32_t a) {
    const auto h = furby::fwc::plan_hook(fwx_, a);
    if (!h.why_not.empty()) return say("can't hook " + hex6(a) + ": " + h.why_not, true);
    char t[512];
    std::snprintf(t, sizeof t,
                  "\n// runs at %06X (in %s), before \"%s\"\n"
                  "// regs[0..5] = R1 R2 R3 R4 BP SR there; whatever you change in regs is kept\n"
                  "__hook(0x%06X) void hook_%06X(u16* regs)\n{\n}\n",
                  a, aname(fwx_.owner(a)).c_str(), h.moved.empty() ? "" : h.moved[0].c_str(), a, a);
    append_c(t);
    say("hook template added to the C source (write the body, then Build)");
  }
  // C mode, right pane: the function's C (or why there is none). Returns false to show the decompiled C.
  bool c_pane(uint32_t f) {
    if (c_defines(f)) {
      ImGui::TextColored(ImVec4(0.6f, 1, 0.6f, 1), "%s is in your C source: the firmware runs that version once built.", aname(f).c_str());
      if (ImGui::SmallButton("Open the C source")) fw_tab_c_ = true;
      return true;
    }
    auto it = rec_.find(f);
    if (it == rec_.end()) {
      auto w = rec_why_.find(f);
      ImGui::TextColored(ImVec4(1, 0.75f, 0.35f, 1), "No compilable C for %s%s%s", aname(f).c_str(), w != rec_why_.end() ? ": " : "",
                         w != rec_why_.end() ? w->second.c_str() : (rec_dir_.empty() ? " (extracted/firmware/recompiled not found)" : ""));
      ImGui::TextDisabled("Hook in C (pick a line), or switch to Assembly in Settings. Decompiled reference:");
      return false;
    }
    const std::string& chk = it->second.first;
    if (chk == "equivalent") ImGui::TextColored(ImVec4(0.6f, 1, 0.6f, 1), "C, checked equivalent to the machine code on the CPU core");
    else ImGui::TextColored(ImVec4(1, 0.85f, 0.4f, 1), "C (%s)", chk.empty() ? "not checked" : chk.c_str());
    if (ImGui::SmallButton("Edit this function in C")) edit_in_c(f);
    ImGui::SameLine();
    if (ImGui::SmallButton("Hook in C at its start")) hook_in_c(f);
    ImGui::Separator();
    static std::map<uint32_t, std::string> cache;
    auto c = cache.find(f);
    if (c == cache.end()) c = cache.emplace(f, rec_text(f)).first;
    ImGui::TextUnformatted(c->second.c_str());
    return true;
  }
  void fw_csource() {
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
    ImGui::TextWrapped("C for the Furby's CPU (bonus/rom-creator.md, \"C\"). A function named F_XXXXXX (or after one of your "
                       "labels) replaces that firmware function; __hook(0xADDR) void f(u16* regs) runs at ADDR; other "
                       "functions and globals are yours. g_XXXX / io_XXXX name RAM and I/O words, F_XXXXXX calls the "
                       "firmware, far_read/far_write reach any address. Edit, then Build.");
    ImGui::PopStyleColor();
    const float h = ImGui::GetContentRegionAvail().y - 150;
    ImGui::InputTextMultiline("##csrc", csrc_buf_.data(), csrc_buf_.size(), ImVec2(-1, std::max(120.f, h)), ImGuiInputTextFlags_AllowTabInput);
    if (ImGui::Button("Build", ImVec2(100, 0))) build_c();
    ImGui::SameLine();
    const auto sec = furby::fwc::split(rom_.script);
    const bool built = sec.c_source == std::string(csrc_buf_.data());
    ImGui::TextColored(built ? ImVec4(0.6f, 1, 0.6f, 1) : ImVec4(1, 0.8f, 0.3f, 1), "%s", built ? "built into the firmware" : "changed: Build to use it");
    for (const auto& e : c_errors_) ImGui::TextColored(ImVec4(1, 0.45f, 0.35f, 1), "%s", e.c_str());
    for (const auto& n : c_notes_) ImGui::BulletText("%s", n.c_str());
    if (ImGui::CollapsingHeader("Generated assembly")) {
      ImGui::BeginChild("##cgen", ImVec2(-1, 200), ImGuiChildFlags_Borders);
      ImGui::TextUnformatted(c_generated_.c_str());
      ImGui::EndChild();
    }
  }
  bool build_c() {
    c_errors_.clear();
    c_notes_.clear();
    const std::string old = rom_.script;
    auto sec = furby::fwc::split(rom_.script);
    // plan against the firmware without the previous C build (its gotos would hide the original code)
    rom_.script = sec.assembly;
    if (!rom_.rebuild()) { c_errors_.push_back(rom_.build_error); rom_.script = old; rom_.rebuild(); return false; }
    furby::fw::Index base;
    base.build(rom_.code(), furby::RomImage::kCodeBase, furby::fw::stock_jump_tables());
    const auto b = furby::fwc::build(csrc_buf_.data(), rom_.labels, base);
    if (!b.errors.empty()) { c_errors_ = b.errors; rom_.script = old; rom_.rebuild(); return false; }
    sec.c_source = csrc_buf_.data();
    sec.generated = b.generated;
    rom_.script = furby::fwc::join(sec);
    if (!rom_.rebuild()) { c_errors_.push_back(rom_.build_error); rom_.script = old; rom_.rebuild(); return false; }
    rom_.dirty = true;
    c_notes_ = b.notes;
    c_generated_ = b.generated;
    char w[96];
    std::snprintf(w, sizeof w, "%u words of code and data placed; %u RAM words for globals", rom_.script_words, b.ram_used);
    c_notes_.push_back(w);
    script_seen_ = std::hash<std::string>()(rom_.script);
    say("C built into the firmware (Test ROM to run it)");
    return true;
  }

  void firmware_tab() {
    ensure_index();
    if (fw_goto) { go(fw_goto); fw_goto = 0; }
    if (!dec_tried_) load_decompiled();
    if (!rec_tried_) load_recompiled();
    sync_script_bufs();
    if (ImGui::BeginTabBar("##fwtabs")) {
      if (ImGui::BeginTabItem("Code", nullptr, fw_tab_code_ ? ImGuiTabItemFlags_SetSelected : 0)) { fw_code(); ImGui::EndTabItem(); }
      fw_tab_code_ = false;
      if (!fw_legacy_ && ImGui::BeginTabItem("C source", nullptr, fw_tab_c_ ? ImGuiTabItemFlags_SetSelected : 0)) { fw_csource(); ImGui::EndTabItem(); }
      fw_tab_c_ = false;
      if (ImGui::BeginTabItem("Search")) { fw_search(); ImGui::EndTabItem(); }
      if (ImGui::BeginTabItem("Data")) { fw_data(); ImGui::EndTabItem(); }
      if (ImGui::BeginTabItem("Strings")) { fw_strings(); ImGui::EndTabItem(); }
      if (fw_legacy_ && ImGui::BeginTabItem("Patch script")) { fw_script(); ImGui::EndTabItem(); }
      if (ImGui::BeginTabItem("Settings")) { fw_settings(); ImGui::EndTabItem(); }
      if (ImGui::BeginTabItem("Debug")) { fw_debug(); ImGui::EndTabItem(); }
      ImGui::EndTabBar();
    }
    fw_popups();
  }

  std::string firmware_selftest() {
    std::string fails;
    ensure_index();
    const std::string script0 = rom_.script;
    size_t in_image = 0;
    for (const auto& f : fwx_.funcs) in_image += in_code(f.first);
    if (in_image != 1656) fails += "fw index " + std::to_string(in_image) + "; ";  // (+2 call targets in the internal ROM)
    // hook at the palette loader: the two moved instructions, and the detour in the built code
    auto h = plan_hook(0x0791CD);
    if (!h.why_not.empty() || h.moved.size() != 2 || h.moved[0] != "push BP-BP to [SP]" || h.back != 0x0791CF) fails += "hook plan; ";
    hook_before_ = true;
    if (!add_script(hook_block(h, "nop\n"), "test hook")) fails += "hook build (" + msg_ + "); ";
    ensure_index();
    const uint32_t tgt = uint32_t(word(0x0791CD) & 0x3F) << 16 | word(0x0791CE);
    if ((word(0x0791CD) & 0xFFC0) != 0xFE80 || tgt < furby::unsp::kCaveStart || !fwx_.funcs.count(0x0791CD)) fails += "hook code; ";
    // the stub: nop, the moved instructions, goto back
    if (word(tgt + 1) != orig_word(0x0791CD) || word(tgt + 2) != orig_word(0x0791CE) ||
        furby::unsp::decode(code(), furby::RomImage::kCodeBase, tgt + 3).text != "goto L_0791CF")
      fails += "hook stub; ";
    // no hook on a branch
    if (plan_hook(0x05044A).why_not.empty()) fails += "hook on a branch; ";
    // range edit: the asset-table pointer immediate
    const std::string body = assemble_range(0x064A0D, 2, "ld R4 = R4, #0x7780\n");
    if (body.empty() || !add_script(".org 0x064A0D\n" + body, "test edit") || word(0x064A0E) != 0x7780) fails += "range edit; ";
    if (!assemble_range(0x064A0D, 1, "ld R4 = R4, #0x7780\n").empty()) fails += "range overflow; ";
    // data word and string
    add_script(".org 0x097766\n.dw 0x1234\n", "test data");
    if (word(0x097766) != 0x1234) fails += "data word; ";
    add_script(".org 0x0978AE\n.text \"A:\\Graphics\\LRGB.SPX\"\n", "test string");
    if (word(0x0978AE + 19) != 'X') fails += "string; ";
    // labels resolve in the script
    rom_.labels[0x08FE15] = "far_read";
    if (!add_script(".org 0x0C4F00\ncall far_read\n", "test label") || word(0x0C4F01) != 0xFE15) fails += "label in script; ";
    rom_.labels.erase(0x08FE15);
    rom_.script = script0;
    rom_.rebuild();
    std::snprintf(script_buf_.data(), script_buf_.size(), "%s", rom_.script.c_str());
    ensure_index();
    if (word(0x0791CD) != orig_word(0x0791CD) && script0.empty()) fails += "script restore; ";
    // C mode: the palette loader replaced by its recompiled C, plus a C hook elsewhere; then back
    load_recompiled();
    sync_script_bufs();
    if (rec_.size() < 800) fails += "recompiled C missing (" + std::to_string(rec_.size()) + "); ";
    csrc_buf_[0] = 0;
    edit_in_c(0x0791CD);
    hook_in_c(0x06D996);  // the palette-loading caller's first instruction
    {
      std::string src = csrc_buf_.data();
      const size_t body = src.find("void hook_06D996(u16* regs)\n{\n");
      if (body == std::string::npos) fails += "hook template; ";
      else src.insert(body + std::strlen("void hook_06D996(u16* regs)\n{\n"), "    g_6790 = g_6790 + 1;\n");
      std::snprintf(csrc_buf_.data(), csrc_buf_.size(), "%s", src.c_str());
    }
    if (!build_c()) fails += "C build (" + (c_errors_.empty() ? std::string("?") : c_errors_[0]) + "); ";
    ensure_index();
    if ((word(0x0791CD) & 0xFFC0) != 0xFE80 || (word(0x06D996) & 0xFFC0) != 0xFE80) fails += "C placement; ";
    if (furby::fwc::split(rom_.script).c_source != std::string(csrc_buf_.data())) fails += "C kept in the script; ";
    if (!c_defines(0x0791CD)) fails += "c_defines; ";
    rom_.script = script0;
    rom_.rebuild();
    sync_script_bufs();
    ensure_index();
    if (word(0x0791CD) != orig_word(0x0791CD) && script0.empty()) fails += "C restore; ";
    return fails;
  }

  void fw_settings() {
    ImGui::TextUnformatted("Edit the firmware in:");
    ImGui::SameLine();
    int mode = fw_legacy_ ? 1 : 0;
    bool ch = ImGui::RadioButton("C", &mode, 0);
    ImGui::SameLine();
    ch |= ImGui::RadioButton("Assembly (legacy)", &mode, 1);
    if (ch) { fw_legacy_ = mode == 1; save_prefs(pref_dir_); }
    ImGui::TextDisabled(fw_legacy_ ? "Raw assembly: edit instructions in place, hooks and the patch script in assembly."
                                   : "Functions as C you can edit and rebuild, hooks in C. The assembly stays visible beside it.");
    ImGui::Separator();
    bool rebuild = false;
    if (ImGui::Checkbox("Static glitch guard (catches and corrects the static glitch; bonus/mod-rom.md)", &rom_.guard)) rebuild = true;
    int secs = int(rom_.sleep_halfsec / 2);
    ImGui::SetNextItemWidth(260);
    if (ImGui::SliderInt("Sleep after (seconds without interaction)", &secs, 5, 32767, "%d s", ImGuiSliderFlags_Logarithmic)) {
      rom_.sleep_halfsec = unsigned(secs) * 2;
      rebuild = true;
    }
    ImGui::SameLine();
    if (ImGui::SmallButton("60 s (stock)")) { rom_.sleep_halfsec = 120; rebuild = true; }
    if (rebuild) {
      if (rom_.rebuild()) rom_.dirty = true;
      else say(rom_.build_error, true);
    }
    ImGui::Separator();
    const auto& c = code();
    size_t changed = 0;
    for (size_t i = 0; i < c.size(); ++i) changed += i >= rom_.original().size() || c[i] != rom_.original()[i];
    ImGui::Text("Firmware: %zu words, %zu differ from the stock image (guard, sleep and the patch script)", c.size(), changed);
    ImGui::Text("%d functions, %d instructions, %d labels, %d comments", int(fwx_.funcs.size()), int(fwx_.insns.size()),
                int(rom_.labels.size()), int(rom_.comments.size()));
    ImGui::TextDisabled("Free code space for new routines: 0x%06X-0x%06X (.cave)", furby::unsp::kCaveStart, furby::unsp::kCaveEnd);
  }

  // ---- code view
  void fw_code() {
    // toolbar
    ImGui::BeginDisabled(back_.empty());
    if (ImGui::ArrowButton("##back", ImGuiDir_Left)) { fwd_.push_back(fcur_); go(back_.back(), false); back_.pop_back(); }
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::BeginDisabled(fwd_.empty());
    if (ImGui::ArrowButton("##fwd", ImGuiDir_Right)) { back_.push_back(fcur_); go(fwd_.back(), false); fwd_.pop_back(); }
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::SetNextItemWidth(150);
    if (ImGui::InputTextWithHint("##goto", "go to (hex / label)", goto_buf_, sizeof goto_buf_, ImGuiInputTextFlags_EnterReturnsTrue)) {
      uint32_t a;
      if (parse_addr(goto_buf_, &a) && in_code(a)) go(a);
      else say(std::string("no such address or label: ") + goto_buf_, true);
    }
    ImGui::SameLine();
    const bool sel = in_code(sel_lo_) && fwx_.insns.count(sel_lo_);
    ImGui::BeginDisabled(!sel);
    if (fw_legacy_) {
      if (ImGui::Button("Edit selection...")) open_edit();
      ImGui::SameLine();
      if (ImGui::Button("Hook here...")) open_hook();
    } else {
      const uint32_t f = fwx_.owner(sel_lo_);
      ImGui::BeginDisabled(!rec_.count(f) || c_defines(f));
      if (ImGui::Button("Edit function in C")) edit_in_c(f);
      ImGui::EndDisabled();
      ImGui::SameLine();
      if (ImGui::Button("Hook in C here")) hook_in_c(sel_lo_);
    }
    ImGui::SameLine();
    if (ImGui::Button("Label / comment...")) {
      const auto l = rom_.labels.find(sel_lo_);
      const auto c = rom_.comments.find(sel_lo_);
      std::snprintf(label_buf_, sizeof label_buf_, "%s", l == rom_.labels.end() ? "" : l->second.c_str());
      std::snprintf(comment_buf_, sizeof comment_buf_, "%s", c == rom_.comments.end() ? "" : c->second.c_str());
      ImGui::OpenPopup("##labelpop");
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::Checkbox(fw_legacy_ ? "Decompiled C" : "C", &show_c_);
    if (ImGui::BeginPopup("##labelpop")) {
      ImGui::Text("%06X", sel_lo_);
      ImGui::SetNextItemWidth(260);
      ImGui::InputTextWithHint("label", "e.g. play_sound (letters, digits, _)", label_buf_, sizeof label_buf_);
      ImGui::SetNextItemWidth(260);
      ImGui::InputTextWithHint("comment", "a note shown beside the line", comment_buf_, sizeof comment_buf_);
      if (ImGui::Button("Set")) {
        std::string l = label_buf_;
        bool ok = true;
        for (char ch : l) ok &= std::isalnum(static_cast<unsigned char>(ch)) || ch == '_';
        if (!l.empty() && std::isdigit(static_cast<unsigned char>(l[0]))) ok = false;
        for (const auto& [a, n] : rom_.labels) ok &= !(n == l && a != sel_lo_);
        if (!ok) {
          say("a label is letters, digits and _, starts with a letter, and is unique", true);
        } else {
          if (l.empty()) rom_.labels.erase(sel_lo_); else rom_.labels[sel_lo_] = l;
          std::string c = comment_buf_;
          for (auto& ch : c) if (ch == '\n' || ch == '\r') ch = ' ';
          if (c.empty()) rom_.comments.erase(sel_lo_); else rom_.comments[sel_lo_] = c;
          rom_.dirty = true;
          ImGui::CloseCurrentPopup();
        }
      }
      ImGui::TextDisabled("Labels work in the patch script too (call play_sound).");
      ImGui::EndPopup();
    }
    const float H = ImGui::GetContentRegionAvail().y;
    // functions
    ImGui::BeginChild("##funcs", ImVec2(230, H), ImGuiChildFlags_Borders);
    ImGui::SetNextItemWidth(-1);
    ImGui::InputTextWithHint("##ff", "filter functions", ffilter_, sizeof ffilter_);
    std::vector<uint32_t> fl;
    for (const auto& [e, why] : fwx_.funcs) {
      if (!in_code(e)) continue;
      if (ffilter_[0] && aname(e).find(ffilter_) == std::string::npos) {
        char b[16];
        std::snprintf(b, sizeof b, "%06X", e);
        if (!std::strstr(b, ffilter_)) continue;
      }
      fl.push_back(e);
    }
    const uint32_t own = fwx_.insns.count(fcur_) ? fwx_.owner(fcur_) : 0;
    ImGuiListClipper lc;
    lc.Begin(int(fl.size()));
    while (lc.Step())
      for (int i = lc.DisplayStart; i < lc.DisplayEnd; ++i) {
        const uint32_t e = fl[size_t(i)];
        std::string t = aname(e);
        if (rom_.labels.count(e)) {
          char b[16];
          std::snprintf(b, sizeof b, "  %06X", e);
          t += b;
        }
        if (fw_legacy_) {
          if (dec_bad_.count(e)) t += "  *";
        } else {
          auto rc = rec_.find(e);
          if (c_defines(e)) t += "  [yours]";
          else if (rc != rec_.end()) t += rc->second.first == "equivalent" ? "  C=" : "  C";
        }
        if (ImGui::Selectable(t.c_str(), e == own)) go(e);
        if (ImGui::IsItemHovered()) info_ = aname(e) + ": " + fwx_.funcs.at(e) + (dec_bad_.count(e) ? " (a decompiled block is unverified)" : "");
      }
    ImGui::EndChild();
    ImGui::SameLine();
    ImGui::BeginGroup();
    // disassembly of the function holding fcur_ (or a raw window if it isn't code)
    const float cw = show_c_ ? (ImGui::GetContentRegionAvail().x - 8) * 0.55f : 0.f;
    ImGui::BeginChild("##dis", ImVec2(cw, H * 0.72f), ImGuiChildFlags_Borders);
    std::vector<uint32_t> lines;
    if (own && fwx_.insns.count(fcur_)) {
      const uint32_t end = fwx_.function_end(own);
      for (auto it = fwx_.insns.lower_bound(own); it != fwx_.insns.end() && it->first < end; ++it) lines.push_back(it->first);
    } else {
      uint32_t a = fcur_;
      for (int i = 0; i < 64 && in_code(a); ++i) {
        lines.push_back(a);
        a += furby::unsp::decode(code(), furby::RomImage::kCodeBase, a).size;
      }
    }
    const uint32_t pc = (current_host_ && current_host_->m && current_host_->debug.paused) ? current_host_->m->soc.cpu().pc22() : 0;
    for (uint32_t a : lines) {
      auto it = fwx_.insns.find(a);
      const furby::unsp::Insn ins = it != fwx_.insns.end() ? it->second : furby::unsp::decode(code(), furby::RomImage::kCodeBase, a);
      if (fwx_.funcs.count(a) || fwx_.refs.count(a) || rom_.labels.count(a))
        ImGui::TextColored(fwx_.funcs.count(a) ? ImVec4(0.75f, 0.6f, 1, 1) : ImVec4(0.55f, 0.75f, 1, 1), "%s:", aname(a).c_str());
      char words[32] = "";
      bool patched = false;
      for (unsigned k = 0; k < ins.size; ++k) {
        std::snprintf(words + std::strlen(words), sizeof words - std::strlen(words), "%04X ", word(a + k));
        patched |= word(a + k) != orig_word(a + k);
      }
      std::string text = pretty(ins.text);
      auto cm = rom_.comments.find(a);
      if (cm != rom_.comments.end()) text += "   ; " + cm->second;
      char line[512];
      const bool bp = current_host_ && current_host_->debug.breakpoints.count(a);
      std::snprintf(line, sizeof line, "%s%s %06X  %-15s %s", bp ? "o" : " ", a == pc ? ">" : " ", a, words, text.c_str());
      if (patched) ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1, 0.7f, 0.35f, 1));
      else if (a == pc) ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.5f, 1, 0.5f, 1));
      const bool selected = a >= sel_lo_ && a <= sel_hi_;
      if (ImGui::Selectable(line, selected, ImGuiSelectableFlags_AllowDoubleClick)) {
        if (ImGui::GetIO().KeyShift) { sel_lo_ = std::min(sel_lo_, a); sel_hi_ = std::max(sel_hi_, a); }
        else sel_lo_ = sel_hi_ = a;
        fcur_ = a;
        if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left) && !ins.targets.empty() && in_code(ins.targets[0])) go(ins.targets[0]);
      }
      if (patched || a == pc) ImGui::PopStyleColor();
      if (fw_scroll_ && a == fcur_) { ImGui::SetScrollHereY(0.3f); fw_scroll_ = false; }
      if (ImGui::IsItemHovered()) info_ = patched ? "changed from the stock firmware (stock: " + pretty(furby::unsp::decode(rom_.original(), furby::RomImage::kCodeBase, a).text) + ")" : "";
      if (ImGui::BeginPopupContextItem()) {
        sel_lo_ = std::min(sel_lo_, a);
        if (a > sel_hi_ || a < sel_lo_) sel_lo_ = sel_hi_ = a;
        if (!ins.targets.empty() && ImGui::MenuItem(("Go to " + aname(ins.targets[0])).c_str())) go(ins.targets[0]);
        if (ImGui::MenuItem("Edit selection...")) open_edit();
        if (fw_legacy_ && ImGui::MenuItem("Hook here...")) { sel_lo_ = sel_hi_ = a; open_hook(); }
        if (!fw_legacy_ && ImGui::MenuItem("Hook in C here")) hook_in_c(a);
        if (current_host_) {
          auto& B = current_host_->debug.breakpoints;
          if (ImGui::MenuItem(B.count(a) ? "Remove breakpoint" : "Breakpoint here")) { if (B.count(a)) B.erase(a); else B.insert(a); }
          if (current_host_->m && ImGui::MenuItem("Run to here")) { current_host_->debug.run_to = a; current_host_->debug.paused = false; }
        }
        if (ImGui::MenuItem("Copy address")) { char b[16]; std::snprintf(b, sizeof b, "%06X", a); ImGui::SetClipboardText(b); }
        ImGui::EndPopup();
      }
    }
    ImGui::EndChild();
    if (show_c_) {
      ImGui::SameLine();
      ImGui::BeginChild("##c", ImVec2(0, H * 0.72f), ImGuiChildFlags_Borders, ImGuiWindowFlags_HorizontalScrollbar);
      auto it = dec_.find(own);
      if (!fw_legacy_ && c_pane(own)) {
        // (the function's compilable C)
      } else if (dec_dir_.empty()) ImGui::TextDisabled("No decompiled firmware found (extracted/firmware/decompiled).");
      else if (it == dec_.end()) ImGui::TextDisabled("No decompiled C for %06X.", own);
      else {
        ImGui::TextDisabled("Decompiled stock firmware (reference: your edits are not in it)%s", dec_bad_.count(own) ? "" : "");
        if (dec_bad_.count(own)) ImGui::TextColored(ImVec4(1, 0.7f, 0.3f, 1), "A block of this function did not verify: trust the disassembly there.");
        ImGui::TextUnformatted(it->second.c_str());
      }
      ImGui::EndChild();
    }
    // cross-references
    ImGui::BeginChild("##xref", ImVec2(0, 0), ImGuiChildFlags_Borders);
    auto show_refs = [&](uint32_t t, const char* what) {
      auto r = fwx_.refs.find(t);
      if (r == fwx_.refs.end()) return;
      ImGui::Text("%s %s (%d):", aname(t).c_str(), what, int(r->second.size()));
      int k = 0;
      for (uint32_t f : r->second) {
        if (k++ % 4) ImGui::SameLine();
        char b[96];
        std::snprintf(b, sizeof b, "%s+%X##%06X", aname(fwx_.owner(f)).c_str(), f - fwx_.owner(f), f);
        if (ImGui::SmallButton(b)) go(f);
      }
    };
    show_refs(own, "is called / jumped to from");
    if (sel_lo_ != own) show_refs(sel_lo_, "is reached from");
    auto cl = fwx_.calls.find(own);
    if (cl != fwx_.calls.end()) {
      ImGui::Text("%s calls (%d):", aname(own).c_str(), int(cl->second.size()));
      int k = 0;
      for (uint32_t t : cl->second) {
        if (k++ % 5) ImGui::SameLine();
        if (ImGui::SmallButton((aname(t) + "##c" + std::to_string(t)).c_str())) go(t);
      }
    }
    ImGui::EndChild();
    ImGui::EndGroup();
  }

  // ---- edit a range of instructions in place
  void open_edit() {
    std::string t;
    uint32_t a = sel_lo_;
    unsigned words = 0;
    while (a <= sel_hi_ && in_code(a)) {
      const auto ins = furby::unsp::decode(code(), furby::RomImage::kCodeBase, a);
      t += ins.text + "\n";
      a += ins.size;
      words += ins.size;
    }
    sel_hi_ = a - 1;
    std::snprintf(edit_buf_.data(), edit_buf_.size(), "%s", t.c_str());
    edit_err_.clear();
    dlg_edit_ = true;
  }
  // Assembles `src` at lo; must fit in `words`. Returns the script block (or "" + edit_err_).
  std::string assemble_range(uint32_t lo, unsigned words, const std::string& src) {
    std::map<std::string, uint32_t> names;
    for (const auto& [a, n] : rom_.labels) names[n] = a;
    std::istringstream in(src);
    std::string line, block;
    uint32_t pc = lo;
    unsigned used = 0;
    int no = 0;
    while (std::getline(in, line)) {
      ++no;
      const size_t sc = line.find(';');
      std::string s = sc == std::string::npos ? line : line.substr(0, sc);
      while (!s.empty() && std::isspace(static_cast<unsigned char>(s.back()))) s.pop_back();
      while (!s.empty() && std::isspace(static_cast<unsigned char>(s.front()))) s.erase(s.begin());
      if (s.empty()) continue;
      std::vector<uint16_t> w;
      std::string err;
      if (!furby::unsp::assemble(s, pc, names, &w, &err)) return edit_err_ = "line " + std::to_string(no) + ": " + err, "";
      pc += uint32_t(w.size());
      used += unsigned(w.size());
      block += s + "\n";
    }
    if (used > words) return edit_err_ = "needs " + std::to_string(used) + " words; the selection has " + std::to_string(words) + " (use Hook here for longer code)", "";
    for (unsigned k = used; k < words; ++k) block += "nop\n";
    return block;
  }

  // ---- hooks: "goto" into new code in the cave, the displaced instructions re-run there, "goto" back.
  // (goto, not call: the stack and the flags stay exactly as the original code left them.)
  struct HookPlan {
    uint32_t at = 0, back = 0;
    unsigned words = 0;
    std::vector<std::string> moved;
    std::string why_not;
  };
  HookPlan plan_hook(uint32_t at) const {
    HookPlan h;
    h.at = at;
    if (!fwx_.insns.count(at)) return h.why_not = "not a decoded instruction", h;
    const uint32_t own = fwx_.owner(at), end = own ? fwx_.function_end(own) : at + 8;
    uint32_t a = at;
    while (h.words < 2) {  // "goto L_xxxxxx" is 2 words
      auto it = fwx_.insns.find(a);
      if (it == fwx_.insns.end() || a >= end) return h.why_not = "the function ends before 2 words of instructions", h;
      const auto& ins = it->second;
      if (ins.flow != furby::unsp::Insn::Next && ins.flow != furby::unsp::Insn::Call)
        return h.why_not = "\"" + ins.text + "\" changes the flow (branch / jump / return): hook one instruction earlier or later", h;
      if (ins.text.find("PC") != std::string::npos) return h.why_not = "\"" + ins.text + "\" uses PC, so it can't run from elsewhere", h;
      if (a != at && fwx_.refs.count(a)) return h.why_not = "code elsewhere jumps to " + aname(a) + ", inside the 2 words a hook needs", h;
      h.moved.push_back(ins.text);
      h.words += ins.size;
      a += ins.size;
    }
    h.back = a;
    return h;
  }
  void open_hook() {
    const auto h = plan_hook(sel_lo_);
    hook_err_ = h.why_not;
    std::snprintf(hook_buf_.data(), hook_buf_.size(), "%s",
                  "; your code. Save the registers you change; flags are yours to change only if the moved\n"
                  "; instructions set them again. Example: count how often this runs in RAM word 0x6780\n"
                  "; (0x6780-0x67FF: never touched by the firmware in emulation, above its variables, below its stack)\n"
                  "push R1-R1 to [SP]\n"
                  "ld R1 = R1, [0x6780]\n"
                  "add R1, #1\n"
                  "st R1, [0x6780]\n"
                  "pop R1-R1 from [SP]\n");
    dlg_hook_ = true;
  }
  std::string hook_block(const HookPlan& h, const std::string& user) const {
    char nm[32];
    std::snprintf(nm, sizeof nm, "hook_%06X", h.at);
    std::string b = "; hook at " + hex6(h.at) + " (moved:";
    for (const auto& m : h.moved) b += " \"" + m + "\"";
    b += ")\n.org " + hex6(h.at) + "\ngoto " + nm + "\n";
    for (unsigned k = 2; k < h.words; ++k) b += "nop\n";
    b += ".cave\n" + std::string(nm) + ":\n";
    std::string moved;
    for (const auto& m : h.moved) moved += m + "\n";
    if (!hook_before_) b += moved;
    b += user;
    if (!b.empty() && b.back() != '\n') b += "\n";
    if (hook_before_) b += moved;
    char back[32];
    std::snprintf(back, sizeof back, "goto L_%06X\n", h.back);
    return b + back;
  }

  void fw_popups() {
    if (dlg_edit_) { ImGui::OpenPopup("Edit instructions"); dlg_edit_ = false; }
    if (dlg_hook_) { ImGui::OpenPopup("Hook"); dlg_hook_ = false; }
    if (ImGui::BeginPopupModal("Edit instructions", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
      const unsigned words = sel_hi_ + 1 - sel_lo_;
      ImGui::Text("%06X-%06X (%u words). New code must fit; the rest becomes nop.", sel_lo_, sel_hi_, words);
      ImGui::InputTextMultiline("##eb", edit_buf_.data(), edit_buf_.size(), ImVec2(560, 220), ImGuiInputTextFlags_AllowTabInput);
      ImGui::TextDisabled("Disassembler syntax; targets as F_/L_ADDR or your labels.");
      if (!edit_err_.empty()) ImGui::TextColored(ImVec4(1, 0.45f, 0.35f, 1), "%s", edit_err_.c_str());
      if (ImGui::Button("Assemble", ImVec2(110, 0))) {
        edit_err_.clear();
        const std::string body = assemble_range(sel_lo_, words, edit_buf_.data());
        if (!body.empty() && add_script("; edit at " + hex6(sel_lo_) + "\n.org " + hex6(sel_lo_) + "\n" + body, "edited " + hex6(sel_lo_)))
          ImGui::CloseCurrentPopup();
      }
      ImGui::SameLine();
      if (ImGui::Button("Cancel", ImVec2(110, 0))) ImGui::CloseCurrentPopup();
      ImGui::EndPopup();
    }
    if (ImGui::BeginPopupModal("Hook", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
      const auto h = plan_hook(sel_lo_);
      ImGui::Text("Run new code at %06X (in %s).", sel_lo_, aname(fwx_.owner(sel_lo_)).c_str());
      if (!h.why_not.empty()) {
        ImGui::TextColored(ImVec4(1, 0.45f, 0.35f, 1), "Can't hook here: %s", h.why_not.c_str());
      } else {
        ImGui::TextDisabled("The firmware jumps (goto) to your code, which ends with the %d moved instruction%s and a goto\n"
                           "back to %06X. Registers, flags and the stack are exactly as the firmware left them.",
                           int(h.moved.size()), h.moved.size() == 1 ? "" : "s", h.back);
        for (const auto& m : h.moved) ImGui::BulletText("%s", m.c_str());
        ImGui::RadioButton("my code runs before the moved instructions", &hook_before_int_, 1);
        ImGui::SameLine();
        ImGui::RadioButton("after", &hook_before_int_, 0);
        hook_before_ = hook_before_int_ != 0;
        ImGui::InputTextMultiline("##hb", hook_buf_.data(), hook_buf_.size(), ImVec2(560, 200), ImGuiInputTextFlags_AllowTabInput);
        if (!hook_err_.empty()) ImGui::TextColored(ImVec4(1, 0.45f, 0.35f, 1), "%s", hook_err_.c_str());
        if (ImGui::Button("Insert hook", ImVec2(110, 0))) {
          if (add_script(hook_block(h, hook_buf_.data()), "hook at " + hex6(h.at))) ImGui::CloseCurrentPopup();
          else hook_err_ = msg_;
        }
        ImGui::SameLine();
      }
      if (ImGui::Button("Close", ImVec2(110, 0))) ImGui::CloseCurrentPopup();
      ImGui::EndPopup();
    }
  }
  int hook_before_int_ = 1;
  RomEditorHost* current_host_ = nullptr;

  // ---- search
  void fw_search() {
    ImGui::RadioButton("instruction text", &search_kind_, 0);
    ImGui::SameLine();
    ImGui::RadioButton("constant / address (hex)", &search_kind_, 1);
    ImGui::SetNextItemWidth(300);
    const bool go_now = ImGui::InputTextWithHint("##s", search_kind_ ? "e.g. 7766 or 0x5403" : "e.g. call F_08FE15, io_703A, BP+5",
                                                 search_buf_, sizeof search_buf_, ImGuiInputTextFlags_EnterReturnsTrue);
    ImGui::SameLine();
    if (ImGui::Button("Search") || go_now) {
      search_hits_.clear();
      std::string q = search_buf_;
      std::string hx;
      if (search_kind_) {
        uint32_t v;
        if (!parse_addr(q.c_str(), &v)) { say("not a hex number or label", true); return; }
        char b[16];
        std::snprintf(b, sizeof b, "%04X", v & 0xFFFF);
        hx = b;
      }
      for (const auto& [a, ins] : fwx_.insns) {
        const std::string t = ins.text;
        bool hit;
        if (search_kind_) {
          hit = t.find(hx) != std::string::npos;  // immediates (#0x7766), [0x5403], F_/L_ targets (L_097766)
        } else {
          hit = pretty(t).find(q) != std::string::npos || t.find(q) != std::string::npos;
        }
        if (hit) search_hits_.push_back(a);
        if (search_hits_.size() >= 5000) break;
      }
      say(std::to_string(search_hits_.size()) + " hits");
    }
    ImGui::BeginChild("##hits", ImVec2(0, 0), ImGuiChildFlags_Borders);
    ImGuiListClipper lc;
    lc.Begin(int(search_hits_.size()));
    while (lc.Step())
      for (int i = lc.DisplayStart; i < lc.DisplayEnd; ++i) {
        const uint32_t a = search_hits_[size_t(i)];
        const auto& ins = fwx_.insns.at(a);
        char l[400];
        std::snprintf(l, sizeof l, "%06X  %-24s %s", a, (aname(fwx_.owner(a)) + "+" + std::to_string(a - fwx_.owner(a))).c_str(), pretty(ins.text).c_str());
        if (ImGui::Selectable(l)) { go(a); fw_tab_code_ = true; }
      }
    ImGui::EndChild();
  }
  bool fw_tab_code_ = false;

  // ---- data words
  void fw_data() {
    ImGui::SetNextItemWidth(140);
    char ab[16];
    std::snprintf(ab, sizeof ab, "%06X", data_addr_);
    if (ImGui::InputText("address (hex)", ab, sizeof ab, ImGuiInputTextFlags_CharsHexadecimal | ImGuiInputTextFlags_EnterReturnsTrue))
      data_addr_ = uint32_t(std::strtoul(ab, nullptr, 16)) & ~7u;
    ImGui::SameLine();
    if (ImGui::Button("-0x100")) data_addr_ -= 0x100;
    ImGui::SameLine();
    if (ImGui::Button("+0x100")) data_addr_ += 0x100;
    ImGui::SameLine();
    ImGui::TextDisabled("click a word to change it; orange = differs from stock; one character per word in text");
    ImGui::BeginChild("##hex", ImVec2(0, 0), ImGuiChildFlags_Borders);
    for (int r = 0; r < 48; ++r) {
      const uint32_t a = data_addr_ + uint32_t(r) * 8;
      if (!in_code(a)) break;
      ImGui::Text("%06X ", a);
      for (int k = 0; k < 8; ++k) {
        const uint32_t w = a + uint32_t(k);
        ImGui::SameLine();
        if (!in_code(w)) break;
        char t[24];
        std::snprintf(t, sizeof t, "%04X##w%06X", word(w), w);
        const bool chg = word(w) != orig_word(w);
        if (chg) ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1, 0.7f, 0.35f, 1));
        if (ImGui::Selectable(t, data_edit_ == w, 0, ImVec2(38, 0))) {
          data_edit_ = w;
          std::snprintf(data_hex_, sizeof data_hex_, "%04X", word(w));
          ImGui::OpenPopup("##dw");
        }
        if (chg) ImGui::PopStyleColor();
        if (ImGui::IsItemHovered()) {
          char b[96];
          std::snprintf(b, sizeof b, "%06X: %04X (%d)%s", w, word(w), int(int16_t(word(w))), fwx_.insns.count(w) ? "  - an instruction starts here" : "");
          info_ = b;
        }
      }
      std::string asc;
      for (int k = 0; k < 8; ++k) { const uint16_t v = word(a + uint32_t(k)); asc += (v >= 0x20 && v < 0x7F) ? char(v) : '.'; }
      ImGui::SameLine();
      ImGui::TextDisabled(" %s", asc.c_str());
    }
    if (ImGui::BeginPopup("##dw")) {
      ImGui::Text("%06X", data_edit_);
      ImGui::SetNextItemWidth(100);
      if (ImGui::IsWindowAppearing()) ImGui::SetKeyboardFocusHere();
      const bool enter = ImGui::InputText("##dh", data_hex_, sizeof data_hex_, ImGuiInputTextFlags_CharsHexadecimal | ImGuiInputTextFlags_EnterReturnsTrue);
      if (enter || ImGui::Button("Set")) {
        char b[96];
        std::snprintf(b, sizeof b, ".org 0x%06X\n.dw 0x%04X\n", data_edit_, unsigned(std::strtoul(data_hex_, nullptr, 16)) & 0xFFFF);
        add_script(b, "data word " + hex6(data_edit_));
        ImGui::CloseCurrentPopup();
      }
      ImGui::EndPopup();
    }
    ImGui::EndChild();
  }

  // ---- strings
  void fw_strings() {
    ImGui::SetNextItemWidth(240);
    ImGui::InputTextWithHint("##sf", "filter", strfilter_, sizeof strfilter_);
    ImGui::SameLine();
    ImGui::TextDisabled("%d text strings (one character per word, 0-terminated)", int(strs_.size()));
    ImGui::BeginChild("##strs", ImVec2(0, -70), ImGuiChildFlags_Borders);
    for (int i = 0; i < int(strs_.size()); ++i) {
      const auto& [a, s] = strs_[size_t(i)];
      if (strfilter_[0] && s.find(strfilter_) == std::string::npos) continue;
      char l[320];
      std::snprintf(l, sizeof l, "%06X  %s", a, s.c_str());
      if (ImGui::Selectable(l, str_sel_ == i)) {
        str_sel_ = i;
        std::snprintf(str_buf_, sizeof str_buf_, "%s", s.c_str());
      }
    }
    ImGui::EndChild();
    if (str_sel_ < 0 || str_sel_ >= int(strs_.size())) return (void)ImGui::TextDisabled("select a string to change it");
    const auto& [a, s] = strs_[size_t(str_sel_)];
    ImGui::Text("%06X (%d characters max)", a, int(s.size()));
    ImGui::SetNextItemWidth(-120);
    ImGui::InputText("##se", str_buf_, std::min(sizeof str_buf_, s.size() + 1));
    ImGui::SameLine();
    if (ImGui::Button("Set", ImVec2(100, 0))) {
      std::string t = str_buf_;
      if (t.find('"') != std::string::npos) return say("no \" in strings, please", true);
      add_script(".org " + hex6(a) + "\n.text \"" + t + "\"\n", "string at " + hex6(a));
    }
  }

  // ---- patch script
  void fw_script() {
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
    ImGui::TextWrapped("Everything changed in the firmware lives here: edits, hooks, data and strings append to it. "
                       ".org ADDR places code; .cave continues in the free area; label:  .dw 0x1234, 5  .text \"HI\"  "
                       "{label} {label:hi}  ; comment. Your labels from the Code view work too.");
    ImGui::PopStyleColor();
    ImGui::InputTextMultiline("##script", script_buf_.data(), script_buf_.size(), ImVec2(-1, ImGui::GetContentRegionAvail().y - 120),
                              ImGuiInputTextFlags_AllowTabInput);
    if (ImGui::Button("Build")) {
      const std::string old = rom_.script;
      auto sec = furby::fwc::split(rom_.script);
      sec.assembly = script_buf_.data();
      rom_.script = furby::fwc::join(sec);
      if (rom_.rebuild()) { rom_.dirty = true; say("built: " + std::to_string(rom_.script_words) + " words placed by the script"); }
      else { say(rom_.build_error, true); rom_.script = old; rom_.rebuild(); }
    }
    ImGui::SameLine();
    ImGui::TextDisabled("%u words placed", rom_.script_words);
    // .org places, clickable
    ImGui::TextDisabled("Places:");
    std::istringstream in(rom_.script);
    std::string l;
    int k = 0;
    while (std::getline(in, l)) {
      if (l.rfind(".org ", 0) != 0) continue;
      const uint32_t a = uint32_t(std::strtoul(l.c_str() + 5, nullptr, 0));
      if (k++ % 8) ImGui::SameLine();
      char b[32];
      std::snprintf(b, sizeof b, "%06X##org%d", a, k);
      if (ImGui::SmallButton(b)) go(a);
    }
  }

  // ---- debug (test emulator)
  void fw_debug() {
    RomEditorHost* h = current_host_;
    if (!h || !h->m) return (void)ImGui::TextDisabled("Start a test (F5) to debug the firmware as it runs.");
    auto& D = h->debug;
    auto& cpu = h->m->soc.cpu();
    if (ImGui::Button(D.paused ? "Run" : "Pause", ImVec2(80, 0))) { D.paused = !D.paused; if (D.paused) D.reason = "paused"; }
    ImGui::SameLine();
    ImGui::BeginDisabled(!D.paused);
    if (ImGui::Button("Step", ImVec2(80, 0))) D.step = 1;
    ImGui::SameLine();
    if (ImGui::Button("Step over", ImVec2(90, 0))) {
      const auto ins = furby::unsp::decode(code(), furby::RomImage::kCodeBase, cpu.pc22());
      if (ins.flow == furby::unsp::Insn::Call) { D.run_to = cpu.pc22() + ins.size; D.paused = false; }
      else D.step = 1;
    }
    ImGui::SameLine();
    if (ImGui::Button("Show PC", ImVec2(90, 0))) go(cpu.pc22());
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::TextColored(D.paused ? ImVec4(1, 0.8f, 0.3f, 1) : ImVec4(0.6f, 1, 0.6f, 1), "%s", D.paused ? D.reason.c_str() : "running");
    using U = furby::Unsp;
    const uint16_t sr = cpu.reg(U::SR);
    ImGui::Text("PC %06X  (%s+%X)", cpu.pc22(), aname(fwx_.owner(cpu.pc22())).c_str(), cpu.pc22() - fwx_.owner(cpu.pc22()));
    ImGui::Text("R1 %04X  R2 %04X  R3 %04X  R4 %04X   SP %04X  BP %04X   SR %04X (DS %02X  %c%c%c%c)", cpu.reg(U::R1), cpu.reg(U::R2),
                cpu.reg(U::R3), cpu.reg(U::R4), cpu.reg(U::SP), cpu.reg(U::BP), sr, sr >> 10, (sr & 0x200) ? 'N' : 'n',
                (sr & 0x100) ? 'Z' : 'z', (sr & 0x80) ? 'S' : 's', (sr & 0x40) ? 'C' : 'c');
    ImGui::Text("R8 %04X  R9 %04X  R10 %04X  R11 %04X  R12 %04X  R13 %04X  R14 %04X  R15 %04X   FR %04X", cpu.reg(U::R8), cpu.reg(U::R9),
                cpu.reg(U::R10), cpu.reg(U::R11), cpu.reg(U::R12), cpu.reg(U::R13), cpu.reg(U::R14), cpu.reg(U::R15), cpu.fr());
    ImGui::Separator();
    // breakpoints
    ImGui::Text("Breakpoints (right click a line in Code); emulation runs slower while any are set");
    uint32_t rm = 0;
    for (uint32_t b : D.breakpoints) {
      ImGui::SameLine();
      char t[64];
      std::snprintf(t, sizeof t, "%06X x##bp%06X", b, b);
      if (ImGui::SmallButton(t)) rm = b;
    }
    if (rm) D.breakpoints.erase(rm);
    // watches (internal RAM words)
    ImGui::SetNextItemWidth(120);
    if (ImGui::InputTextWithHint("##w", "watch RAM (hex)", watch_buf_, sizeof watch_buf_, ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_CharsHexadecimal)) {
      const uint32_t a = uint32_t(std::strtoul(watch_buf_, nullptr, 16));
      if (a < 0x7000) watches_.push_back(a);
      else say("watches are for internal RAM (0000-6FFF)", true);
      watch_buf_[0] = 0;
    }
    for (size_t i = 0; i < watches_.size(); ++i) {
      const uint16_t v = h->m->soc.bus().read(watches_[i]);
      if (i % 4) ImGui::SameLine();
      char t[64];
      std::snprintf(t, sizeof t, "g_%04X = %04X (%d)##wt%zu", watches_[i], v, int(int16_t(v)), i);
      if (ImGui::SmallButton(t)) { mem_addr_ = watches_[i] & ~7u; }
      if (ImGui::IsItemClicked(ImGuiMouseButton_Right)) { watches_.erase(watches_.begin() + std::ptrdiff_t(i)); break; }
    }
    ImGui::Separator();
    // memory (internal RAM), editable
    ImGui::SetNextItemWidth(100);
    char mb[16];
    std::snprintf(mb, sizeof mb, "%04X", mem_addr_);
    if (ImGui::InputText("RAM at", mb, sizeof mb, ImGuiInputTextFlags_CharsHexadecimal | ImGuiInputTextFlags_EnterReturnsTrue))
      mem_addr_ = uint32_t(std::strtoul(mb, nullptr, 16)) & 0x6FF8;
    ImGui::SameLine();
    ImGui::TextDisabled("click a word to change it (live)");
    ImGui::BeginChild("##ram", ImVec2(0, 0), ImGuiChildFlags_Borders);
    for (int r = 0; r < 32; ++r) {
      const uint32_t a = mem_addr_ + uint32_t(r) * 8;
      if (a >= 0x7000) break;
      ImGui::Text("%04X ", a);
      for (int k = 0; k < 8; ++k) {
        ImGui::SameLine();
        const uint32_t w = a + uint32_t(k);
        char t[24];
        std::snprintf(t, sizeof t, "%04X##m%04X", h->m->soc.bus().read(w), w);
        if (ImGui::Selectable(t, false, 0, ImVec2(38, 0))) {
          data_edit_ = w;
          std::snprintf(data_hex_, sizeof data_hex_, "%04X", h->m->soc.bus().read(w));
          ImGui::OpenPopup("##mw");
        }
      }
    }
    if (ImGui::BeginPopup("##mw")) {
      ImGui::Text("RAM %04X", data_edit_);
      ImGui::SetNextItemWidth(100);
      if (ImGui::IsWindowAppearing()) ImGui::SetKeyboardFocusHere();
      if (ImGui::InputText("##mh", data_hex_, sizeof data_hex_, ImGuiInputTextFlags_CharsHexadecimal | ImGuiInputTextFlags_EnterReturnsTrue)) {
        h->m->soc.bus().write(data_edit_, uint16_t(std::strtoul(data_hex_, nullptr, 16)));
        ImGui::CloseCurrentPopup();
      }
      ImGui::EndPopup();
    }
    ImGui::EndChild();
  }

  // ---------------------------------------------------------------- files
  // ---------------------------------------------------------------- audio
  // .AMF sound files: chained G.722.1 clips (furby/amf_audio.h). A replacement keeps the clip's length (so
  // every offset and index in the file stays valid): longer audio is cut, shorter is padded with silence.
  std::vector<std::string> amfs_;
  int amf_sel_ = 0, aclip_ = 0, clip_key_ = -1;
  std::string amf_loaded_;
  std::vector<furby::amf::Clip> clips_;
  std::map<std::string, std::vector<furby::amf::Clip>> clip_cache_;
  std::vector<int16_t> pcm_;                                   // decoded selected clip
  std::map<std::pair<std::string, int>, std::vector<uint8_t>> clip_backup_;  // first-edit originals
  std::map<std::string, std::set<uint32_t>> heard_;            // Identify sound: file -> clips read
  bool listening_ = false, only_heard_ = false, normalize_ = true;
  float import_gain_ = 1.0f;
  char wav_path_[512] = "", clip_filter_[32] = "";
  SDL_AudioDeviceID play_dev_ = 0;
  uint32_t play_total_ = 0;

  const std::vector<furby::amf::Clip>& clips_for(const std::string& f) {
    auto it = clip_cache_.find(f);
    if (it != clip_cache_.end()) return it->second;
    std::vector<uint8_t> d;
    std::string err;
    std::vector<furby::amf::Clip> c;
    if (rom_.read(f, &d, &err)) c = furby::amf::scan(d);
    return clip_cache_[f] = std::move(c);
  }
  std::string amf_file() const { return amfs_.empty() ? "" : amfs_[size_t(std::clamp(amf_sel_, 0, int(amfs_.size()) - 1))]; }
  void stop_audio() {
    if (play_dev_) SDL_ClearQueuedAudio(play_dev_);
  }
  void play(const std::vector<int16_t>& pcm) {
    if (!SDL_WasInit(SDL_INIT_AUDIO)) return say("no audio output (SDL audio not initialised)", true);
    if (!play_dev_) {
      SDL_AudioSpec want{}, have{};
      want.freq = int(furby::amf::kRate);
      want.format = AUDIO_S16SYS;
      want.channels = 1;
      want.samples = 512;
      play_dev_ = SDL_OpenAudioDevice(nullptr, 0, &want, &have, 0);
      if (!play_dev_) return say(std::string("can't open audio output: ") + SDL_GetError(), true);
      SDL_PauseAudioDevice(play_dev_, 0);
    }
    SDL_ClearQueuedAudio(play_dev_);
    SDL_QueueAudio(play_dev_, pcm.data(), Uint32(pcm.size() * 2));
    play_total_ = uint32_t(pcm.size() * 2);
  }
  bool load_clip() {
    const auto& cl = clips_for(amf_file());
    clip_key_ = amf_sel_ * 100000 + aclip_;
    pcm_.clear();
    if (aclip_ < 0 || aclip_ >= int(cl.size())) return false;
    std::vector<uint8_t> b;
    std::string err;
    if (!rom_.read_range(amf_file(), cl[size_t(aclip_)].data(), cl[size_t(aclip_)].bytes(), &b, &err)) return say(err, true), false;
    pcm_ = furby::amf::decode(b.data(), cl[size_t(aclip_)].frames);
    return true;
  }
  // Encodes pcm into the selected clip (its length) and writes it to the ROM.
  bool replace_clip(std::vector<int16_t> pcm, std::string* note) {
    const auto& cl = clips_for(amf_file());
    if (aclip_ < 0 || aclip_ >= int(cl.size())) return false;
    const auto& c = cl[size_t(aclip_)];
    const size_t want = size_t(c.frames) * furby::amf::kFrameSamples;
    if (note) {
      const double secs = pcm.size() / double(furby::amf::kRate);
      *note = pcm.size() > want ? " (cut from " + fmt_s(secs) + ")" : pcm.size() + 1600 < want ? " (padded from " + fmt_s(secs) + ")" : "";
    }
    std::string err;
    const auto key = std::make_pair(amf_file(), aclip_);
    if (!clip_backup_.count(key)) {
      std::vector<uint8_t> orig;
      if (!rom_.read_range(amf_file(), c.data(), c.bytes(), &orig, &err)) return say(err, true), false;
      clip_backup_[key] = orig;
    }
    const auto enc = furby::amf::encode(pcm, c.frames);
    op_begin();
    const bool wok = rom_.write_range(amf_file(), c.data(), enc.data(), enc.size(), &err);
    op_end("sound clip " + std::to_string(aclip_));
    if (!wok) return say(err, true), false;
    load_clip();
    return true;
  }
  static std::string fmt_s(double s) {
    char b[32];
    std::snprintf(b, sizeof b, "%.2f s", s);
    return b;
  }

  void audio_tab(RomEditorHost& h) {
    if (amfs_.empty()) return (void)ImGui::TextDisabled("No .AMF sound files in this ROM.");
    ImGui::SetNextItemWidth(300);
    if (ImGui::BeginCombo("##amf", amf_file().c_str())) {
      for (size_t i = 0; i < amfs_.size(); ++i)
        if (ImGui::Selectable(amfs_[i].c_str(), int(i) == amf_sel_)) { amf_sel_ = int(i); aclip_ = 0; stop_audio(); }
      ImGui::EndCombo();
    }
    const auto& cl = clips_for(amf_file());
    double total = 0;
    for (const auto& c : cl) total += c.seconds();
    ImGui::SameLine();
    ImGui::TextDisabled("%d clips, %.1f min of sound (G.722.1, 16 kHz)", int(cl.size()), total / 60);
    if (cl.empty()) return;
    aclip_ = std::clamp(aclip_, 0, int(cl.size()) - 1);
    if (clip_key_ != amf_sel_ * 100000 + aclip_) load_clip();

    // ---- left: clip list
    ImGui::BeginGroup();
    ImGui::SetNextItemWidth(120);
    ImGui::InputTextWithHint("##cf", "clip number", clip_filter_, sizeof clip_filter_);
    ImGui::SameLine();
    const auto hit = heard_.find(amf_file());
    ImGui::BeginDisabled(hit == heard_.end());
    ImGui::Checkbox("heard only", &only_heard_);
    ImGui::EndDisabled();
    std::vector<int> rows;
    for (int i = 0; i < int(cl.size()); ++i) {
      if (clip_filter_[0] && std::to_string(i).find(clip_filter_) != 0) continue;
      if (only_heard_ && (hit == heard_.end() || !hit->second.count(uint32_t(i)))) continue;
      rows.push_back(i);
    }
    if (ImGui::BeginTable("##clips", 3, ImGuiTableFlags_ScrollY | ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerV,
                          ImVec2(300, ImGui::GetContentRegionAvail().y - 4))) {
      ImGui::TableSetupScrollFreeze(0, 1);
      ImGui::TableSetupColumn("clip");
      ImGui::TableSetupColumn("length");
      ImGui::TableSetupColumn("");
      ImGui::TableHeadersRow();
      ImGuiListClipper clip;
      clip.Begin(int(rows.size()));
      while (clip.Step())
        for (int r = clip.DisplayStart; r < clip.DisplayEnd; ++r) {
          const int i = rows[size_t(r)];
          ImGui::TableNextRow();
          ImGui::TableNextColumn();
          char lbl[32];
          std::snprintf(lbl, sizeof lbl, "%d", i);
          if (ImGui::Selectable(lbl, i == aclip_, ImGuiSelectableFlags_SpanAllColumns)) { aclip_ = i; stop_audio(); }
          if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) { aclip_ = i; load_clip(); play(pcm_); }
          ImGui::TableNextColumn();
          ImGui::Text("%.2f s", cl[size_t(i)].seconds());
          ImGui::TableNextColumn();
          const bool edited = clip_backup_.count({amf_file(), i}) > 0;
          const bool heard = hit != heard_.end() && hit->second.count(uint32_t(i));
          ImGui::TextDisabled("%s%s", edited ? "edited " : "", heard ? "heard" : "");
        }
      ImGui::EndTable();
    }
    ImGui::EndGroup();
    ImGui::SameLine();

    // ---- right: the selected clip
    ImGui::BeginGroup();
    const auto& c = cl[size_t(aclip_)];
    ImGui::Text("Clip %d", aclip_);
    ImGui::SameLine();
    ImGui::TextDisabled("%u frames, %.2f s, at byte %u", c.frames, c.seconds(), c.offset);
    // waveform (min/max per column) + play position
    const float W = std::max(200.f, ImGui::GetContentRegionAvail().x), H = 140;
    const ImVec2 p0 = ImGui::GetCursorScreenPos();
    ImGui::InvisibleButton("##wave", ImVec2(W, H));
    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddRectFilled(p0, ImVec2(p0.x + W, p0.y + H), IM_COL32(24, 26, 32, 255));
    dl->AddLine(ImVec2(p0.x, p0.y + H / 2), ImVec2(p0.x + W, p0.y + H / 2), IM_COL32(255, 255, 255, 30));
    if (!pcm_.empty()) {
      const int cols = int(W);
      for (int x = 0; x < cols; ++x) {
        const size_t a = pcm_.size() * size_t(x) / size_t(cols), b = std::max(a + 1, pcm_.size() * size_t(x + 1) / size_t(cols));
        int lo = 0, hi = 0;
        for (size_t i = a; i < b && i < pcm_.size(); ++i) { lo = std::min<int>(lo, pcm_[i]); hi = std::max<int>(hi, pcm_[i]); }
        dl->AddLine(ImVec2(p0.x + x, p0.y + H / 2 - hi * (H / 2) / 32768.f), ImVec2(p0.x + x, p0.y + H / 2 - lo * (H / 2) / 32768.f + 1),
                    IM_COL32(110, 190, 255, 255));
      }
      if (play_dev_ && play_total_) {
        const uint32_t q = SDL_GetQueuedAudioSize(play_dev_);
        if (q > 0 && q <= play_total_) {
          const float fx = float(play_total_ - q) / float(play_total_);
          dl->AddLine(ImVec2(p0.x + fx * W, p0.y), ImVec2(p0.x + fx * W, p0.y + H), IM_COL32(255, 220, 80, 255), 2);
        }
      }
      int peak = 0;
      for (int16_t s : pcm_) peak = std::max(peak, std::abs(int(s)));
      ImGui::TextDisabled("peak %.0f%% of full scale", peak * 100.0 / 32768);
    }
    if (ImGui::Button("Play", ImVec2(80, 0))) play(pcm_);
    ImGui::SameLine();
    if (ImGui::Button("Stop", ImVec2(80, 0))) stop_audio();
    ImGui::SameLine();
    const auto key = std::make_pair(amf_file(), aclip_);
    ImGui::BeginDisabled(!clip_backup_.count(key));
    if (ImGui::Button("Revert clip")) {
      std::string err;
      op_begin();
      const bool rok = rom_.write_range(amf_file(), c.data(), clip_backup_[key].data(), clip_backup_[key].size(), &err);
      op_end("revert clip " + std::to_string(aclip_));
      if (rok) {
        clip_backup_.erase(key);
        load_clip();
        say("clip " + std::to_string(aclip_) + " reverted");
      } else {
        say(err, true);
      }
    }
    ImGui::EndDisabled();
    ImGui::Separator();
    // WAV in / out
    if (!wav_path_[0]) std::snprintf(wav_path_, sizeof wav_path_, "%s", (h.pref + "clip.wav").c_str());
    ImGui::SetNextItemWidth(std::max(200.f, ImGui::GetContentRegionAvail().x - 10));
    ImGui::InputText("##wav", wav_path_, sizeof wav_path_);
    if (ImGui::Button("Export WAV")) {
      std::string err;
      if (furby::amf::write_wav(wav_path_, pcm_, furby::amf::kRate, &err)) say(std::string("exported ") + wav_path_ + " (16 kHz mono)");
      else say(err, true);
    }
    ImGui::SameLine();
    if (ImGui::Button("Import WAV into this clip")) {
      std::vector<int16_t> in;
      std::string err, note;
      unsigned rate = 0;
      if (!furby::amf::read_wav(wav_path_, &in, &err, &rate)) {
        say(err, true);
      } else {
        int peak = 1;
        for (int16_t s : in) peak = std::max(peak, std::abs(int(s)));
        const double g = (normalize_ ? 29000.0 / peak : 1.0) * import_gain_;
        for (auto& s : in) s = int16_t(std::clamp(std::lround(s * g), -32768L, 32767L));
        if (replace_clip(in, &note))
          say("imported " + std::string(wav_path_) + " (" + std::to_string(rate) + " Hz) into clip " + std::to_string(aclip_) +
              ", " + fmt_s(c.seconds()) + note + "; Save as or Test ROM to hear it on the Furby");
      }
    }
    ImGui::Checkbox("Normalize", &normalize_);
    ImGui::SameLine();
    ImGui::SetNextItemWidth(160);
    ImGui::SliderFloat("Volume", &import_gain_, 0.1f, 2.0f, "x%.2f");
    ImGui::SameLine();
    if (ImGui::Button("Silence this clip")) {
      std::string note;
      if (replace_clip({}, &note)) say("clip " + std::to_string(aclip_) + " silenced");
    }
    ImGui::TextDisabled("Imported sound takes the clip's length: longer audio is cut, shorter is padded with silence.");
    ImGui::Separator();
    ImGui::BeginDisabled(!h.m || listening_ || watching_);
    if (ImGui::Button(listening_ ? "Listening..." : "Identify sound")) {
      heard_.clear();
      listening_ = true;
      start_watch(h);
      watch_end_ = h.m->seconds() + 3.0;
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::TextDisabled(h.m ? "lists the clips the test Furby reads in 3 s (reads include some read-ahead)" : "needs Test ROM");
    for (const auto& [f, s] : heard_) {
      std::string line = f.substr(f.find_last_of('/') + 1) + ":";
      int k = 0;
      for (uint32_t v : s) {
        if (++k > 12) { line += " ..."; break; }
        line += " " + std::to_string(v);
      }
      ImGui::TextWrapped("%s", line.c_str());
      if (!s.empty()) {
        ImGui::SameLine();
        if (ImGui::SmallButton(("show##a" + f).c_str())) {
          for (size_t i = 0; i < amfs_.size(); ++i) if (amfs_[i] == f) amf_sel_ = int(i);
          aclip_ = int(*s.begin());
          only_heard_ = true;
        }
      }
    }
    ImGui::EndGroup();
  }

  // Audio round trip on Base.AMF clip 1509: write a tone, read it back, revert to the original bytes.
  std::string audio_selftest() {
    std::string fails;
    for (size_t i = 0; i < amfs_.size(); ++i)
      if (amfs_[i].find("/Base/") != std::string::npos) amf_sel_ = int(i);
    const auto& cl = clips_for(amf_file());
    if (cl.size() != 2112) return "Base.AMF clips " + std::to_string(cl.size()) + "; ";
    aclip_ = 1509;
    if (!load_clip() || pcm_.size() != 559u * 320u) return "clip 1509 decode; ";
    std::vector<uint8_t> orig;
    std::string err;
    rom_.read_range(amf_file(), cl[1509].data(), cl[1509].bytes(), &orig, &err);
    std::vector<int16_t> tone(16000);
    for (size_t i = 0; i < tone.size(); ++i) tone[i] = int16_t(12000 * std::sin(2 * 3.14159265358979 * 440 * double(i) / 16000));
    std::string note;
    if (!replace_clip(tone, &note)) return fails + "replace; ";
    // decoded: the tone for 1 s, then silence
    double se = 0, ss = 0, tail = 0;
    for (size_t i = 640; i < 15000; ++i) { se += std::pow(pcm_[i] - tone[i], 2); ss += std::pow(tone[i], 2); }
    for (size_t i = 17000; i < pcm_.size(); ++i) tail = std::max(tail, std::abs(double(pcm_[i])));
    if (10 * std::log10(ss / (se + 1)) < 12) fails += "tone readback; ";
    if (tail > 200) fails += "padding not silent; ";
    if (note.find("padded") == std::string::npos) fails += "pad note; ";
    const auto key = std::make_pair(amf_file(), 1509);
    if (!clip_backup_.count(key) || clip_backup_[key] != orig) fails += "backup; ";
    rom_.write_range(amf_file(), cl[1509].data(), clip_backup_[key].data(), clip_backup_[key].size(), &err);
    clip_backup_.erase(key);
    std::vector<uint8_t> back;
    rom_.read_range(amf_file(), cl[1509].data(), cl[1509].bytes(), &back, &err);
    if (back != orig) fails += "revert; ";
    load_clip();
    return fails;
  }

  // ================================================================ shell
  // The window follows Lunar Magic's design (bonus/rom-creator.md, "Design"): a menu bar and an icon
  // toolbar over the main view (the eye), a status bar, and floating editor windows. Mouse grammar
  // throughout: left click selects, right click pastes, double-click opens the item in its editor;
  // Ctrl+click copies / Ctrl+right-click pastes through the clipboard.
  enum Win { WMain = 0, WPalette, WSound, WFirmware, WFiles, WComposer, WCelSheet, WRestore, WAnalyze, WOptions, WHelp, WCount };
  bool win_[WCount] = {};
  std::string info_;  // status bar: what's under the mouse (set while drawing)
  std::vector<std::string> recent_;
  std::string save_target_;  // where Save writes; empty = ask (never overwrites the stock pack)
  bool dlg_open_ = false, dlg_save_ = false, dlg_point_ = false, dlg_goto_ = false, dlg_remap_ = false;
  int dlg_patch_ = 0, dlg_export_ = 0, dlg_restore_ = -1;
  bool dlg_dlc_ = false, dlc_tag_ = false, dlc_opened_fw_ = false;
  char dlc_path_[512] = "", dlc_tag_name_[16] = "MYMOD.TAG", dlc_tag_text_[64] = "MYMOD v1";
  std::string dlc_result_;  // the last export's report (shown in the dialog)
  char point_desc_[128] = "", patch_base_[512] = "", patch_path_[512] = "", export_path_[512] = "";
  bool patch_force_ = false;
  int goto_sprite_ = 0;
  // options (pref/editor.ini)
  float anim_fps_ = 8;
  bool opt_point_on_save_ = true, animate_ = false;
  double anim_t_ = 0;

  std::string pref_dir_;
  void load_prefs(const std::string& pref) {
    pref_dir_ = pref;
    recent_.clear();
    if (FILE* f = std::fopen((pref + "recent.txt").c_str(), "r")) {
      char line[1024];
      while (std::fgets(line, sizeof line, f)) {
        std::string s = line;
        while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) s.pop_back();
        if (!s.empty()) recent_.push_back(s);
      }
      std::fclose(f);
    }
    if (FILE* f = std::fopen((pref + "editor.ini").c_str(), "r")) {
      char k[64];
      float v;
      while (std::fscanf(f, "%63[^=]=%f\n", k, &v) == 2) {
        if (!std::strcmp(k, "anim_fps")) anim_fps_ = std::clamp(v, 1.f, 30.f);
        if (!std::strcmp(k, "point_on_save")) opt_point_on_save_ = v != 0;
        if (!std::strcmp(k, "zoom")) zoom_ = std::clamp(int(v), 2, 8);
        if (!std::strcmp(k, "grid")) grid_ = v != 0;
        if (!std::strcmp(k, "fw_legacy")) fw_legacy_ = v != 0;
      }
      std::fclose(f);
    }
  }
  void save_prefs(const std::string& pref) {
    if (pref.empty()) return;
    if (FILE* f = std::fopen((pref + "recent.txt").c_str(), "w")) {
      for (const auto& r : recent_) std::fprintf(f, "%s\n", r.c_str());
      std::fclose(f);
    }
    if (FILE* f = std::fopen((pref + "editor.ini").c_str(), "w")) {
      std::fprintf(f, "anim_fps=%g\npoint_on_save=%d\nzoom=%d\ngrid=%d\nfw_legacy=%d\n", double(anim_fps_), opt_point_on_save_ ? 1 : 0, zoom_,
                   grid_ ? 1 : 0, fw_legacy_ ? 1 : 0);
      std::fclose(f);
    }
  }
  void push_recent(const std::string& p, RomEditorHost& h) {
    recent_.erase(std::remove(recent_.begin(), recent_.end(), p), recent_.end());
    recent_.insert(recent_.begin(), p);
    if (recent_.size() > 8) recent_.resize(8);
    save_prefs(h.pref);
  }
  static std::string base_name(const std::string& p) {
    const size_t s = p.find_last_of("/\\");
    return s == std::string::npos ? p : p.substr(s + 1);
  }
  static std::string now_str() {
    char b[32];
    const std::time_t t = std::time(nullptr);
    std::strftime(b, sizeof b, "%Y-%m-%d %H:%M:%S", std::localtime(&t));
    return b;
  }

  // ---- ROM operations: grouped journal ranges, for one Undo/Redo across all editors
  struct Op {
    std::string label, key;
    size_t j0, j1;
  };
  std::vector<Op> rundo_, rredo_;
  size_t op_j0_ = 0;
  void op_begin() { op_j0_ = rom_.journal.size(); }
  // key: consecutive operations with the same key merge (one colour being dragged, one stroke ...)
  void op_end(const std::string& label, const std::string& key = "") {
    const size_t j1 = rom_.journal.size();
    if (j1 == op_j0_) return;
    if (!key.empty() && !rundo_.empty() && rundo_.back().key == key && rundo_.back().j1 == op_j0_) {
      rundo_.back().j1 = j1;
    } else {
      rundo_.push_back({label, key, op_j0_, j1});
      if (rundo_.size() > 300) rundo_.erase(rundo_.begin());
    }
    rredo_.clear();
    rom_changed(op_j0_, j1);
  }
  void rom_undo() {
    if (rundo_.empty()) return;
    const Op o = rundo_.back();
    rundo_.pop_back();
    const size_t a = rom_.journal.size();
    std::string err;
    if (!rom_.revert_journal(o.j0, o.j1, &err)) return say(err, true);
    rredo_.push_back({o.label, "", a, rom_.journal.size()});
    rom_changed(a, rom_.journal.size());
    say("undid: " + o.label);
  }
  void rom_redo() {
    if (rredo_.empty()) return;
    const Op o = rredo_.back();
    rredo_.pop_back();
    const size_t a = rom_.journal.size();
    std::string err;
    if (!rom_.revert_journal(o.j0, o.j1, &err)) return say(err, true);
    rundo_.push_back({o.label, "", a, rom_.journal.size()});
    rom_changed(a, rom_.journal.size());
    say("redid: " + o.label);
  }
  // What a set of journal entries touched -> which caches to drop.
  void rom_changed(size_t j0, size_t j1) {
    bool spr = false, cel = false, amf = false;
    for (size_t i = j0; i < j1 && i < rom_.journal.size(); ++i) {
      const std::string& p = rom_.journal[i].path;
      const auto ends = [&](const char* e) { return p.size() > 4 && p.compare(p.size() - 4, 4, e) == 0; };
      spr |= ends(".SPR");
      cel |= ends(".CEL");
      amf |= ends(".AMF");
    }
    bool vol = false;
    for (size_t i = j0; i < j1 && i < rom_.journal.size(); ++i) vol |= rom_.journal[i].path == furby::RomImage::kVolume;
    if (spr || vol) spr_person_ = -1;  // (a resize shows up as volume writes)
    if (vol) buf_key_.person = buf_dirty() ? buf_key_.person : -1;
    if ((spr || cel) && !buf_dirty()) buf_key_.person = -1;
    if (amf) clip_key_ = -1;
    sheet_key_ = comp_key_ = strip_key_ = {};  // cel sheet / composer textures
    sheet_edit_key_ = -1;
  }

  // ---- restore points
  std::vector<furby::restore::Point> points_;
  int restore_sel_ = -1;
  void add_point(const std::string& desc) {
    furby::restore::Point p;
    p.desc = desc;
    p.when = now_str();
    p.journal = rom_.journal.size();
    p.guard = rom_.guard;
    p.sleep_halfsec = rom_.sleep_halfsec;
    p.script = rom_.script;
    points_.push_back(p);
  }
  bool restore_to(size_t i) {
    if (i >= points_.size()) return false;
    const auto target = points_[i];
    add_point("Before restoring to #" + std::to_string(i) + " (" + target.desc + ")");
    std::string err;
    if (!rom_.revert_journal_to(size_t(target.journal), &err)) return say(err, true), false;
    rom_.guard = target.guard;
    rom_.sleep_halfsec = target.sleep_halfsec;
    rom_.script = target.script;
    std::snprintf(script_buf_.data(), script_buf_.size(), "%s", rom_.script.c_str());
    if (!rom_.rebuild()) say(rom_.build_error, true);
    rundo_.clear();
    rredo_.clear();
    buf_.clear();
    buf_orig_.clear();
    buf_key_ = BufKey();
    rom_changed(0, rom_.journal.size());
    say("restored the ROM to #" + std::to_string(i) + ": " + target.desc);
    return true;
  }

  bool do_save(const std::string& path, RomEditorHost& h) {
    if (buf_dirty() && !write_buf()) return false;
    std::string err;
    if (!rom_.save(path, 6, &err)) return say(err, true), false;
    if (opt_point_on_save_) add_point("Saved " + base_name(path));
    if (!furby::restore::save(furby::restore::sidecar(path), rom_, points_, &err)) say("saved, but the restore points weren't: " + err, true);
    else say("saved " + path + " (restore points in " + base_name(furby::restore::sidecar(path)) + ")");
    save_target_ = path;
    rom_.path = path;
    push_recent(path, h);
    return true;
  }
  void save(RomEditorHost& h) {
    if (save_target_.empty()) dlg_save_ = true;
    else do_save(save_target_, h);
  }

  // ---- toolbar icons (drawn; no icon font needed)
  enum Icon { IOpen, ISave, ITest, IUndo, IRedo, IPrev, INext, IPlay, IPause, IComposer, ICels, IPalette, ISound, IChip,
              IFiles, IRestore, IPatch, IAnalyze, IGrid };
  static void draw_icon(ImDrawList* dl, Icon k, ImVec2 c, ImU32 col) {
    const float x = c.x, y = c.y;
    auto R = [&](float x0, float y0, float x1, float y1, ImU32 cc) { dl->AddRectFilled(ImVec2(x + x0, y + y0), ImVec2(x + x1, y + y1), cc); };
    auto O = [&](float x0, float y0, float x1, float y1) { dl->AddRect(ImVec2(x + x0, y + y0), ImVec2(x + x1, y + y1), col, 0, 0, 1.5f); };
    auto L = [&](float x0, float y0, float x1, float y1, float t = 1.5f) { dl->AddLine(ImVec2(x + x0, y + y0), ImVec2(x + x1, y + y1), col, t); };
    auto T = [&](float x0, float y0, float x1, float y1, float x2, float y2, ImU32 cc) {
      dl->AddTriangleFilled(ImVec2(x + x0, y + y0), ImVec2(x + x1, y + y1), ImVec2(x + x2, y + y2), cc);
    };
    switch (k) {
      case IOpen: R(-9, -6, -2, -3, col); R(-9, -3, 9, 7, col); break;
      case ISave: O(-8, -8, 8, 8); R(-5, -8, 4, -3, col); R(-5, 2, 5, 8, col); break;
      case ITest: T(-5, -7, -5, 7, 7, 0, IM_COL32(120, 230, 140, 255)); break;
      case IUndo: case IRedo: {
        const float s = k == IUndo ? 1.f : -1.f;
        dl->PathArcTo(ImVec2(x, y + 1), 6, 3.14159f * (k == IUndo ? 1.1f : -0.1f), 3.14159f * (k == IUndo ? 2.3f : -1.3f), 12);
        dl->PathStroke(col, 0, 1.8f);
        T(-9 * s, -3, -3 * s, -3, -6 * s, 2, col);
        break;
      }
      case IPrev: T(0, -6, 0, 6, -7, 0, col); T(7, -6, 7, 6, 0, 0, col); break;
      case INext: T(0, -6, 0, 6, 7, 0, col); T(-7, -6, -7, 6, 0, 0, col); break;
      case IPlay: T(-5, -7, -5, 7, 7, 0, col); break;
      case IPause: R(-6, -7, -2, 7, col); R(2, -7, 6, 7, col); break;
      case IComposer: O(-8, -8, 0, 0); O(0, -8, 8, 0); O(-8, 0, 0, 8); R(0, 0, 8, 8, IM_COL32(255, 210, 90, 255)); break;
      case ICels:
        for (int i = 0; i < 3; ++i)
          for (int j = 0; j < 3; ++j) R(-8 + i * 6, -8 + j * 6, -4 + i * 6, -4 + j * 6, col);
        break;
      case IPalette:
        R(-8, -8, -1, -1, IM_COL32(240, 90, 90, 255)); R(1, -8, 8, -1, IM_COL32(90, 210, 110, 255));
        R(-8, 1, -1, 8, IM_COL32(90, 140, 250, 255)); R(1, 1, 8, 8, IM_COL32(250, 220, 90, 255));
        break;
      case ISound:
        R(-8, -3, -4, 3, col); T(-4, -3, 2, -8, 2, 8, col); T(-4, -3, -4, 3, 2, 8, col);
        dl->PathArcTo(ImVec2(x + 2, y), 5, -0.9f, 0.9f, 8); dl->PathStroke(col, 0, 1.5f);
        dl->PathArcTo(ImVec2(x + 2, y), 8, -0.9f, 0.9f, 8); dl->PathStroke(col, 0, 1.5f);
        break;
      case IChip:
        O(-5, -5, 5, 5);
        for (int i = -3; i <= 3; i += 3) { L(-8, float(i), -5, float(i)); L(5, float(i), 8, float(i)); L(float(i), -8, float(i), -5); L(float(i), 5, float(i), 8); }
        break;
      case IFiles: O(-6, -8, 6, 8); L(-3, -3, 3, -3); L(-3, 0, 3, 0); L(-3, 3, 3, 3); break;
      case IRestore:
        dl->AddCircle(ImVec2(x, y), 8, col, 16, 1.5f); L(0, 0, 0, -5); L(0, 0, 4, 2);
        break;
      case IPatch: O(-8, -8, 8, 8); L(-4, 0, 4, 0, 2.5f); L(0, -4, 0, 4, 2.5f); break;
      case IAnalyze: R(-8, 2, -4, 8, col); R(-2, -3, 2, 8, col); R(4, -8, 8, 8, col); break;
      case IGrid:
        O(-8, -8, 8, 8); L(-3, -8, -3, 8, 1); L(3, -8, 3, 8, 1); L(-8, -3, 8, -3, 1); L(-8, 3, 8, 3, 1);
        break;
    }
  }
  bool icon_button(const char* id, Icon k, const char* tip, bool on = false, bool enabled = true) {
    const float s = 28;
    const ImVec2 p = ImGui::GetCursorScreenPos();
    ImGui::BeginDisabled(!enabled);
    const bool clicked = ImGui::InvisibleButton(id, ImVec2(s, s));
    ImGui::EndDisabled();
    const bool hov = ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled);
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const ImU32 bg = on ? IM_COL32(64, 86, 140, 255) : (hov && enabled) ? IM_COL32(62, 66, 84, 255) : IM_COL32(36, 38, 48, 255);
    dl->AddRectFilled(p, ImVec2(p.x + s, p.y + s), bg, 4);
    draw_icon(dl, k, ImVec2(p.x + s / 2, p.y + s / 2), enabled ? IM_COL32(222, 226, 236, 255) : IM_COL32(100, 100, 112, 255));
    if (hov) ImGui::SetTooltip("%s", tip);
    ImGui::SameLine(0, 3);
    return clicked && enabled;
  }
  void tool_sep() {
    ImGui::SameLine(0, 6);
    const ImVec2 p = ImGui::GetCursorScreenPos();
    ImGui::GetWindowDrawList()->AddLine(ImVec2(p.x, p.y + 4), ImVec2(p.x, p.y + 24), IM_COL32(90, 90, 104, 255));
    ImGui::Dummy(ImVec2(1, 28));
    ImGui::SameLine(0, 6);
  }

  void toolbar(RomEditorHost& h) {
    const bool L = rom_.loaded();
    if (icon_button("##t_open", IOpen, "Open ROM pack (Ctrl+O)")) dlg_open_ = true;
    if (icon_button("##t_save", ISave, "Save (Ctrl+S)", false, L)) save(h);
    if (icon_button("##t_test", ITest, "Test ROM in the emulator (F5)", h.m != nullptr, L && bool(h.test))) h.test(rom_);
    tool_sep();
    if (icon_button("##t_undo", IUndo, undo_tip().c_str(), false, L && (!undo_.empty() || !rundo_.empty()))) undo_any();
    if (icon_button("##t_redo", IRedo, "Redo (Ctrl+Y)", false, L && (!redo_.empty() || !rredo_.empty()))) redo_any();
    tool_sep();
    const bool spr = L && sprite_mode_ && !spr_.empty();
    if (icon_button("##t_prev", IPrev, "Previous sprite (Page Up)", false, spr && !buf_dirty())) step_sprite(-1);
    if (icon_button("##t_next", INext, "Next sprite (Page Down)", false, spr && !buf_dirty())) step_sprite(1);
    if (icon_button("##t_anim", animate_ ? IPause : IPlay, "Animate the sprite's frames (Space)", animate_, spr && !buf_dirty())) animate_ = !animate_;
    tool_sep();
    if (icon_button("##t_comp", IComposer, "Sprite Composer: which cels make each frame, flips, palette (F2)", win_[WComposer], L)) win_[WComposer] ^= 1;
    if (icon_button("##t_cels", ICels, "Cel Sheet: every cel of the graphics set (F3)", win_[WCelSheet], L)) win_[WCelSheet] ^= 1;
    if (icon_button("##t_pal", IPalette, "Palette Editor (F4)", win_[WPalette], L)) win_[WPalette] ^= 1;
    if (icon_button("##t_snd", ISound, "Sound Editor (F6)", win_[WSound], L)) win_[WSound] ^= 1;
    if (icon_button("##t_fw", IChip, "Firmware: glitch guard, sleep, patch script, disassembly (F7)", win_[WFirmware], L)) win_[WFirmware] ^= 1;
    if (icon_button("##t_files", IFiles, "NAND files", win_[WFiles], L)) win_[WFiles] ^= 1;
    tool_sep();
    if (icon_button("##t_rest", IRestore, "Restore points: go back to an earlier state of the ROM", win_[WRestore], L)) win_[WRestore] ^= 1;
    if (icon_button("##t_patch", IPatch, "Create a patch (.fcpatch) of your changes", false, L)) dlg_patch_ = 1;
    if (icon_button("##t_an", IAnalyze, "Analyze resources: unused / shared cels, palettes", win_[WAnalyze], L)) win_[WAnalyze] ^= 1;
    tool_sep();
    if (icon_button("##t_grid", IGrid, "Grid (F8)", grid_, L)) grid_ = !grid_;
    ImGui::NewLine();
  }

  void menu_bar(RomEditorHost& h) {
    if (!ImGui::BeginMenuBar()) return;
    const bool L = rom_.loaded();
    if (ImGui::BeginMenu("File")) {
      if (ImGui::MenuItem("Open ROM pack...", "Ctrl+O")) dlg_open_ = true;
      if (ImGui::BeginMenu("Recent", !recent_.empty())) {
        for (const auto& r : recent_)
          if (ImGui::MenuItem(r.c_str())) open_pack(r, h);
        ImGui::EndMenu();
      }
      ImGui::Separator();
      if (ImGui::MenuItem("Save", "Ctrl+S", false, L)) save(h);
      if (ImGui::MenuItem("Save as...", "Ctrl+Shift+S", false, L)) dlg_save_ = true;
      if (ImGui::MenuItem("Export firmware DLC...", "Ctrl+E", false, L)) dlg_dlc_ = true;
      if (ImGui::BeginMenu("New firmware DLC")) {
        const auto t = firmware_dlc_templates();
        if (t.empty()) ImGui::TextDisabled("no templates found (templates/firmware-dlc/*.c)");
        for (const auto& [label, path] : t)
          if (ImGui::MenuItem((label + (label == "Blank" ? " (stock firmware + empty hooks)" : "")).c_str())) new_dlc(path, h);
        ImGui::EndMenu();
      }
      ImGui::Separator();
      if (ImGui::MenuItem("Test ROM in emulator", "F5", false, L && bool(h.test))) h.test(rom_);
      ImGui::Separator();
      if (ImGui::MenuItem("Create restore point...", nullptr, false, L)) dlg_point_ = true;
      if (ImGui::MenuItem("Restore ROM to previous state...", nullptr, false, L)) win_[WRestore] = true;
      ImGui::Separator();
      if (ImGui::MenuItem("Create patch (.fcpatch)...", nullptr, false, L)) dlg_patch_ = 1;
      if (ImGui::MenuItem("Apply patch...", nullptr, false, L)) dlg_patch_ = 2;
      ImGui::Separator();
      if (ImGui::MenuItem("Export frame as PNG...", nullptr, false, L)) dlg_export_ = 1;
      if (ImGui::MenuItem("Export sprite sheet as PNG...", nullptr, false, L && sprite_mode_ && !spr_.empty())) dlg_export_ = 2;
      if (h.quit) {
        ImGui::Separator();
        if (ImGui::MenuItem("Exit")) h.quit();
      }
      ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Edit", L)) {
      if (ImGui::MenuItem(undo_tip().c_str(), "Ctrl+Z", false, !undo_.empty() || !rundo_.empty())) undo_any();
      if (ImGui::MenuItem("Redo", "Ctrl+Y", false, !redo_.empty() || !rredo_.empty())) redo_any();
      ImGui::Separator();
      if (ImGui::MenuItem("Write eye drawing to ROM", "F9", false, buf_dirty())) write_buf();
      if (ImGui::MenuItem("Revert eye drawing", nullptr, false, buf_dirty())) { snapshot(); buf_ = buf_orig_; }
      ImGui::Separator();
      if (ImGui::MenuItem("Copy frame layout", "Ctrl+C (Composer)", false, sprite_mode_ && cur_frame())) copy_frame();
      if (ImGui::MenuItem("Paste frame layout", "Ctrl+V (Composer)", false, frame_clip_.n > 0 && cur_frame() && !buf_dirty())) paste_frame();
      ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("View", L)) {
      if (ImGui::MenuItem("Sprites (as the firmware draws them)", nullptr, sprite_mode_ && !spr_.empty(), !spr_.empty() && !buf_dirty())) sprite_mode_ = true;
      if (ImGui::MenuItem("Raw cels", nullptr, !sprite_mode_ || spr_.empty(), !buf_dirty())) sprite_mode_ = false;
      ImGui::Separator();
      ImGui::MenuItem("Animate frames", "Space", &animate_);
      if (ImGui::MenuItem("Next sprite", "Page Down", false, !buf_dirty())) step_sprite(1);
      if (ImGui::MenuItem("Previous sprite", "Page Up", false, !buf_dirty())) step_sprite(-1);
      if (ImGui::MenuItem("Next frame", ".", false, !buf_dirty())) step_frame(1);
      if (ImGui::MenuItem("Previous frame", ",", false, !buf_dirty())) step_frame(-1);
      if (ImGui::MenuItem("Go to sprite...", "Ctrl+G", false, !spr_.empty() && !buf_dirty())) dlg_goto_ = true;
      ImGui::Separator();
      ImGui::MenuItem("Grid", "F8", &grid_);
      if (ImGui::MenuItem("Zoom in", "+")) zoom_ = std::min(8, zoom_ + 1);
      if (ImGui::MenuItem("Zoom out", "-")) zoom_ = std::max(2, zoom_ - 1);
      ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Editors", L)) {
      ImGui::MenuItem("Sprite Composer", "F2", &win_[WComposer]);
      ImGui::MenuItem("Cel Sheet", "F3", &win_[WCelSheet]);
      ImGui::MenuItem("Palette Editor", "F4", &win_[WPalette]);
      ImGui::MenuItem("Sound Editor", "F6", &win_[WSound]);
      ImGui::MenuItem("Firmware", "F7", &win_[WFirmware]);
      ImGui::MenuItem("NAND Files", nullptr, &win_[WFiles]);
      ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Tools", L)) {
      ImGui::MenuItem("Analyze resources", nullptr, &win_[WAnalyze]);
      if (ImGui::MenuItem("Remap cels...", nullptr, false, !spr_.empty() && !buf_dirty())) dlg_remap_ = true;
      ImGui::MenuItem("Restore points", nullptr, &win_[WRestore]);
      ImGui::Separator();
      if (ImGui::MenuItem("Identify on-screen art", nullptr, false, h.m && !buf_dirty() && !watching_)) start_watch(h);
      if (ImGui::MenuItem("Identify sound", nullptr, false, h.m && !watching_)) {
        heard_.clear();
        listening_ = true;
        start_watch(h);
        watch_end_ = h.m->seconds() + 3.0;
        win_[WSound] = true;
      }
      ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Options")) {
      ImGui::MenuItem("Options...", nullptr, &win_[WOptions]);
      ImGui::Separator();
      if (ImGui::MenuItem("Edit firmware in C", nullptr, !fw_legacy_)) { fw_legacy_ = false; save_prefs(h.pref); }
      if (ImGui::MenuItem("Edit firmware in assembly (legacy)", nullptr, fw_legacy_)) { fw_legacy_ = true; save_prefs(h.pref); }
      ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Help")) {
      ImGui::MenuItem("Mouse and keyboard", "F1", &win_[WHelp]);
      ImGui::TextDisabled("Manual: bonus/rom-creator.md");
      ImGui::EndMenu();
    }
    ImGui::EndMenuBar();
  }

  std::string undo_tip() const {
    if (!undo_.empty()) return "Undo drawing";
    if (!rundo_.empty()) return "Undo " + rundo_.back().label;
    return "Undo";
  }
  void undo_any() {
    if (!undo_.empty()) do_undo();
    else rom_undo();
  }
  void redo_any() {
    if (!redo_.empty()) do_redo();
    else rom_redo();
  }
  void step_sprite(int d) {
    if (spr_.empty() || buf_dirty()) return;
    sprite_ = std::clamp(sprite_ + d, 0, int(spr_.size()) - 1);
    frame_ = 0;
  }
  void step_frame(int d) {
    if (spr_.empty() || buf_dirty() || sprite_ >= int(spr_.size())) return;
    const int n = int(spr_[size_t(sprite_)].frames.size());
    frame_ = ((frame_ + d) % n + n) % n;
  }

  void shortcuts(RomEditorHost& h) {
    ImGuiIO& io = ImGui::GetIO();
    if (io.WantTextInput) return;
    const bool ctrl = io.KeyCtrl, shift = io.KeyShift;
    auto P = [](ImGuiKey k) { return ImGui::IsKeyPressed(k, false); };
    if (ctrl && P(ImGuiKey_O)) dlg_open_ = true;
    if (!rom_.loaded()) return;
    if (ctrl && P(ImGuiKey_E)) dlg_dlc_ = true;
    if (ctrl && shift && P(ImGuiKey_S)) dlg_save_ = true;
    else if (ctrl && P(ImGuiKey_S)) save(h);
    if (P(ImGuiKey_F5) && h.test) h.test(rom_);
    if (ctrl && ImGui::IsKeyPressed(ImGuiKey_Z)) undo_any();
    if (ctrl && ImGui::IsKeyPressed(ImGuiKey_Y)) redo_any();
    if (ctrl && P(ImGuiKey_G) && !spr_.empty()) dlg_goto_ = true;
    if (P(ImGuiKey_F1)) win_[WHelp] ^= 1;
    if (P(ImGuiKey_F2)) win_[WComposer] ^= 1;
    if (P(ImGuiKey_F3)) win_[WCelSheet] ^= 1;
    if (P(ImGuiKey_F4)) win_[WPalette] ^= 1;
    if (P(ImGuiKey_F6)) win_[WSound] ^= 1;
    if (P(ImGuiKey_F7)) win_[WFirmware] ^= 1;
    if (P(ImGuiKey_F8)) grid_ = !grid_;
    if (P(ImGuiKey_F9) && buf_dirty()) write_buf();
    if (ctrl) return;
    if (main_focused_) {  // keys for the main view
      if (ImGui::IsKeyPressed(ImGuiKey_PageDown)) step_sprite(1);
      if (ImGui::IsKeyPressed(ImGuiKey_PageUp)) step_sprite(-1);
      if (ImGui::IsKeyPressed(ImGuiKey_Period)) step_frame(1);
      if (ImGui::IsKeyPressed(ImGuiKey_Comma)) step_frame(-1);
      if (P(ImGuiKey_Space)) animate_ = !animate_;
      if (P(ImGuiKey_Equal) || P(ImGuiKey_KeypadAdd)) zoom_ = std::min(8, zoom_ + 1);
      if (P(ImGuiKey_Minus) || P(ImGuiKey_KeypadSubtract)) zoom_ = std::max(2, zoom_ - 1);
    }
  }
  bool main_focused_ = false;

  void status_bar(RomEditorHost& h) {
    ImGui::Separator();
    if (!msg_.empty()) ImGui::TextColored(msg_err_ ? ImVec4(1, 0.45f, 0.35f, 1) : ImVec4(0.6f, 1, 0.6f, 1), "%s", msg_.c_str());
    else ImGui::TextDisabled("Ready");
    std::string right = info_;
    if (dlc_mode) right = "DLC mode: only the firmware goes into the DLC (Ctrl+E exports)" + (right.empty() ? "" : "   |   " + right);
    if (rom_.loaded()) {
      if (!right.empty()) right += "   |   ";
      right += base_name(rom_.path) + (rom_.dirty ? " (unsaved)" : "");
    }
    if (!h.test_status.empty()) right += "   |   " + h.test_status;
    const float w = ImGui::CalcTextSize(right.c_str()).x;
    ImGui::SameLine(std::max(ImGui::GetCursorPosX() + 20, ImGui::GetWindowWidth() - w - 16));
    ImGui::TextDisabled("%s", right.c_str());
  }

  void welcome(RomEditorHost& h) {
    ImGui::Dummy(ImVec2(0, 20));
    ImGui::TextColored(ImVec4(0.75f, 0.6f, 1, 1), dlc_mode ? "furbulator DLC Creator" : "furbulator ROM Creator");
    if (dlc_mode)
      ImGui::TextWrapped("Firmware DLCs: open a ROM pack (the stock one is fine), change the firmware in the Firmware "
                         "window (F7: patches, C mods), test it with F5, then File > Export firmware DLC (Ctrl+E). "
                         "Save keeps your work as a pack to come back to.");
    if (dlc_mode) {
      ImGui::Dummy(ImVec2(0, 6));
      ImGui::TextDisabled("Start a new firmware DLC from:");
      for (const auto& [label, path] : firmware_dlc_templates()) {
        if (ImGui::Button(label.c_str())) new_dlc(path, h);
        ImGui::SameLine();
      }
      ImGui::NewLine();
    }
    ImGui::TextWrapped("Open a ROM pack (.fcrom) to edit the eye art, palettes, sounds, firmware and NAND files. "
                       "Changes stay here until you save; Test ROM (F5) boots them in the test emulator. You can also "
                       "drop a .fcrom on the window.");
    ImGui::Dummy(ImVec2(0, 8));
    if (!h.default_pack.empty() && ImGui::Button(("Open " + base_name(h.default_pack)).c_str())) open_pack(h.default_pack, h);
    ImGui::SameLine();
    if (ImGui::Button("Open...")) dlg_open_ = true;
    if (!recent_.empty()) {
      ImGui::Dummy(ImVec2(0, 8));
      ImGui::TextDisabled("Recent");
      for (const auto& r : recent_)
        if (ImGui::Selectable(r.c_str())) {
          open_pack(r, h);
          break;
        }
    }
  }

  // ---- modal dialogs
  void dialogs(RomEditorHost& h) {
    auto open_if = [](bool& f, const char* id) {
      if (f) { ImGui::OpenPopup(id); f = false; }
    };
    open_if(dlg_open_, "Open ROM pack");
    open_if(dlg_save_, "Save ROM pack as");
    open_if(dlg_dlc_, "Export firmware DLC");
    open_if(dlg_point_, "Create restore point");
    open_if(dlg_goto_, "Go to sprite");
    open_if(dlg_remap_, "Remap cels");
    if (dlg_patch_) { ImGui::OpenPopup(dlg_patch_ == 1 ? "Create patch" : "Apply patch"); patch_mode_ = dlg_patch_; dlg_patch_ = 0; }
    if (dlg_export_) { ImGui::OpenPopup("Export PNG"); export_mode_ = dlg_export_; dlg_export_ = 0; }
    if (dlg_restore_ >= 0) { ImGui::OpenPopup("Restore ROM"); restore_ask_ = dlg_restore_; dlg_restore_ = -1; }
    const ImGuiWindowFlags F = ImGuiWindowFlags_AlwaysAutoResize;
    if (ImGui::BeginPopupModal("Open ROM pack", nullptr, F)) {
      if (!open_path_[0]) std::snprintf(open_path_, sizeof open_path_, "%s", h.default_pack.c_str());
      ImGui::SetNextItemWidth(520);
      const bool enter = ImGui::InputText("##op", open_path_, sizeof open_path_, ImGuiInputTextFlags_EnterReturnsTrue);
      if (ImGui::IsWindowAppearing()) ImGui::SetKeyboardFocusHere(-1);
      ImGui::TextDisabled("Recent:");
      for (const auto& r : recent_)
        if (ImGui::Selectable(r.c_str(), false, ImGuiSelectableFlags_DontClosePopups)) std::snprintf(open_path_, sizeof open_path_, "%s", r.c_str());
      if (ImGui::Button("Open", ImVec2(100, 0)) || enter) {
        if (buf_dirty()) say("unwritten eye drawing discarded");
        open_pack(open_path_, h);
        ImGui::CloseCurrentPopup();
      }
      ImGui::SameLine();
      if (ImGui::Button("Cancel", ImVec2(100, 0))) ImGui::CloseCurrentPopup();
      ImGui::EndPopup();
    }
    if (ImGui::BeginPopupModal("Save ROM pack as", nullptr, F)) {
      if (!save_path_[0]) std::snprintf(save_path_, sizeof save_path_, "%s", (h.pref + "my-furby.fcrom").c_str());
      ImGui::SetNextItemWidth(520);
      ImGui::InputText("File", save_path_, sizeof save_path_);
      ImGui::SetNextItemWidth(520);
      if (ImGui::InputText("Pack name", name_, sizeof name_)) { rom_.name = name_; rom_.dirty = true; }
      const bool stock = !h.default_pack.empty() && std::string(save_path_) == h.default_pack;
      if (stock) ImGui::TextColored(ImVec4(1, 0.7f, 0.3f, 1), "That is the stock ROM pack: pick another file.");
      ImGui::BeginDisabled(stock || !save_path_[0]);
      if (ImGui::Button("Save", ImVec2(100, 0))) {
        do_save(save_path_, h);
        ImGui::CloseCurrentPopup();
      }
      ImGui::EndDisabled();
      ImGui::SameLine();
      if (ImGui::Button("Cancel", ImVec2(100, 0))) ImGui::CloseCurrentPopup();
      ImGui::EndPopup();
    }
    if (ImGui::BeginPopupModal("Export firmware DLC", nullptr, F)) {
      if (!dlc_path_[0]) std::snprintf(dlc_path_, sizeof dlc_path_, "%s", (h.pref + "MYMOD.DLC").c_str());
      ImGui::TextWrapped("Wraps this pack's firmware (the Firmware editor's patches and C mods) into a firmware DLC, "
                         "the kind the Furby installs over Bluetooth like fu001680.dlc.");
      ImGui::SetNextItemWidth(520);
      ImGui::InputText("File", dlc_path_, sizeof dlc_path_);
      const std::string up = furby::dlcedit::upload_name(dlc_path_);
      ImGui::TextDisabled("Upload name: %s", up.c_str());
      ImGui::Checkbox("Add a marker section (lets the mod find its own slot)", &dlc_tag_);
      if (dlc_tag_) {
        ImGui::SetNextItemWidth(160);
        ImGui::InputText("Section name", dlc_tag_name_, sizeof dlc_tag_name_);
        ImGui::SetNextItemWidth(340);
        ImGui::InputText("Contents", dlc_tag_text_, sizeof dlc_tag_text_);
      }
      if (!rom_.journal.empty())
        ImGui::TextColored(ImVec4(1, 0.7f, 0.3f, 1), "This pack has eye / sound / file edits: they are NOT in a firmware DLC.");
      ImGui::TextColored(ImVec4(1, 0.7f, 0.3f, 1), "Test it first (F5 boots this firmware). On a real Furby a broken firmware\n"
                                                    "may not boot; the app's deactivate (62 NN) only helps if it does.");
      ImGui::BeginDisabled(!dlc_path_[0]);
      if (ImGui::Button("Export", ImVec2(100, 0))) {
        FirmwareDlcReport rep;
        std::string err;
        if (export_firmware_dlc(rom_, dlc_path_, dlc_tag_ ? dlc_tag_name_ : "", dlc_tag_ ? dlc_tag_text_ : "", &rep, &err)) {
          char b[256];
          std::snprintf(b, sizeof b, "wrote %s: %zu bytes (firmware %zu), Adler-32 %08X, upload name %s",
                        base_name(dlc_path_).c_str(), rep.bytes, rep.firmware_bytes, rep.adler, rep.upload.c_str());
          dlc_result_ = std::string(b) + (rep.notes.empty() ? "" : "\n" + rep.notes);
          say(b);
        } else {
          dlc_result_ = "not exported: " + err;
          say(dlc_result_, true);
        }
      }
      ImGui::EndDisabled();
      ImGui::SameLine();
      if (ImGui::Button("Close", ImVec2(100, 0))) { dlc_result_.clear(); ImGui::CloseCurrentPopup(); }
      if (!dlc_result_.empty()) ImGui::TextWrapped("%s", dlc_result_.c_str());
      ImGui::EndPopup();
    }
    if (ImGui::BeginPopupModal("Create restore point", nullptr, F)) {
      ImGui::SetNextItemWidth(400);
      const bool enter = ImGui::InputTextWithHint("##pd", "description", point_desc_, sizeof point_desc_, ImGuiInputTextFlags_EnterReturnsTrue);
      if (ImGui::Button("Create", ImVec2(100, 0)) || enter) {
        add_point(point_desc_[0] ? point_desc_ : "Manual restore point");
        point_desc_[0] = 0;
        say("restore point #" + std::to_string(points_.size() - 1) + " created (kept with the pack when you save)");
        ImGui::CloseCurrentPopup();
      }
      ImGui::SameLine();
      if (ImGui::Button("Cancel", ImVec2(100, 0))) ImGui::CloseCurrentPopup();
      ImGui::EndPopup();
    }
    if (ImGui::BeginPopupModal("Restore ROM", nullptr, F)) {
      if (restore_ask_ >= 0 && restore_ask_ < int(points_.size())) {
        ImGui::Text("Restore the ROM to #%d: %s?", restore_ask_, points_[size_t(restore_ask_)].desc.c_str());
        ImGui::TextDisabled("Everything after it is undone. A restore point of the current state is made first,\n"
                           "so you can come back.");
      }
      if (ImGui::Button("Restore", ImVec2(100, 0))) {
        restore_to(size_t(restore_ask_));
        ImGui::CloseCurrentPopup();
      }
      ImGui::SameLine();
      if (ImGui::Button("Cancel", ImVec2(100, 0))) ImGui::CloseCurrentPopup();
      ImGui::EndPopup();
    }
    if (ImGui::BeginPopupModal("Go to sprite", nullptr, F)) {
      if (ImGui::IsWindowAppearing()) { goto_sprite_ = sprite_; ImGui::SetKeyboardFocusHere(); }
      ImGui::SetNextItemWidth(160);
      const bool enter = ImGui::InputInt("Sprite", &goto_sprite_, 1, 10, ImGuiInputTextFlags_EnterReturnsTrue);
      if (ImGui::Button("Go", ImVec2(100, 0)) || enter) {
        if (!buf_dirty() && !spr_.empty()) { sprite_ = std::clamp(goto_sprite_, 0, int(spr_.size()) - 1); frame_ = 0; }
        ImGui::CloseCurrentPopup();
      }
      ImGui::SameLine();
      if (ImGui::Button("Cancel", ImVec2(100, 0))) ImGui::CloseCurrentPopup();
      ImGui::EndPopup();
    }
    patch_popups(h);
    export_popup(h);
    remap_popup();
    delete_sprite_popup();
  }
  int patch_mode_ = 0, export_mode_ = 0, restore_ask_ = -1;

  void patch_popups(RomEditorHost& h) {
    const ImGuiWindowFlags F = ImGuiWindowFlags_AlwaysAutoResize;
    if (ImGui::BeginPopupModal("Create patch", nullptr, F)) {
      if (!patch_base_[0]) std::snprintf(patch_base_, sizeof patch_base_, "%s", h.default_pack.c_str());
      if (!patch_path_[0]) std::snprintf(patch_path_, sizeof patch_path_, "%s", (h.pref + "my-mod.fcpatch").c_str());
      ImGui::TextWrapped("A patch holds only what you changed against an unmodified ROM pack, so it can be shared and "
                         "applied to that ROM (File > Apply patch).");
      ImGui::SetNextItemWidth(480);
      ImGui::InputText("Unmodified ROM", patch_base_, sizeof patch_base_);
      ImGui::SetNextItemWidth(480);
      ImGui::InputText("Patch file", patch_path_, sizeof patch_path_);
      if (ImGui::Button("Create", ImVec2(100, 0))) {
        if (buf_dirty()) write_buf();
        furby::RomImage base;
        std::string err;
        std::vector<uint8_t> out;
        furby::patch::Summary s;
        if (!base.load(patch_base_, &err) || !furby::patch::make(base, rom_, &out, &s, &err)) {
          say(err, true);
        } else if (FILE* f = std::fopen(patch_path_, "wb")) {
          std::fwrite(out.data(), 1, out.size(), f);
          std::fclose(f);
          say("patch written: " + std::string(patch_path_) + " (" + std::to_string(s.files) + " files, " +
              std::to_string(s.bytes) + " bytes changed" + (s.firmware ? ", firmware settings" : "") + ")");
        } else {
          say(std::string("can't write ") + patch_path_, true);
        }
        ImGui::CloseCurrentPopup();
      }
      ImGui::SameLine();
      if (ImGui::Button("Cancel", ImVec2(100, 0))) ImGui::CloseCurrentPopup();
      ImGui::EndPopup();
    }
    if (ImGui::BeginPopupModal("Apply patch", nullptr, F)) {
      ImGui::SetNextItemWidth(480);
      ImGui::InputText("Patch file", patch_path_, sizeof patch_path_);
      ImGui::Checkbox("Apply even if this ROM isn't the one the patch was made from", &patch_force_);
      if (ImGui::Button("Apply", ImVec2(100, 0))) {
        std::vector<uint8_t> d;
        std::string err;
        if (FILE* f = std::fopen(patch_path_, "rb")) {
          uint8_t b[65536];
          for (size_t n; (n = std::fread(b, 1, sizeof b, f)) > 0;) d.insert(d.end(), b, b + n);
          std::fclose(f);
          add_point("Before applying " + base_name(patch_path_));
          furby::patch::Summary s;
          op_begin();
          if (furby::patch::apply(rom_, d, patch_force_, &s, &err)) {
            std::snprintf(script_buf_.data(), script_buf_.size(), "%s", rom_.script.c_str());
            say("applied " + base_name(patch_path_) + ": " + std::to_string(s.files) + " files, " + std::to_string(s.bytes) + " bytes" +
                (s.firmware ? ", firmware settings" : ""));
          } else {
            say(err, true);
          }
          op_end("apply patch");
        } else {
          say(std::string("can't read ") + patch_path_, true);
        }
        ImGui::CloseCurrentPopup();
      }
      ImGui::SameLine();
      if (ImGui::Button("Cancel", ImVec2(100, 0))) ImGui::CloseCurrentPopup();
      ImGui::EndPopup();
    }
  }

  // Composes a frame (palette applied, transparent -> alpha 0) as 128x128 ARGB.
  bool frame_argb(const furby::eyegfx::SprFrame& f, int pal, std::vector<uint32_t>* out) {
    std::vector<uint8_t> eye(128 * 128, 0);
    for (int q = 0; q < f.n; ++q) {
      uint8_t idx[4096];
      if (read_cel(f.cel[q], idx)) furby::eyegfx::place_cel(idx, unsigned(q), f.attr[q], eye.data());
    }
    uint16_t p[64];
    if (!read_pal_n(pal, p)) return false;
    out->resize(eye.size());
    for (size_t i = 0; i < eye.size(); ++i) (*out)[i] = (p[eye[i] & 63] & 0x8000) ? 0 : furby::eyegfx::to_argb(p[eye[i] & 63]);
    return true;
  }
  bool read_pal_n(int n, uint16_t pal[64]) {
    std::vector<uint8_t> pb;
    std::string err;
    if (n < 0 || !rom_.read_range(pal_for(cel_file()), uint32_t(n) * 128, 128, &pb, &err)) return false;
    for (int i = 0; i < 64; ++i) pal[i] = uint16_t(pb[2 * i] | pb[2 * i + 1] << 8);
    return true;
  }
  void export_popup(RomEditorHost& h) {
    if (!ImGui::BeginPopupModal("Export PNG", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) return;
    if (!export_path_[0]) std::snprintf(export_path_, sizeof export_path_, "%s", (h.pref + "sprite.png").c_str());
    ImGui::Text(export_mode_ == 1 ? "The frame in the main view, 128x128 (transparent colours stay transparent)"
                                  : "Every frame of the sprite, side by side (8 per row)");
    ImGui::SetNextItemWidth(480);
    ImGui::InputText("##ep", export_path_, sizeof export_path_);
    if (ImGui::Button("Export", ImVec2(100, 0))) {
      std::string err;
      std::vector<uint32_t> px;
      unsigned W = 128, H = 128;
      if (export_mode_ == 1) {
        uint16_t pal[64];
        read_pal(pal);
        const int s = side();
        W = H = unsigned(s);
        px.resize(size_t(s) * s);
        for (size_t i = 0; i < px.size(); ++i) px[i] = (pal[buf_[i] & 63] & 0x8000) ? 0 : furby::eyegfx::to_argb(pal[buf_[i] & 63]);
      } else if (const auto* f = cur_frame()) {
        (void)f;
        const auto& rec = spr_[size_t(sprite_)];
        const unsigned n = unsigned(rec.frames.size()), cols = std::min(8u, n), rows = (n + 7) / 8;
        W = cols * 128;
        H = rows * 128;
        px.assign(size_t(W) * H, 0);
        for (unsigned k = 0; k < n; ++k) {
          std::vector<uint32_t> fr;
          frame_argb(rec.frames[k], rec.palette(), &fr);
          for (unsigned y = 0; y < 128; ++y)
            for (unsigned x = 0; x < 128; ++x) px[size_t((k / 8) * 128 + y) * W + (k % 8) * 128 + x] = fr[y * 128 + x];
        }
      }
      if (!px.empty() && furby::png::write(export_path_, W, H, px, &err)) say(std::string("exported ") + export_path_);
      else say(err.empty() ? "nothing to export" : err, true);
      ImGui::CloseCurrentPopup();
    }
    ImGui::SameLine();
    if (ImGui::Button("Cancel", ImVec2(100, 0))) ImGui::CloseCurrentPopup();
    ImGui::EndPopup();
  }

  // ---- floating windows
  bool begin_win(Win w, const char* title, ImVec2 pos, ImVec2 size) {
    if (!win_[w]) return false;
    const ImGuiViewport* vp = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(ImVec2(vp->WorkPos.x + pos.x, vp->WorkPos.y + pos.y), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(size, ImGuiCond_FirstUseEver);
    if (!ImGui::Begin(title, &win_[w])) {
      ImGui::End();
      return false;
    }
    return true;
  }
  void windows(RomEditorHost& h) {
    if (!rom_.loaded()) return;
    if (begin_win(WComposer, "Sprite Composer", ImVec2(470, 60), ImVec2(780, 700))) { composer_window(); ImGui::End(); }
    if (begin_win(WCelSheet, "Cel Sheet", ImVec2(40, 110), ImVec2(560, 660))) { celsheet_window(); ImGui::End(); }
    if (begin_win(WPalette, "Palette Editor", ImVec2(560, 90), ImVec2(560, 660))) { palette_window(); ImGui::End(); }
    if (begin_win(WSound, "Sound Editor", ImVec2(80, 110), ImVec2(980, 600))) { audio_tab(h); ImGui::End(); }
    else stop_audio();
    if (begin_win(WFirmware, "Firmware", ImVec2(60, 70), ImVec2(1180, 700))) { firmware_tab(); ImGui::End(); }
    if (begin_win(WFiles, "NAND Files", ImVec2(160, 120), ImVec2(720, 480))) { files_tab(); ImGui::End(); }
    if (begin_win(WRestore, "Restore Points", ImVec2(200, 140), ImVec2(700, 380))) { restore_window(); ImGui::End(); }
    if (begin_win(WAnalyze, "Analyze Resources", ImVec2(240, 90), ImVec2(560, 600))) { analyze_window(); ImGui::End(); }
    if (begin_win(WOptions, "Options", ImVec2(300, 160), ImVec2(480, 340))) { options_window(h); ImGui::End(); }
    if (begin_win(WHelp, "Mouse and keyboard", ImVec2(260, 80), ImVec2(640, 620))) { help_window(); ImGui::End(); }
  }

  void restore_window() {
    ImGui::TextWrapped("Restore points record the ROM as it was: one is made when the pack is opened and (by default) "
                       "on every save, and you can add your own. They are saved next to the pack (PACK.frestore), so "
                       "you can go back to any of them in a later session too.");
    if (ImGui::BeginTable("##pts", 4, ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY | ImGuiTableFlags_BordersInnerV,
                          ImVec2(-1, ImGui::GetContentRegionAvail().y - 60))) {
      ImGui::TableSetupScrollFreeze(0, 1);
      ImGui::TableSetupColumn("#", ImGuiTableColumnFlags_WidthFixed, 30);
      ImGui::TableSetupColumn("when", ImGuiTableColumnFlags_WidthFixed, 150);
      ImGui::TableSetupColumn("description");
      ImGui::TableSetupColumn("changes", ImGuiTableColumnFlags_WidthFixed, 70);
      ImGui::TableHeadersRow();
      for (int i = int(points_.size()) - 1; i >= 0; --i) {
        const auto& p = points_[size_t(i)];
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        char l[16];
        std::snprintf(l, sizeof l, "%d", i);
        if (ImGui::Selectable(l, restore_sel_ == i, ImGuiSelectableFlags_SpanAllColumns)) restore_sel_ = i;
        if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) dlg_restore_ = i;
        ImGui::TableNextColumn();
        ImGui::TextUnformatted(p.when.c_str());
        ImGui::TableNextColumn();
        ImGui::TextUnformatted(p.desc.c_str());
        ImGui::TableNextColumn();
        const uint64_t prev = i ? points_[size_t(i - 1)].journal : 0;
        ImGui::Text("%d", int(p.journal - std::min(prev, p.journal)));
      }
      ImGui::EndTable();
    }
    if (ImGui::Button("Create restore point...")) dlg_point_ = true;
    ImGui::SameLine();
    ImGui::BeginDisabled(restore_sel_ < 0 || restore_sel_ >= int(points_.size()));
    if (ImGui::Button("Restore ROM to the selected point...")) dlg_restore_ = restore_sel_;
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::Checkbox("Restore point on every save", &opt_point_on_save_);
    ImGui::TextDisabled("%d writes recorded since the pack's first edit", int(rom_.journal.size()));
  }

  void options_window(RomEditorHost& h) {
    if (ImGui::SliderFloat("Animation preview rate", &anim_fps_, 1, 30, "%.0f frames/s")) save_prefs(h.pref);
    ImGui::TextDisabled("Preview only: the firmware's eye timing is not stored in the .SPR file.");
    if (ImGui::Checkbox("Create a restore point on every save", &opt_point_on_save_)) save_prefs(h.pref);
    if (h.test_len) {
      int len = *h.test_len;
      ImGui::SetNextItemWidth(200);
      if (ImGui::SliderInt("Test length", &len, 30, 600, "%d s")) {
        *h.test_len = len;
        if (h.settings_changed) h.settings_changed();
      }
      ImGui::TextDisabled("A test session ends by itself after this long.");
    }
    ImGui::SeparatorText("Firmware editing");
    int fm = fw_legacy_ ? 1 : 0;
    bool fch = ImGui::RadioButton("C##opt", &fm, 0);
    ImGui::SameLine();
    fch |= ImGui::RadioButton("Assembly (legacy)##opt", &fm, 1);
    if (fch) { fw_legacy_ = fm == 1; save_prefs(h.pref); }
    ImGui::TextDisabled(fw_legacy_ ? "The Firmware window edits instructions and the patch script in assembly."
                                   : "The Firmware window shows functions as C, builds your C source and hooks in C.");
    ImGui::Separator();
    if (ImGui::SliderInt("Default zoom", &zoom_, 2, 8)) save_prefs(h.pref);
    if (ImGui::Checkbox("Grid", &grid_)) save_prefs(h.pref);
  }

  void help_window() {
    static const char* const kRows[][2] = {
        {"Everywhere", ""},
        {"Ctrl+O / Ctrl+S / Ctrl+Shift+S", "open / save / save as"},
        {"F5", "test the ROM in the emulator"},
        {"Ctrl+Z / Ctrl+Y", "undo / redo (drawing first, then ROM edits in any editor)"},
        {"F1 F2 F3 F4 F6 F7", "help, composer, cel sheet, palettes, sound, firmware"},
        {"F8 / F9", "grid / write the eye drawing to the ROM"},
        {"Main view", ""},
        {"left / right click", "draw / pick colour (tools: B pencil, E eraser, G fill, L line, R rect, I picker)"},
        {"Page Up / Page Down", "previous / next sprite"},
        {", / .", "previous / next frame"},
        {"Space", "animate the frames"},
        {"Ctrl+G", "go to sprite number"},
        {"Sprite Composer", ""},
        {"left click", "select a quadrant (Ctrl: add to the selection)"},
        {"right click", "put the Cel Sheet's selected cel there"},
        {"double click", "show that cel in the Cel Sheet"},
        {"Ctrl+C / Ctrl+V", "copy / paste the frame's layout (cels and flips)"},
        {"Cel Sheet", ""},
        {"left / double click", "select a cel / edit it in the main view"},
        {"right click", "copy the selected cel's pixels onto this cel"},
        {"Ctrl+click / Ctrl+right click", "copy a cel to / paste it from the clipboard"},
        {"Page Up / Page Down", "palette used to view the cels"},
        {"Up / Down", "previous / next page"},
        {"zoomed cel: left / right", "paint the FG / BG colour (Ctrl: pick)"},
        {"Shift+arrows", "shift the selected cel by one pixel"},
        {"Palette Editor", ""},
        {"left click", "edit the colour"},
        {"middle click or F2", "type the colour (RRGGBB, or $XXXX for the native 15-bit value)"},
        {"Ctrl+click / Ctrl+right click", "copy / paste one colour (Alt: the whole palette)"},
        {"Alt+right click twice", "gradient between two colours (Shift: down the palettes)"},
    };
    if (ImGui::BeginTable("##keys", 2, ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerV)) {
      ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 230);
      for (const auto& r : kRows) {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        if (!r[1][0]) ImGui::TextColored(ImVec4(0.75f, 0.6f, 1, 1), "%s", r[0]);
        else ImGui::TextUnformatted(r[0]);
        ImGui::TableNextColumn();
        ImGui::TextDisabled("%s", r[1]);
      }
      ImGui::EndTable();
    }
  }

  // ---- textures
  SDL_Renderer* ren_ = nullptr;
  SDL_Texture *comp_tex_ = nullptr, *strip_tex_ = nullptr, *sheet_tex_ = nullptr, *cedit_tex_ = nullptr;
  std::vector<long> comp_key_, strip_key_, sheet_key_;
  // Upload ARGB pixels (alpha 0 = transparent -> checkerboard) into a streaming texture of that size.
  SDL_Texture* upload(SDL_Texture*& t, int w, int h, std::vector<uint32_t> px, int checker = 4) {
    for (int y = 0; y < h; ++y)
      for (int x = 0; x < w; ++x) {
        uint32_t& c = px[size_t(y) * w + x];
        if (!(c >> 24)) c = (((x / checker) + (y / checker)) & 1) ? 0xFF505058 : 0xFF404048;
      }
    if (t) {
      int tw, th;
      SDL_QueryTexture(t, nullptr, nullptr, &tw, &th);
      if (tw != w || th != h) { SDL_DestroyTexture(t); t = nullptr; }
    }
    if (!t && ren_) t = SDL_CreateTexture(ren_, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, w, h);
    if (t) SDL_UpdateTexture(t, nullptr, px.data(), w * 4);
    return t;
  }
  bool write_cel(int c, const uint8_t idx[4096]) {
    uint8_t enc[3072];
    furby::eyegfx::encode_cel(idx, enc);
    std::string err;
    if (!rom_.write_range(cel_file(), uint32_t(c) * 3072, enc, 3072, &err)) return say(err, true), false;
    return true;
  }

  // ---- sprite table writes (same size, in place)
  std::map<std::string, std::vector<uint8_t>> spr_backup_, pal_backup_;  // file as it was before the first edit
  void backup(std::map<std::string, std::vector<uint8_t>>& m, const std::string& f) {
    if (m.count(f)) return;
    std::string err;
    rom_.read(f, &m[f], &err);
  }
  bool spr_write(uint32_t word, uint16_t v) {
    backup(spr_backup_, spr_for(cel_file()));
    const uint8_t b[2] = {uint8_t(v), uint8_t(v >> 8)};
    std::string err;
    if (!rom_.write_range(spr_for(cel_file()), word * 2, b, 2, &err)) return say(err, true), false;
    return true;
  }
  // Quadrant q of frame (sprite s, frame f): new cel and flip bits (the attribute's other bits are kept).
  bool set_quadrant(int s, int f, int q, int cel, uint16_t flips) {
    const auto& fr = spr_[size_t(s)].frames[size_t(f)];
    if (q >= fr.n) return false;
    if (cel < 0 || cel >= int(cel_count())) return say("cel " + std::to_string(cel) + " doesn't exist (this set has " + std::to_string(cel_count()) + ")", true), false;
    const uint16_t attr = uint16_t((fr.attr[q] & ~(furby::eyegfx::kFlipH | furby::eyegfx::kFlipV)) | flips);
    bool ok = true;
    if (fr.cel[q] != cel) ok &= spr_write(fr.at + 2 * unsigned(q), uint16_t(cel));
    if (fr.attr[q] != attr) ok &= spr_write(fr.at + 2 * unsigned(q) + 1, attr);
    return ok;
  }
  static uint16_t flips_of(uint16_t attr) { return attr & (furby::eyegfx::kFlipH | furby::eyegfx::kFlipV); }

  furby::eyegfx::SprFrame frame_clip_;
  int comp_sel_ = 1;  // selected quadrants (bit mask)
  void copy_frame() {
    if (const auto* f = cur_frame()) { frame_clip_ = *f; say("copied the layout of sprite " + std::to_string(sprite_) + " frame " + std::to_string(frame_)); }
  }
  void paste_frame() {
    const auto* f = cur_frame();
    if (!f || frame_clip_.n == 0 || buf_dirty()) return;
    op_begin();
    for (int q = 0; q < std::min(f->n, frame_clip_.n); ++q) set_quadrant(sprite_, frame_, q, frame_clip_.cel[q], flips_of(frame_clip_.attr[q]));
    op_end("paste frame layout");
  }

  void composer_window() {
    ensure_spr();
    if (spr_.empty()) return (void)ImGui::TextDisabled("%s: this graphics set has no sprite table.", spr_err_.c_str());
    // sprite list (like a level list): ID, frames, palette
    ImGui::BeginChild("##sprlist", ImVec2(170, 0), ImGuiChildFlags_Borders);
    ImGui::TextDisabled(" ID   frames  pal");
    ImGuiListClipper lc;
    lc.Begin(int(spr_.size()));
    while (lc.Step())
      for (int i = lc.DisplayStart; i < lc.DisplayEnd; ++i) {
        char l[48];
        std::snprintf(l, sizeof l, "%4d   %4d   %3d", i, int(spr_[size_t(i)].frames.size()), spr_[size_t(i)].palette());
        if (ImGui::Selectable(l, i == sprite_) && !buf_dirty() && i != sprite_) { sprite_ = i; frame_ = 0; }
      }
    if (scroll_to_sprite_) {
      ImGui::SetScrollY(std::max(0.f, sprite_ * ImGui::GetTextLineHeightWithSpacing() - 100));
      scroll_to_sprite_ = false;
    }
    ImGui::EndChild();
    ImGui::SameLine();
    ImGui::BeginChild("##cbody");
    composer_body();
    ImGui::EndChild();
  }
  bool scroll_to_sprite_ = false;

  // ---- structural edits: the .SPR is rebuilt (serialize_spr) and may change size
  // RAM regions the firmware copies .SPR files into (F_07EB8A's fixed addresses; measured at 40 s):
  // Base 0x7B7610-0x827AF0 = 460,000 words, each personality band 345,000 words.
  uint32_t spr_cap_bytes() const {
    const std::string f = cel_file();
    if (f.find("/Personalities/Base/") != std::string::npos) return 460000u * 2;
    if (f.find("/Personalities/") != std::string::npos) return 345000u * 2;
    return 0;  // region not known: no growth past the original size
  }
  uint32_t file_size(const std::string& p) const {
    for (const auto& f : rom_.files())
      if (f.path == p) return f.size;
    return 0;
  }
  bool spr_rewrite(const std::vector<furby::eyegfx::SprRecord>& recs, const std::string& label) {
    if (buf_dirty()) return say("write (F9) or revert the main view's drawing first", true), false;
    for (const auto& r : recs)
      if (r.frames.empty()) return say("a sprite needs at least one frame", true), false;
    const std::string f = spr_for(cel_file());
    backup(spr_backup_, f);
    const auto bytes = furby::eyegfx::serialize_spr(recs);
    uint32_t cap = spr_cap_bytes();
    if (!cap) cap = uint32_t(spr_backup_[f].size());
    if (bytes.size() > cap)
      return say(base_name(f) + " would be " + std::to_string(bytes.size() / 1024) + " KB; the firmware's RAM region for it holds " +
                 std::to_string(cap / 1024) + " KB", true), false;
    std::string err;
    op_begin();
    const bool ok = rom_.replace_sized(f, bytes, &err);
    op_end(label);
    if (!ok) say(err, true);
    return ok;
  }
  static furby::eyegfx::SprFrame blank_frame(const furby::eyegfx::SprFrame& like) {
    furby::eyegfx::SprFrame b = like;
    b.n = 4;
    for (int q = 0; q < 4; ++q) {
      b.cel[q] = 0;
      b.attr[q] = uint16_t((q < like.n ? like.attr[q] : like.attr[0]) & ~(furby::eyegfx::kFlipH | furby::eyegfx::kFlipV));
    }
    return b;
  }
  void frame_op(int op) {  // 0 copy before, 1 copy after, 2 blank after, 3 delete, 4 move left, 5 move right
    if (sprite_ >= int(spr_.size())) return;
    auto recs = spr_;
    auto& fr = recs[size_t(sprite_)].frames;
    const int k = std::clamp(frame_, 0, int(fr.size()) - 1);
    std::string what;
    switch (op) {
      case 0: fr.insert(fr.begin() + k, fr[size_t(k)]); what = "copy frame " + std::to_string(k); break;
      case 1: fr.insert(fr.begin() + k + 1, fr[size_t(k)]); what = "copy frame " + std::to_string(k); break;
      case 2: fr.insert(fr.begin() + k + 1, blank_frame(fr[size_t(k)])); what = "blank frame"; break;
      case 3:
        if (fr.size() < 2) return say("the last frame of a sprite can't go (clear it, or delete the sprite)", true);
        fr.erase(fr.begin() + k);
        what = "delete frame " + std::to_string(k);
        break;
      case 4: if (k == 0) return; std::swap(fr[size_t(k)], fr[size_t(k - 1)]); what = "move frame"; break;
      case 5: if (k + 1 >= int(fr.size())) return; std::swap(fr[size_t(k)], fr[size_t(k + 1)]); what = "move frame"; break;
    }
    if (!spr_rewrite(recs, what + " (sprite " + std::to_string(sprite_) + ")")) return;
    const int n = int(recs[size_t(sprite_)].frames.size());
    frame_ = op == 1 || op == 2 || op == 5 ? std::min(k + 1, n - 1) : op == 4 ? k - 1 : std::min(k, n - 1);
    strip_key_ = {};
  }
  void sprite_op(int op, int other = -1) {  // 0 new blank, 1 duplicate, 2 swap with other, 3 delete (shift IDs), 4 clear
    if (sprite_ >= int(spr_.size())) return;
    auto recs = spr_;
    const auto cur = recs[size_t(sprite_)];
    std::string what;
    int sel = sprite_;
    switch (op) {
      case 0: {
        auto r = cur;
        r.frames = {blank_frame(cur.frames[0])};
        recs.push_back(r);
        sel = int(recs.size()) - 1;
        what = "new sprite " + std::to_string(sel);
        break;
      }
      case 1: recs.push_back(cur); sel = int(recs.size()) - 1; what = "duplicate sprite " + std::to_string(sprite_); break;
      case 2:
        if (other < 0 || other >= int(recs.size()) || other == sprite_) return;
        std::swap(recs[size_t(sprite_)], recs[size_t(other)]);
        sel = other;
        what = "swap sprites " + std::to_string(sprite_) + " and " + std::to_string(other);
        break;
      case 3:
        if (recs.size() < 2) return;
        recs.erase(recs.begin() + sprite_);
        sel = std::min(sprite_, int(recs.size()) - 1);
        what = "delete sprite " + std::to_string(sprite_);
        break;
      case 4: recs[size_t(sprite_)].frames = {blank_frame(cur.frames[0])}; what = "clear sprite " + std::to_string(sprite_); break;
    }
    if (!spr_rewrite(recs, what)) return;
    sprite_ = sel;
    frame_ = 0;
    scroll_to_sprite_ = true;
    say(what + (op == 3 && sel < int(recs.size()) ? " (later IDs moved down by one)" : ""));
  }

  void composer_body() {
    const bool locked = buf_dirty();
    if (locked) ImGui::TextColored(ImVec4(1, 0.8f, 0.3f, 1), "The main view has unwritten drawing: write it (F9) or revert it first.");
    ImGui::BeginDisabled(locked);
    ImGui::SetNextItemWidth(120);
    if (ImGui::InputInt("Sprite##c", &sprite_, 1, 10)) frame_ = 0;
    sprite_ = std::clamp(sprite_, 0, int(spr_.size()) - 1);
    const auto& rec = spr_[size_t(sprite_)];
    const int nf = int(rec.frames.size());
    frame_ = std::clamp(frame_, 0, nf - 1);
    ImGui::SameLine();
    ImGui::TextDisabled("of %d   %d frame%s", int(spr_.size()), nf, nf == 1 ? "" : "s");
    const int np = int(pal_count());
    ImGui::SetNextItemWidth(130);
    if (ImGui::BeginCombo("Palette##c", ("palette " + std::to_string(rec.palette())).c_str())) {
      for (int p = 0; p < np; ++p)
        if (ImGui::Selectable(("palette " + std::to_string(p)).c_str(), p == rec.palette())) {
          op_begin();
          spr_write(rec.at + 3, uint16_t(p * 64));
          op_end("sprite " + std::to_string(sprite_) + " palette");
        }
      ImGui::EndCombo();
    }
    ImGui::SameLine();
    ImGui::TextDisabled("loaded into palette RAM slot %d (record word 4)", rec.slot / 16);

    // frame strip: every frame at half size
    const int shown = std::min(nf, 160);
    const std::vector<long> skey = {person_, sprite_, long(rom_.journal.size())};
    if (strip_key_ != skey || !strip_tex_) {
      std::vector<uint32_t> px(size_t(shown) * 64 * 64, 0);
      for (int k = 0; k < shown; ++k) {
        std::vector<uint32_t> fr;
        if (!frame_argb(rec.frames[size_t(k)], rec.palette(), &fr)) continue;
        for (int y = 0; y < 64; ++y)
          for (int x = 0; x < 64; ++x) px[size_t(y) * shown * 64 + size_t(k) * 64 + size_t(x)] = fr[size_t(y * 2) * 128 + size_t(x * 2)];
      }
      upload(strip_tex_, shown * 64, 64, px, 4);
      strip_key_ = skey;
    }
    ImGui::BeginChild("##strip", ImVec2(-1, 64 + ImGui::GetStyle().ScrollbarSize + 8), ImGuiChildFlags_Borders, ImGuiWindowFlags_HorizontalScrollbar);
    const ImVec2 s0 = ImGui::GetCursorScreenPos();
    if (strip_tex_) ImGui::Image(reinterpret_cast<ImTextureID>(strip_tex_), ImVec2(float(shown * 64), 64));
    if (ImGui::IsItemHovered()) {
      const int k = int((ImGui::GetMousePos().x - s0.x) / 64);
      info_ = "frame " + std::to_string(k);
      if (ImGui::IsMouseClicked(ImGuiMouseButton_Left) && k >= 0 && k < shown) frame_ = k;
    }
    ImGui::GetWindowDrawList()->AddRect(ImVec2(s0.x + frame_ * 64, s0.y), ImVec2(s0.x + frame_ * 64 + 64, s0.y + 64), IM_COL32(255, 220, 80, 255), 0, 0, 2);
    ImGui::EndChild();

    const auto* f = cur_frame();
    if (!f) { ImGui::EndDisabled(); return; }
    // the frame, 2x
    const std::vector<long> ckey = {person_, sprite_, frame_, long(rom_.journal.size())};
    if (comp_key_ != ckey || !comp_tex_) {
      std::vector<uint32_t> fr;
      frame_argb(*f, rec.palette(), &fr);
      if (!fr.empty()) upload(comp_tex_, 128, 128, fr, 4);
      comp_key_ = ckey;
    }
    const float Z = 2;
    ImGui::BeginGroup();
    const ImVec2 p0 = ImGui::GetCursorScreenPos();
    if (comp_tex_) ImGui::Image(reinterpret_cast<ImTextureID>(comp_tex_), ImVec2(128 * Z, 128 * Z));
    else ImGui::Dummy(ImVec2(128 * Z, 128 * Z));
    ImDrawList* dl = ImGui::GetWindowDrawList();
    int hq = -1;
    if (ImGui::IsItemHovered()) {
      const ImVec2 m = ImGui::GetMousePos();
      const int mx = int((m.x - p0.x) / Z), my = int((m.y - p0.y) / Z);
      if (mx >= 0 && my >= 0 && mx < 128 && my < 128) hq = (my / 64) * 2 + mx / 64;
    }
    for (int q = 0; q < 4; ++q) {
      const ImVec2 a(p0.x + (q & 1) * 64 * Z, p0.y + (q >> 1) * 64 * Z), b(a.x + 64 * Z, a.y + 64 * Z);
      const bool sel = comp_sel_ & (1 << q);
      dl->AddRect(a, b, sel ? IM_COL32(255, 220, 80, 255) : q == hq ? IM_COL32(255, 255, 255, 180) : IM_COL32(255, 255, 255, 40), 0, 0, sel ? 2.f : 1.f);
      if (q < f->n) {
        char t[32];
        std::snprintf(t, sizeof t, "%d%s%s", f->cel[q], (f->attr[q] & furby::eyegfx::kFlipH) ? " H" : "", (f->attr[q] & furby::eyegfx::kFlipV) ? " V" : "");
        dl->AddText(ImVec2(a.x + 4, a.y + 3), IM_COL32(0, 0, 0, 220), t);
        dl->AddText(ImVec2(a.x + 3, a.y + 2), IM_COL32(255, 230, 120, 255), t);
      }
    }
    if (hq >= 0 && hq < f->n) {
      const int c = f->cel[hq];
      info_ = "quadrant " + std::to_string(hq) + ": cel " + std::to_string(c) +
              (size_t(c) < cel_uses_.size() ? ", shown " + std::to_string(cel_uses_[size_t(c)]) + " times in this set" : "");
      const bool ctrl = ImGui::GetIO().KeyCtrl;
      if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
        sheet_sel_ = c;
        sheet_page_ = c / 32;
        win_[WCelSheet] = true;
      } else if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
        comp_sel_ = ctrl ? (comp_sel_ ^ (1 << hq)) : (1 << hq);
      }
      if (ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
        if (sheet_sel_ < 0) {
          say("select a cel in the Cel Sheet first (right click pastes it here)", true);
        } else {
          op_begin();
          const int mask = (comp_sel_ & (1 << hq)) ? comp_sel_ : (1 << hq);
          for (int q = 0; q < f->n; ++q)
            if (mask & (1 << q)) set_quadrant(sprite_, frame_, q, sheet_sel_, flips_of(f->attr[q]));
          op_end("put cel " + std::to_string(sheet_sel_) + " in the frame");
        }
      }
    }
    ImGui::EndGroup();
    ImGui::SameLine();
    // quadrant controls (like the four 8x8 numbers + flips of a 16x16 tile)
    ImGui::BeginGroup();
    static const char* const kQ[4] = {"top left", "top right", "bottom left", "bottom right"};
    for (int q = 0; q < f->n; ++q) {
      ImGui::PushID(q);
      const bool sel = comp_sel_ & (1 << q);
      ImGui::TextColored(sel ? ImVec4(1, 0.86f, 0.3f, 1) : ImVec4(0.8f, 0.8f, 0.85f, 1), "%s", kQ[q]);
      int c = f->cel[q];
      ImGui::SetNextItemWidth(110);
      if (ImGui::InputInt("cel", &c, 1, 10, ImGuiInputTextFlags_EnterReturnsTrue) && c != f->cel[q]) {
        op_begin();
        set_quadrant(sprite_, frame_, q, c, flips_of(f->attr[q]));
        op_end("cel of quadrant " + std::to_string(q));
      }
      bool fh = f->attr[q] & furby::eyegfx::kFlipH, fv = f->attr[q] & furby::eyegfx::kFlipV;
      bool ch = ImGui::Checkbox("flip X", &fh);
      ImGui::SameLine();
      ch |= ImGui::Checkbox("flip Y", &fv);
      if (ch) {
        op_begin();
        set_quadrant(sprite_, frame_, q, f->cel[q], uint16_t((fh ? furby::eyegfx::kFlipH : 0) | (fv ? furby::eyegfx::kFlipV : 0)));
        op_end("flip quadrant " + std::to_string(q));
      }
      ImGui::PopID();
    }
    ImGui::EndGroup();
    ImGui::Separator();
    if (ImGui::Button("Remap cels...")) dlg_remap_ = true;
    ImGui::SameLine();
    if (ImGui::Button("Copy layout")) copy_frame();
    ImGui::SameLine();
    ImGui::BeginDisabled(frame_clip_.n == 0);
    if (ImGui::Button("Paste layout")) paste_frame();
    ImGui::EndDisabled();
    ImGui::SameLine();
    const std::string sf = spr_for(cel_file());
    ImGui::BeginDisabled(!spr_backup_.count(sf));
    if (ImGui::Button("Reload sprite table")) {
      std::string err;
      op_begin();
      if (!rom_.replace_sized(sf, spr_backup_[sf], &err)) say(err, true);
      op_end("reload " + base_name(sf));
      say("sprite table back to how it was opened (Undo brings your changes back)");
    }
    ImGui::EndDisabled();
    ImGui::EndDisabled();
    if (ImGui::IsWindowFocused(ImGuiFocusedFlags_RootAndChildWindows) && !ImGui::GetIO().WantTextInput && ImGui::GetIO().KeyCtrl) {
      if (ImGui::IsKeyPressed(ImGuiKey_C, false)) copy_frame();
      if (ImGui::IsKeyPressed(ImGuiKey_V, false)) paste_frame();
    }
    ImGui::TextDisabled("left: select   right: put the Cel Sheet's cel   double: show in the Cel Sheet");
    ImGui::SeparatorText("Animation");
    ImGui::BeginDisabled(locked);
    ImGui::TextDisabled("Frames of sprite %d (frame %d selected)", sprite_, frame_);
    if (ImGui::Button("Copy before")) frame_op(0);
    ImGui::SameLine();
    if (ImGui::Button("Copy after")) frame_op(1);
    ImGui::SameLine();
    if (ImGui::Button("Blank after")) frame_op(2);
    ImGui::SameLine();
    if (ImGui::Button("Delete frame")) frame_op(3);
    ImGui::SameLine();
    if (ImGui::ArrowButton("##fl", ImGuiDir_Left)) frame_op(4);
    ImGui::SameLine();
    if (ImGui::ArrowButton("##fr", ImGuiDir_Right)) frame_op(5);
    ImGui::SameLine();
    ImGui::TextDisabled("move");
    ImGui::TextDisabled("Sprites");
    if (ImGui::Button("New sprite")) sprite_op(0);
    ImGui::SameLine();
    if (ImGui::Button("Duplicate")) sprite_op(1);
    ImGui::SameLine();
    ImGui::SetNextItemWidth(90);
    ImGui::InputInt("##swapto", &swap_to_, 0, 0);
    ImGui::SameLine();
    if (ImGui::Button("Swap with ID")) sprite_op(2, swap_to_);
    ImGui::SameLine();
    if (ImGui::Button("Delete sprite...")) dlg_delspr_ = true;
    ImGui::EndDisabled();
    // space
    const std::string sfile = spr_for(cel_file());
    const uint32_t cap = spr_cap_bytes();
    ImGui::TextDisabled("%s: %u KB%s   NAND free: %llu KB", base_name(sfile).c_str(), file_size(sfile) / 1024,
                        cap ? (" of " + std::to_string(cap / 1024) + " KB RAM region").c_str() : " (can't grow: RAM region unknown)",
                        (unsigned long long)(rom_.free_bytes() / 1024));
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
    ImGui::TextWrapped("The firmware plays sprites by ID. A new ID plays only when something asks for it: to see a new "
                       "animation on the Furby, put it under an ID it plays (Swap with ID), or edit that sprite's frames.");
    ImGui::PopStyleColor();
  }
  int swap_to_ = 0;
  bool dlg_delspr_ = false;
  void delete_sprite_popup() {
    if (dlg_delspr_) { ImGui::OpenPopup("Delete sprite"); dlg_delspr_ = false; }
    if (!ImGui::BeginPopupModal("Delete sprite", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) return;
    const bool last = sprite_ == int(spr_.size()) - 1;
    if (last) {
      ImGui::Text("Delete sprite %d (the last ID)?", sprite_);
    } else {
      ImGui::Text("Delete sprite %d?", sprite_);
      ImGui::TextColored(ImVec4(1, 0.75f, 0.3f, 1), "Sprites %d-%d move down to %d-%d. The firmware asks for animations by ID,\n"
                         "so everything it plays from %d on would show the wrong animation.\n"
                         "Clear keeps every ID: the sprite becomes one blank frame.", sprite_ + 1, int(spr_.size()) - 1, sprite_,
                         int(spr_.size()) - 2, sprite_ + 1);
    }
    if (ImGui::Button(last ? "Delete" : "Delete and shift IDs")) { sprite_op(3); ImGui::CloseCurrentPopup(); }
    ImGui::SameLine();
    if (ImGui::Button("Clear (keep IDs)")) { sprite_op(4); ImGui::CloseCurrentPopup(); }
    ImGui::SameLine();
    if (ImGui::Button("Cancel")) ImGui::CloseCurrentPopup();
    ImGui::EndPopup();
  }

  // ---- remap dialog
  char remap_text_[1024] = "";
  int remap_scope_ = 1;  // 0 selected quadrants, 1 this frame, 2 all frames of this sprite, 3 every sprite
  // Calls fn(sprite, frame, quadrant) for every quadrant in the scope.
  template <class Fn>
  void for_scope(int scope, Fn fn) {
    if (spr_.empty()) return;
    for (int s = 0; s < int(spr_.size()); ++s) {
      if (scope < 3 && s != sprite_) continue;
      for (int f = 0; f < int(spr_[size_t(s)].frames.size()); ++f) {
        if (scope < 2 && f != frame_) continue;
        for (int q = 0; q < spr_[size_t(s)].frames[size_t(f)].n; ++q)
          if (scope != 0 || (comp_sel_ & (1 << q))) fn(s, f, q);
      }
    }
  }
  void remap_popup() {
    if (!ImGui::BeginPopupModal("Remap cels", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) return;
    ImGui::TextDisabled("Pairs of source,destination (decimal or 0x hex), comma or line separated:\n"
                       "  12,40   cel 12 -> 40        12-15,40     cels 12-15 -> 40\n"
                       "  12-15,+100   add 100        12-15,-3     subtract 3\n"
                       "  12-15,M200   move the range to start at 200\n"
                       "Sources mean the cels before remapping; the last matching rule wins.");
    ImGui::InputTextMultiline("##rr", remap_text_, sizeof remap_text_, ImVec2(460, 90));
    ImGui::RadioButton("selected quadrants", &remap_scope_, 0);
    ImGui::SameLine();
    ImGui::RadioButton("this frame", &remap_scope_, 1);
    ImGui::SameLine();
    ImGui::RadioButton("this sprite", &remap_scope_, 2);
    ImGui::SameLine();
    ImGui::RadioButton("every sprite", &remap_scope_, 3);
    std::vector<furby::eyegfx::RemapRule> rules;
    std::string err;
    const bool ok = remap_text_[0] && furby::eyegfx::parse_remap(remap_text_, &rules, &err);
    int changes = 0, bad = 0;
    if (ok)
      for_scope(remap_scope_, [&](int s, int f, int q) {
        const int c = spr_[size_t(s)].frames[size_t(f)].cel[q], n = furby::eyegfx::apply_remap(rules, c);
        if (n != c) ++changes;
        if (n < 0 || n >= int(cel_count())) ++bad;
      });
    if (remap_text_[0] && !ok) ImGui::TextColored(ImVec4(1, 0.45f, 0.35f, 1), "%s", err.c_str());
    else if (ok) ImGui::Text("%d quadrant%s would change%s", changes, changes == 1 ? "" : "s", bad ? "" : ".");
    if (bad) {
      ImGui::SameLine();
      ImGui::TextColored(ImVec4(1, 0.45f, 0.35f, 1), "; %d would point past the last cel (%d)", bad, int(cel_count()) - 1);
    }
    ImGui::BeginDisabled(!ok || !changes || bad || buf_dirty());
    if (ImGui::Button("Apply", ImVec2(100, 0))) {
      op_begin();
      for_scope(remap_scope_, [&](int s, int f, int q) {
        const auto& fr = spr_[size_t(s)].frames[size_t(f)];
        const int n = furby::eyegfx::apply_remap(rules, fr.cel[q]);
        if (n != fr.cel[q]) set_quadrant(s, f, q, n, flips_of(fr.attr[q]));
      });
      op_end("remap cels");
      say("remapped " + std::to_string(changes) + " quadrants");
      ImGui::CloseCurrentPopup();
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
    if (ImGui::Button("Close", ImVec2(100, 0))) ImGui::CloseCurrentPopup();
    ImGui::EndPopup();
  }

  // ---- cel sheet (the 8x8 tile editor's counterpart)
  int sheet_page_ = 0, sheet_pal_ = -1, sheet_sel_ = -1, fg_ = 1, bg_ = 0;
  std::vector<uint8_t> cel_clip_, sheet_edit_;
  int sheet_edit_key_ = -1;
  bool sheet_painting_ = false, sheet_paint_dirty_ = false;
  uint8_t cmap_[64] = {};
  bool cmap_init_ = false;
  int add_cels_n_ = 1;
  // New cels go at the end of the .CEL (all transparent); the file grows into free filesystem space.
  bool add_cels(int n) {
    const std::string f = cel_file();
    const uint32_t size = file_size(f), first = size / 3072;
    uint16_t pal[64] = {};
    read_pal_n(std::max(0, sheet_pal_), pal);
    uint8_t idx[4096], enc[3072];
    std::memset(idx, transparent_index(pal), sizeof idx);
    furby::eyegfx::encode_cel(idx, enc);
    std::string err;
    op_begin();
    bool ok = rom_.resize(f, size + uint32_t(n) * 3072, &err);
    for (int k = 0; ok && k < n; ++k) ok = rom_.write_range(f, size + uint32_t(k) * 3072, enc, 3072, &err);
    op_end("add " + std::to_string(n) + " cel" + (n > 1 ? "s" : ""));
    if (!ok) return say(err, true), false;
    spr_person_ = -1;  // cel count changed
    sheet_sel_ = int(first);
    sheet_page_ = sheet_sel_ / 32;
    say("added cel" + std::string(n > 1 ? "s " : " ") + std::to_string(first) + (n > 1 ? "-" + std::to_string(first + uint32_t(n) - 1) : "") +
        " (transparent): draw on them here or in the main view, then put them in a frame with the Sprite Composer");
    return true;
  }
  bool remove_last_cel() {
    const std::string f = cel_file();
    const uint32_t size = file_size(f);
    if (size < 3072) return false;
    std::string err;
    op_begin();
    const bool ok = rom_.resize(f, size - 3072, &err);
    op_end("remove cel " + std::to_string(size / 3072 - 1));
    if (!ok) return say(err, true), false;
    spr_person_ = -1;
    if (sheet_sel_ >= int(size / 3072) - 1) sheet_sel_ = -1;
    return true;
  }
  bool cel_op(int c, const char* label, const std::function<void(uint8_t*)>& fn) {
    uint8_t idx[4096];
    if (!read_cel(uint32_t(c), idx)) return false;
    fn(idx);
    op_begin();
    const bool ok = write_cel(c, idx);
    op_end(std::string(label) + " cel " + std::to_string(c));
    return ok;
  }
  void celsheet_window() {
    ensure_spr();
    const int nc = int(cel_count()), np = int(pal_count()), pages = std::max(1, (nc + 31) / 32);
    if (!cmap_init_) { for (int i = 0; i < 64; ++i) cmap_[i] = uint8_t(i); cmap_init_ = true; }
    if (sheet_pal_ < 0) sheet_pal_ = pal_;
    const bool focus = ImGui::IsWindowFocused(ImGuiFocusedFlags_RootAndChildWindows) && !ImGui::GetIO().WantTextInput;
    if (focus) {
      if (ImGui::IsKeyPressed(ImGuiKey_PageUp)) --sheet_pal_;
      if (ImGui::IsKeyPressed(ImGuiKey_PageDown)) ++sheet_pal_;
      if (!ImGui::GetIO().KeyShift) {
        if (ImGui::IsKeyPressed(ImGuiKey_UpArrow)) --sheet_page_;
        if (ImGui::IsKeyPressed(ImGuiKey_DownArrow)) ++sheet_page_;
      } else if (sheet_sel_ >= 0) {
        int dx = 0, dy = 0;
        if (ImGui::IsKeyPressed(ImGuiKey_LeftArrow)) dx = -1;
        if (ImGui::IsKeyPressed(ImGuiKey_RightArrow)) dx = 1;
        if (ImGui::IsKeyPressed(ImGuiKey_UpArrow)) dy = -1;
        if (ImGui::IsKeyPressed(ImGuiKey_DownArrow)) dy = 1;
        if (dx || dy) cel_op(sheet_sel_, "shift", [&](uint8_t* p) {
          uint8_t o[4096];
          for (int y = 0; y < 64; ++y)
            for (int x = 0; x < 64; ++x) o[y * 64 + x] = p[((y - dy + 64) % 64) * 64 + (x - dx + 64) % 64];
          std::memcpy(p, o, 4096);
        });
      }
    }
    sheet_pal_ = std::clamp(sheet_pal_, 0, std::max(0, np - 1));
    sheet_page_ = std::clamp(sheet_page_, 0, pages - 1);
    ImGui::SetNextItemWidth(110);
    ImGui::InputInt("Page", &sheet_page_);
    ImGui::SameLine();
    ImGui::TextDisabled("of %d", pages);
    ImGui::SameLine();
    ImGui::SetNextItemWidth(110);
    ImGui::InputInt("Palette##s", &sheet_pal_);
    ImGui::SameLine();
    int go = std::max(0, sheet_sel_);
    ImGui::SetNextItemWidth(110);
    if (ImGui::InputInt("Cel##go", &go, 1, 32, ImGuiInputTextFlags_EnterReturnsTrue)) {
      sheet_sel_ = std::clamp(go, 0, nc - 1);
      sheet_page_ = sheet_sel_ / 32;
    }
    sheet_pal_ = std::clamp(sheet_pal_, 0, std::max(0, np - 1));
    sheet_page_ = std::clamp(sheet_page_, 0, pages - 1);
    // page texture: 8 x 4 cels
    const std::vector<long> key = {person_, sheet_page_, sheet_pal_, long(rom_.journal.size())};
    if (sheet_key_ != key || !sheet_tex_) {
      uint16_t pal[64] = {};
      read_pal_n(sheet_pal_, pal);
      std::vector<uint32_t> px(512 * 256, 0);
      for (int k = 0; k < 32; ++k) {
        const int c = sheet_page_ * 32 + k;
        uint8_t idx[4096];
        if (c >= nc || !read_cel(uint32_t(c), idx)) continue;
        for (int y = 0; y < 64; ++y)
          for (int x = 0; x < 64; ++x) {
            const uint16_t v = pal[idx[y * 64 + x] & 63];
            px[size_t((k / 8) * 64 + y) * 512 + size_t((k % 8) * 64 + x)] = (v & 0x8000) ? 0 : furby::eyegfx::to_argb(v);
          }
      }
      upload(sheet_tex_, 512, 256, px, 4);
      sheet_key_ = key;
    }
    const ImVec2 p0 = ImGui::GetCursorScreenPos();
    if (sheet_tex_) ImGui::Image(reinterpret_cast<ImTextureID>(sheet_tex_), ImVec2(512, 256));
    const bool hov = ImGui::IsItemHovered();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    std::set<int> in_frame;
    if (const auto* f = (sprite_mode_ ? cur_frame() : nullptr))
      for (int q = 0; q < f->n; ++q) in_frame.insert(f->cel[q]);
    for (int k = 0; k < 32; ++k) {
      const int c = sheet_page_ * 32 + k;
      const ImVec2 a(p0.x + (k % 8) * 64, p0.y + (k / 8) * 64), b(a.x + 64, a.y + 64);
      if (grid_) dl->AddRect(a, b, IM_COL32(255, 255, 255, 30));
      if (in_frame.count(c)) dl->AddRect(ImVec2(a.x + 1, a.y + 1), ImVec2(b.x - 1, b.y - 1), IM_COL32(90, 220, 255, 255), 0, 0, 2);
      if (c == sheet_sel_) dl->AddRect(a, b, IM_COL32(255, 220, 80, 255), 0, 0, 2);
    }
    if (hov) {
      const ImVec2 m = ImGui::GetMousePos();
      const int k = int((m.y - p0.y) / 64) * 8 + int((m.x - p0.x) / 64), c = sheet_page_ * 32 + k;
      if (k >= 0 && k < 32 && c < nc) {
        info_ = "cel " + std::to_string(c);
        if (size_t(c) < cel_uses_.size()) {
          info_ += ": shown " + std::to_string(cel_uses_[size_t(c)]) + " times";
          if (cel_first_[size_t(c)].first >= 0)
            info_ += " (first: sprite " + std::to_string(cel_first_[size_t(c)].first) + " frame " + std::to_string(cel_first_[size_t(c)].second) + ")";
        }
        const bool ctrl = ImGui::GetIO().KeyCtrl;
        if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
          if (!buf_dirty()) {
            sprite_mode_ = false;
            quad_mode_ = false;
            first_cel_ = c;
            pal_auto_cel_ = c;  // keep the sheet's palette
            pal_ = sheet_pal_;
          }
        } else if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
          if (ctrl) {
            cel_clip_.assign(4096, 0);
            read_cel(uint32_t(c), cel_clip_.data());
            say("copied cel " + std::to_string(c) + " (Ctrl+right click pastes it)");
          } else {
            sheet_sel_ = c;
          }
        }
        if (ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
          if (ctrl && cel_clip_.size() == 4096) {
            cel_op(c, "paste into", [&](uint8_t* p) { std::memcpy(p, cel_clip_.data(), 4096); });
          } else if (!ctrl && sheet_sel_ >= 0 && sheet_sel_ != c) {
            uint8_t src[4096];
            if (read_cel(uint32_t(sheet_sel_), src)) cel_op(c, ("copy " + std::to_string(sheet_sel_) + " onto").c_str(), [&](uint8_t* p) { std::memcpy(p, src, 4096); });
          }
        }
      }
    }
    ImGui::TextDisabled("Page Up/Down: palette   Up/Down: page   cyan: in the main view's frame");
    ImGui::SetNextItemWidth(90);
    ImGui::InputInt("##addn", &add_cels_n_, 1, 8);
    add_cels_n_ = std::clamp(add_cels_n_, 1, 256);
    ImGui::SameLine();
    if (ImGui::Button("Add cels")) add_cels(add_cels_n_);
    ImGui::SameLine();
    const bool last_unused = nc > 0 && size_t(nc - 1) < cel_uses_.size() && cel_uses_[size_t(nc - 1)] == 0;
    ImGui::BeginDisabled(!last_unused);
    if (ImGui::Button("Remove last cel")) remove_last_cel();
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::TextDisabled("%d cels; room for %d more", nc, int(rom_.free_bytes() / 3072));
    if (sheet_sel_ < 0 || sheet_sel_ >= nc) return (void)ImGui::TextDisabled("Click a cel to edit it here.");
    ImGui::Separator();
    // zoomed editor for the selected cel
    if (sheet_edit_key_ != sheet_sel_ && !sheet_painting_) {
      sheet_edit_.assign(4096, 0);
      read_cel(uint32_t(sheet_sel_), sheet_edit_.data());
      sheet_edit_key_ = sheet_sel_;
    }
    uint16_t pal[64] = {};
    read_pal_n(sheet_pal_, pal);
    std::vector<uint32_t> px(4096);
    for (int i = 0; i < 4096; ++i) px[size_t(i)] = (pal[sheet_edit_[size_t(i)] & 63] & 0x8000) ? 0 : furby::eyegfx::to_argb(pal[sheet_edit_[size_t(i)] & 63]);
    upload(cedit_tex_, 64, 64, px, 4);
    const float Z = 4;
    ImGui::BeginGroup();
    const ImVec2 e0 = ImGui::GetCursorScreenPos();
    if (cedit_tex_) ImGui::Image(reinterpret_cast<ImTextureID>(cedit_tex_), ImVec2(64 * Z, 64 * Z));
    const bool ehov = ImGui::IsItemHovered();
    if (grid_)
      for (int i = 8; i < 64; i += 8) {
        dl->AddLine(ImVec2(e0.x + i * Z, e0.y), ImVec2(e0.x + i * Z, e0.y + 64 * Z), IM_COL32(255, 255, 255, 30));
        dl->AddLine(ImVec2(e0.x, e0.y + i * Z), ImVec2(e0.x + 64 * Z, e0.y + i * Z), IM_COL32(255, 255, 255, 30));
      }
    if (ehov) {
      const ImVec2 m = ImGui::GetMousePos();
      const int x = int((m.x - e0.x) / Z), y = int((m.y - e0.y) / Z);
      if (x >= 0 && y >= 0 && x < 64 && y < 64) {
        uint8_t& v = sheet_edit_[size_t(y * 64 + x)];
        info_ = "cel " + std::to_string(sheet_sel_) + "  x " + std::to_string(x) + " y " + std::to_string(y) + "  colour " + std::to_string(v);
        const bool ctrl = ImGui::GetIO().KeyCtrl;
        if (ctrl && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) fg_ = v;
        else if (ctrl && ImGui::IsMouseClicked(ImGuiMouseButton_Right)) bg_ = v;
        else if (!ctrl && (ImGui::IsMouseDown(ImGuiMouseButton_Left) || ImGui::IsMouseDown(ImGuiMouseButton_Right))) {
          const uint8_t nv = uint8_t(ImGui::IsMouseDown(ImGuiMouseButton_Left) ? fg_ : bg_);
          if (v != nv) { v = nv; sheet_paint_dirty_ = true; }
          sheet_painting_ = true;
        }
      }
    }
    if (sheet_painting_ && !ImGui::IsMouseDown(ImGuiMouseButton_Left) && !ImGui::IsMouseDown(ImGuiMouseButton_Right)) {
      sheet_painting_ = false;
      if (sheet_paint_dirty_) {
        op_begin();
        write_cel(sheet_sel_, sheet_edit_.data());
        op_end("paint cel " + std::to_string(sheet_sel_));
        sheet_edit_key_ = sheet_sel_;  // keep the painted copy (already what the ROM holds)
      }
      sheet_paint_dirty_ = false;
    }
    ImGui::EndGroup();
    ImGui::SameLine();
    ImGui::BeginGroup();
    ImGui::Text("Cel %d", sheet_sel_);
    if (size_t(sheet_sel_) < cel_uses_.size()) ImGui::TextDisabled("shown %d times", cel_uses_[size_t(sheet_sel_)]);
    // FG / BG
    auto swatch = [](uint16_t v, float) {
      const uint32_t c = furby::eyegfx::to_argb(uint16_t(v & 0x7FFF));
      return ImVec4(((c >> 16) & 255) / 255.f, ((c >> 8) & 255) / 255.f, (c & 255) / 255.f, (v & 0x8000) ? 0.2f : 1.f);
    };
    ImGui::ColorButton("##fg", swatch(pal[fg_ & 63], 0), ImGuiColorEditFlags_AlphaPreview, ImVec2(28, 28));
    ImGui::SameLine();
    ImGui::Text("FG %d", fg_);
    ImGui::SameLine();
    ImGui::ColorButton("##bg", swatch(pal[bg_ & 63], 0), ImGuiColorEditFlags_AlphaPreview, ImVec2(28, 28));
    ImGui::SameLine();
    ImGui::Text("BG %d", bg_);
    // colour bar: left = FG, right = BG
    for (int i = 0; i < 64; ++i) {
      if (i % 16) ImGui::SameLine(0, 1);
      ImGui::PushID(1000 + i);
      ImGui::ColorButton("##cb", swatch(pal[i], 0), ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_AlphaPreview |
                                                         (i == fg_ || i == bg_ ? 0 : ImGuiColorEditFlags_NoBorder), ImVec2(15, 15));
      if (ImGui::IsItemHovered()) {
        info_ = "colour " + std::to_string(i) + ((pal[i] & 0x8000) ? " (transparent)" : "");
        if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) fg_ = i;
        if (ImGui::IsMouseClicked(ImGuiMouseButton_Right)) bg_ = i;
      }
      ImGui::PopID();
    }
    if (ImGui::Button("Flip X")) cel_op(sheet_sel_, "flip X", [](uint8_t* p) { for (int y = 0; y < 64; ++y) std::reverse(p + y * 64, p + y * 64 + 64); });
    ImGui::SameLine();
    if (ImGui::Button("Flip Y")) cel_op(sheet_sel_, "flip Y", [](uint8_t* p) { for (int y = 0; y < 32; ++y) std::swap_ranges(p + y * 64, p + y * 64 + 64, p + (63 - y) * 64); });
    ImGui::SameLine();
    if (ImGui::Button("Rotate 90")) cel_op(sheet_sel_, "rotate", [](uint8_t* p) {
      uint8_t o[4096];
      for (int y = 0; y < 64; ++y)
        for (int x = 0; x < 64; ++x) o[y * 64 + x] = p[(63 - x) * 64 + y];
      std::memcpy(p, o, 4096);
    });
    if (ImGui::Button("Clear")) cel_op(sheet_sel_, "clear", [&](uint8_t* p) { std::memset(p, transparent_index(pal), 4096); });
    ImGui::SameLine();
    if (ImGui::Button("Map colours...")) ImGui::OpenPopup("cmap");
    ImGui::SameLine();
    if (ImGui::Button("Do map")) cel_op(sheet_sel_, "map colours of", [&](uint8_t* p) { for (int i = 0; i < 4096; ++i) p[i] = cmap_[p[i] & 63]; });
    if (ImGui::BeginPopup("cmap")) {
      ImGui::TextDisabled("colour -> becomes (Do map applies it to the selected cel)");
      ImGui::BeginChild("##cm", ImVec2(260, 300));
      for (int i = 0; i < 64; ++i) {
        ImGui::PushID(i);
        int v = cmap_[i];
        ImGui::Text("%2d ->", i);
        ImGui::SameLine();
        ImGui::SetNextItemWidth(100);
        if (ImGui::InputInt("##v", &v)) cmap_[i] = uint8_t(std::clamp(v, 0, 63));
        ImGui::PopID();
      }
      ImGui::EndChild();
      if (ImGui::Button("Reset")) for (int i = 0; i < 64; ++i) cmap_[i] = uint8_t(i);
      ImGui::EndPopup();
    }
    ImGui::TextDisabled("Shift+arrows: shift the cel");
    ImGui::EndGroup();
  }

  // ---- palette editor
  int prow_ = -1, grad_p_ = -1, grad_i_ = -1, pedit_p_ = -1, pedit_i_ = -1;
  uint16_t col_clip_ = 0;
  bool has_col_clip_ = false;
  std::vector<uint16_t> row_clip_;
  char hex_[24] = "";
  bool write_colour(int p, int i, uint16_t v) {
    backup(pal_backup_, pal_for(cel_file()));
    const uint8_t b[2] = {uint8_t(v), uint8_t(v >> 8)};
    std::string err;
    if (!rom_.write_range(pal_for(cel_file()), uint32_t(p) * 128 + uint32_t(i) * 2, b, 2, &err)) return say(err, true), false;
    return true;
  }
  static bool parse_colour(const char* s, uint16_t old, uint16_t* out) {
    while (*s == ' ') ++s;
    char* e = nullptr;
    if (*s == '$' || (s[0] == '0' && (s[1] == 'x' || s[1] == 'X'))) {  // native 15-bit (+ bit 15 transparent)
      const unsigned long v = std::strtoul(s + (*s == '$' ? 1 : 2), &e, 16);
      if (*e || v > 0xFFFF) return false;
      *out = uint16_t(v);
      return true;
    }
    if (*s == '#') ++s;
    const unsigned long v = std::strtoul(s, &e, 16);
    if (*e || std::strlen(s) != 6) return false;
    *out = uint16_t((old & 0x8000) | furby::eyegfx::from_rgb(uint8_t(v >> 16), uint8_t(v >> 8), uint8_t(v)));
    return true;
  }
  static uint16_t lerp_colour(uint16_t a, uint16_t b, float t, uint16_t keep) {
    auto c = [&](int sh) { return int(std::lround(((a >> sh) & 31) * (1 - t) + ((b >> sh) & 31) * t)) & 31; };
    return uint16_t((keep & 0x8000) | c(10) << 10 | c(5) << 5 | c(0));
  }
  bool gradient(int p0, int i0, int p1, int i1) {  // same palette: across colours; same colour: down the palettes
    std::vector<uint8_t> all;
    std::string err;
    if (!rom_.read(pal_for(cel_file()), &all, &err)) return false;
    auto at = [&](int p, int i) { return uint16_t(all[size_t(p) * 128 + size_t(i) * 2] | all[size_t(p) * 128 + size_t(i) * 2 + 1] << 8); };
    const uint16_t a = at(p0, i0), b = at(p1, i1);
    op_begin();
    if (p0 == p1) {
      const int lo = std::min(i0, i1), hi = std::max(i0, i1);
      for (int i = lo + 1; i < hi; ++i) write_colour(p0, i, lerp_colour(i0 < i1 ? a : b, i0 < i1 ? b : a, float(i - lo) / float(hi - lo), at(p0, i)));
    } else {
      const int lo = std::min(p0, p1), hi = std::max(p0, p1);
      for (int p = lo + 1; p < hi; ++p) write_colour(p, i0, lerp_colour(p0 < p1 ? a : b, p0 < p1 ? b : a, float(p - lo) / float(hi - lo), at(p, i0)));
    }
    op_end("gradient");
    return true;
  }
  void palette_window() {
    const std::string pf = pal_for(cel_file());
    const int np = int(pal_count());
    if (np == 0) return (void)ImGui::TextDisabled("No palette file for this graphics set.");
    if (prow_ < 0 || prow_ >= np) prow_ = std::clamp(pal_, 0, np - 1);
    std::vector<uint8_t> all;
    std::string err;
    if (!rom_.read(pf, &all, &err)) return say(err, true);
    auto at = [&](int p, int i) { return uint16_t(all[size_t(p) * 128 + size_t(i) * 2] | all[size_t(p) * 128 + size_t(i) * 2 + 1] << 8); };
    ImGui::TextDisabled("%s: %d palettes of 64 colours (RGB555; bit 15 = transparent)", base_name(pf).c_str(), np);
    // toolbar
    ImGui::BeginDisabled(!pal_backup_.count(pf));
    if (ImGui::Button("Reload")) {
      op_begin();
      rom_.write_range(pf, 0, pal_backup_[pf].data(), pal_backup_[pf].size(), &err);
      op_end("reload " + base_name(pf));
      say("palettes back to how they were opened (Undo brings your changes back)");
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::BeginDisabled(rundo_.empty());
    if (ImGui::Button("Undo")) rom_undo();
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::BeginDisabled(rredo_.empty());
    if (ImGui::Button("Redo")) rom_redo();
    ImGui::EndDisabled();
    ImGui::SameLine();
    if (ImGui::Button("Export palette...")) ImGui::OpenPopup("palio");
    ImGui::SameLine();
    ImGui::TextDisabled("selected: palette %d", prow_);
    if (ImGui::BeginPopup("palio")) {
      static char path[512] = "";
      if (!path[0]) std::snprintf(path, sizeof path, "palette.pal");
      ImGui::SetNextItemWidth(360);
      ImGui::InputText("file", path, sizeof path);
      ImGui::TextDisabled("JASC-PAL text (64 colours), or a .bin of 128 raw bytes");
      const bool bin = std::strlen(path) > 4 && !std::strcmp(path + std::strlen(path) - 4, ".bin");
      if (ImGui::Button("Export palette")) {
        if (FILE* f = std::fopen(path, "wb")) {
          if (bin) {
            std::fwrite(all.data() + size_t(prow_) * 128, 1, 128, f);
          } else {
            std::fprintf(f, "JASC-PAL\r\n0100\r\n64\r\n");
            for (int i = 0; i < 64; ++i) {
              const uint32_t c = furby::eyegfx::to_argb(uint16_t(at(prow_, i) & 0x7FFF));
              std::fprintf(f, "%u %u %u\r\n", (c >> 16) & 255, (c >> 8) & 255, c & 255);
            }
          }
          std::fclose(f);
          say(std::string("exported palette ") + std::to_string(prow_) + " to " + path);
        }
      }
      ImGui::SameLine();
      if (ImGui::Button("Import into the selected palette")) {
        std::vector<uint16_t> cols;
        if (FILE* f = std::fopen(path, "rb")) {
          if (bin) {
            uint8_t b[128];
            if (std::fread(b, 1, 128, f) == 128)
              for (int i = 0; i < 64; ++i) cols.push_back(uint16_t(b[2 * i] | b[2 * i + 1] << 8));
          } else {
            char line[128];
            int ln = 0;
            while (std::fgets(line, sizeof line, f)) {
              if (++ln <= 3) continue;
              unsigned r, g, b;
              if (std::sscanf(line, "%u %u %u", &r, &g, &b) == 3 && cols.size() < 64)
                cols.push_back(uint16_t((at(prow_, int(cols.size())) & 0x8000) | furby::eyegfx::from_rgb(uint8_t(r), uint8_t(g), uint8_t(b))));
            }
          }
          std::fclose(f);
        }
        if (cols.empty()) {
          say(std::string("no colours read from ") + path, true);
        } else {
          op_begin();
          for (size_t i = 0; i < cols.size(); ++i) write_colour(prow_, int(i), cols[i]);
          op_end("import palette " + std::to_string(prow_));
          say("imported " + std::to_string(cols.size()) + " colours into palette " + std::to_string(prow_));
        }
      }
      ImGui::EndPopup();
    }
    // rows
    const float S = 14, G = 1;
    ImGui::BeginChild("##rows", ImVec2(-1, ImGui::GetContentRegionAvail().y - 120), ImGuiChildFlags_Borders);
    ImGuiListClipper clip;
    clip.Begin(np, 2 * (S + G) + 6);
    const ImGuiIO& io = ImGui::GetIO();
    while (clip.Step())
      for (int p = clip.DisplayStart; p < clip.DisplayEnd; ++p) {
        ImGui::PushID(p);
        char lbl[24];
        const bool in_view = p == pal_;
        std::snprintf(lbl, sizeof lbl, "%s%2d", in_view ? ">" : " ", p);
        if (ImGui::Selectable(lbl, prow_ == p, 0, ImVec2(34, 2 * (S + G)))) {
          prow_ = p;
          sheet_pal_ = p;
          if (!(sprite_mode_ && !spr_.empty())) pal_ = p;
        }
        ImGui::SameLine();
        const ImVec2 r0 = ImGui::GetCursorScreenPos();
        ImGui::InvisibleButton("##sw", ImVec2(32 * (S + G), 2 * (S + G)), ImGuiButtonFlags_MouseButtonLeft | ImGuiButtonFlags_MouseButtonRight | ImGuiButtonFlags_MouseButtonMiddle);
        ImDrawList* dl = ImGui::GetWindowDrawList();
        for (int i = 0; i < 64; ++i) {
          const uint16_t v = at(p, i);
          const ImVec2 a(r0.x + (i % 32) * (S + G), r0.y + (i / 32) * (S + G)), b(a.x + S, a.y + S);
          if (v & 0x8000) {
            dl->AddRectFilled(a, b, IM_COL32(64, 64, 72, 255));
            dl->AddLine(a, b, IM_COL32(200, 80, 80, 255));
          } else {
            const uint32_t c = furby::eyegfx::to_argb(v);
            dl->AddRectFilled(a, b, IM_COL32((c >> 16) & 255, (c >> 8) & 255, c & 255, 255));
          }
          if (p == grad_p_ && i == grad_i_) dl->AddRect(a, b, IM_COL32(255, 120, 255, 255), 0, 0, 2);
        }
        if (ImGui::IsItemHovered()) {
          const ImVec2 m = ImGui::GetMousePos();
          const int i = int((m.y - r0.y) / (S + G)) * 32 + int((m.x - r0.x) / (S + G));
          if (i >= 0 && i < 64) {
            const uint16_t v = at(p, i);
            const uint32_t c = furby::eyegfx::to_argb(uint16_t(v & 0x7FFF));
            char t[96];
            std::snprintf(t, sizeof t, "palette %d colour %d: $%04X  #%02X%02X%02X%s", p, i, v, (c >> 16) & 255, (c >> 8) & 255, c & 255,
                          (v & 0x8000) ? "  transparent" : "");
            info_ = t;
            const ImVec2 a(r0.x + (i % 32) * (S + G), r0.y + (i / 32) * (S + G));
            dl->AddRect(a, ImVec2(a.x + S, a.y + S), IM_COL32(255, 255, 255, 255));
            const bool L = ImGui::IsMouseClicked(ImGuiMouseButton_Left), R = ImGui::IsMouseClicked(ImGuiMouseButton_Right);
            if (io.KeyCtrl && io.KeyAlt && L) {
              row_clip_.assign(64, 0);
              for (int k = 0; k < 64; ++k) row_clip_[size_t(k)] = at(p, k);
              say("copied palette " + std::to_string(p));
            } else if (io.KeyCtrl && io.KeyAlt && R && row_clip_.size() == 64) {
              op_begin();
              for (int k = 0; k < 64; ++k) write_colour(p, k, row_clip_[size_t(k)]);
              op_end("paste palette " + std::to_string(p));
            } else if (io.KeyCtrl && L) {
              col_clip_ = v;
              has_col_clip_ = true;
              char cb[16];
              std::snprintf(cb, sizeof cb, "$%04X", v);
              ImGui::SetClipboardText(cb);
              say(std::string("copied colour ") + cb);
            } else if (io.KeyCtrl && R && has_col_clip_) {
              op_begin();
              write_colour(p, i, col_clip_);
              op_end("paste colour");
            } else if (io.KeyAlt && R) {
              if (grad_p_ < 0) {
                grad_p_ = p;
                grad_i_ = i;
                say("gradient: Alt+right click the other end (same palette, or Shift for the same colour down the palettes)");
              } else {
                if (grad_p_ == p || (io.KeyShift && grad_i_ == i)) gradient(grad_p_, grad_i_, p, i);
                else say("a gradient runs along one palette, or (Shift) down one colour", true);
                grad_p_ = grad_i_ = -1;
              }
            } else if (L) {
              prow_ = p;
              pedit_p_ = p;
              pedit_i_ = i;
              std::snprintf(hex_, sizeof hex_, "#%02X%02X%02X", (c >> 16) & 255, (c >> 8) & 255, c & 255);
              ImGui::OpenPopup("##coled");
            } else if (ImGui::IsMouseClicked(ImGuiMouseButton_Middle) || ImGui::IsKeyPressed(ImGuiKey_F2, false)) {
              pedit_p_ = p;
              pedit_i_ = i;
              std::snprintf(hex_, sizeof hex_, "$%04X", v);
              ImGui::OpenPopup("##colhex");
            }
          }
        }
        if (ImGui::BeginPopup("##coled")) {
          if (pedit_p_ == p && pedit_i_ >= 0) {
            uint16_t v = at(p, pedit_i_);
            const uint32_t c = furby::eyegfx::to_argb(uint16_t(v & 0x7FFF));
            float rgb[3] = {((c >> 16) & 255) / 255.f, ((c >> 8) & 255) / 255.f, (c & 255) / 255.f};
            ImGui::Text("palette %d colour %d", p, pedit_i_);
            if (ImGui::ColorPicker3("##pick", rgb, ImGuiColorEditFlags_NoSidePreview)) {
              op_begin();
              write_colour(p, pedit_i_, uint16_t((v & 0x8000) | furby::eyegfx::from_rgb(uint8_t(rgb[0] * 255), uint8_t(rgb[1] * 255), uint8_t(rgb[2] * 255))));
              op_end("colour", "col:" + std::to_string(p) + ":" + std::to_string(pedit_i_));
            }
            bool tr = v & 0x8000;
            if (ImGui::Checkbox("transparent", &tr)) {
              op_begin();
              write_colour(p, pedit_i_, uint16_t(tr ? (v | 0x8000) : (v & 0x7FFF)));
              op_end("transparency");
            }
          }
          ImGui::EndPopup();
        }
        if (ImGui::BeginPopup("##colhex")) {
          ImGui::Text("palette %d colour %d", p, pedit_i_);
          ImGui::SetNextItemWidth(140);
          if (ImGui::IsWindowAppearing()) ImGui::SetKeyboardFocusHere();
          const bool enter = ImGui::InputText("##hx", hex_, sizeof hex_, ImGuiInputTextFlags_EnterReturnsTrue);
          ImGui::TextDisabled("#RRGGBB, or $XXXX (native 15-bit; bit 15 = transparent)");
          if (enter || ImGui::Button("Set")) {
            uint16_t nv;
            if (pedit_p_ == p && parse_colour(hex_, at(p, pedit_i_), &nv)) {
              op_begin();
              write_colour(p, pedit_i_, nv);
              op_end("colour");
              ImGui::CloseCurrentPopup();
            } else {
              say("not a colour: " + std::string(hex_), true);
            }
          }
          ImGui::EndPopup();
        }
        ImGui::PopID();
      }
    ImGui::EndChild();
    ImGui::TextDisabled("click: edit   middle/F2: type   Ctrl+click: copy   Ctrl+right: paste   (+Alt: whole palette)\n"
                       "Alt+right click twice: gradient (Shift: down the palettes)   '>' = palette in the main view");
    if (ImGui::CollapsingHeader("Adjust (hue / saturation / brightness)")) hsv_panel(np);
  }
  void hsv_panel(int np) {
    std::string err;
    ImGui::SliderFloat("Hue", &hue_, -180, 180, "%.0f deg");
    ImGui::SliderFloat("Saturation", &sat_, 0, 2, "x%.2f");
    ImGui::SliderFloat("Brightness", &val_, 0, 2, "x%.2f");
    auto apply = [&](int from, int to) {
      op_begin();
      for (int p = from; p <= to; ++p) {
        std::vector<uint8_t> b;
        if (!rom_.read_range(pal_for(cel_file()), uint32_t(p) * 128, 128, &b, &err)) break;
        for (int i = 0; i < 64; ++i) {
          const uint16_t v = furby::eyegfx::adjust(uint16_t(b[2 * i] | b[2 * i + 1] << 8), hue_, sat_, val_);
          b[2 * i] = uint8_t(v);
          b[2 * i + 1] = uint8_t(v >> 8);
        }
        backup(pal_backup_, pal_for(cel_file()));
        rom_.write_range(pal_for(cel_file()), uint32_t(p) * 128, b.data(), 128, &err);
      }
      op_end("adjust colours");
      say("adjusted palette" + std::string(from == to ? " " + std::to_string(from) : "s 0-" + std::to_string(to)));
    };
    if (ImGui::Button("Apply to the selected palette")) apply(prow_, prow_);
    ImGui::SameLine();
    if (ImGui::Button("Apply to all palettes in this file")) apply(0, np - 1);
    ImGui::SameLine();
    if (ImGui::Button("Reset sliders")) { hue_ = 0; sat_ = val_ = 1; }
  }

  // ---- analyze
  struct Analysis {
    int person = -1;
    long version = -1;
    int sprites = 0, frames = 0, quads = 0, cels = 0, used = 0, pals = 0;
    std::vector<std::pair<int, int>> unused;            // ranges
    std::vector<std::pair<int, int>> shared;            // (uses, cel), most first
    std::set<int> pal_used;
  } an_;
  void analyze() {
    ensure_spr();
    Analysis a;
    a.person = person_;
    a.version = long(rom_.journal.size());
    a.sprites = int(spr_.size());
    a.cels = int(cel_count());
    a.pals = int(pal_count());
    for (const auto& r : spr_) {
      a.frames += int(r.frames.size());
      a.pal_used.insert(r.palette());
      for (const auto& f : r.frames) a.quads += f.n;
    }
    for (int c = 0; c < a.cels; ++c) {
      const int u = size_t(c) < cel_uses_.size() ? cel_uses_[size_t(c)] : 0;
      if (u) {
        ++a.used;
        a.shared.push_back({u, c});
      } else if (!a.unused.empty() && a.unused.back().second == c - 1) {
        a.unused.back().second = c;
      } else {
        a.unused.push_back({c, c});
      }
    }
    std::sort(a.shared.rbegin(), a.shared.rend());
    if (a.shared.size() > 12) a.shared.resize(12);
    an_ = std::move(a);
  }
  void analyze_window() {
    if (an_.person != person_ || an_.version != long(rom_.journal.size())) analyze();
    ImGui::Text("%s", base_name(cel_file()).c_str());
    if (spr_.empty()) return (void)ImGui::TextDisabled("no sprite table: nothing to cross-reference");
    ImGui::Text("%d sprites, %d frames, %d quadrants", an_.sprites, an_.frames, an_.quads);
    ImGui::Text("%d cels: %d shown by some sprite, %d never shown", an_.cels, an_.used, an_.cels - an_.used);
    ImGui::Text("%d palettes: %d named by some sprite", an_.pals, int(an_.pal_used.size()));
    ImGui::Separator();
    ImGui::TextColored(ImVec4(0.75f, 0.6f, 1, 1), "Cels no sprite shows (free for new art; click to open in the Cel Sheet)");
    ImGui::BeginChild("##unused", ImVec2(-1, 150), ImGuiChildFlags_Borders);
    if (an_.unused.empty()) ImGui::TextDisabled("(none: every cel is shown by some sprite)");
    for (const auto& [lo, hi] : an_.unused) {
      const std::string t = lo == hi ? std::to_string(lo) : std::to_string(lo) + "-" + std::to_string(hi) + "  (" + std::to_string(hi - lo + 1) + ")";
      if (ImGui::Selectable(t.c_str())) { sheet_sel_ = lo; sheet_page_ = lo / 32; win_[WCelSheet] = true; }
    }
    ImGui::EndChild();
    ImGui::TextColored(ImVec4(0.75f, 0.6f, 1, 1), "Most shared cels (editing one changes every place it is shown)");
    for (const auto& [u, c] : an_.shared)
      if (ImGui::Selectable(("cel " + std::to_string(c) + ": " + std::to_string(u) + " places").c_str())) {
        sheet_sel_ = c;
        sheet_page_ = c / 32;
        win_[WCelSheet] = true;
      }
    ImGui::Separator();
    std::string pl = "Palettes no sprite names:";
    int k = 0;
    for (int p = 0; p < an_.pals; ++p)
      if (!an_.pal_used.count(p)) { pl += " " + std::to_string(p); ++k; }
    ImGui::TextWrapped("%s", k ? pl.c_str() : "Every palette is named by some sprite.");
    ImGui::Separator();
    for (const auto& f : amfs_) {
      const auto& cl = clips_for(f);
      double t = 0;
      for (const auto& c : cl) t += c.seconds();
      ImGui::Text("%s: %d clips, %.1f min", base_name(f).c_str(), int(cl.size()), t / 60);
    }
  }

  // ---- self-tests of the shell's editing paths (each edit is undone again)
  std::string shell_selftest() {
    std::string fails;
    std::string err;
    for (size_t i = 0; i < cels_.size(); ++i)
      if (cels_[i].find("/Base/") != std::string::npos) person_ = int(i);
    ensure_spr();
    if (spr_.size() <= 48) return "no Base sprite table; ";
    sprite_mode_ = true;
    // composer: unflip quadrant 3 of sprite 48 frame 2, undo
    if (!(spr_[48].frames[2].attr[3] & furby::eyegfx::kFlipH)) fails += "precondition flip; ";
    op_begin();
    set_quadrant(48, 2, 3, spr_[48].frames[2].cel[3], 0);
    op_end("test flip");
    ensure_spr();
    if (spr_[48].frames[2].attr[3] & furby::eyegfx::kFlipH) fails += "composer flip; ";
    rom_undo();
    ensure_spr();
    if (!(spr_[48].frames[2].attr[3] & furby::eyegfx::kFlipH)) fails += "composer undo; ";
    // remap sprite 8 frame 0 (cels 5-8) by +1000, then undo
    std::vector<furby::eyegfx::RemapRule> rr;
    furby::eyegfx::parse_remap("5-8,+1000", &rr, &err);
    sprite_ = 8;
    frame_ = 0;
    op_begin();
    for_scope(1, [&](int s, int f, int q) {
      const auto& fr = spr_[size_t(s)].frames[size_t(f)];
      set_quadrant(s, f, q, furby::eyegfx::apply_remap(rr, fr.cel[q]), flips_of(fr.attr[q]));
    });
    op_end("test remap");
    ensure_spr();
    if (spr_[8].frames[0].cel[0] != 1005 || spr_[8].frames[0].cel[3] != 1008) fails += "remap; ";
    rom_undo();
    ensure_spr();
    if (spr_[8].frames[0].cel[0] != 5) fails += "remap undo; ";
    // palette gradient on palette 8 colours 10..20, undo
    uint16_t before[64], after[64];
    read_pal_n(8, before);
    gradient(8, 10, 8, 20);
    read_pal_n(8, after);
    const uint16_t mid = lerp_colour(before[10], before[20], 0.5f, before[15]);
    if (after[15] != mid || after[10] != before[10] || after[20] != before[20]) fails += "gradient; ";
    rom_undo();
    read_pal_n(8, after);
    if (std::memcmp(before, after, sizeof before)) fails += "gradient undo; ";
    // cel sheet: copy cel 5's pixels onto cel 6, undo
    uint8_t c5[4096], c6[4096], x[4096];
    read_cel(5, c5);
    read_cel(6, c6);
    cel_op(6, "test copy onto", [&](uint8_t* p) { std::memcpy(p, c5, 4096); });
    read_cel(6, x);
    if (std::memcmp(x, c5, 4096)) fails += "cel copy; ";
    rom_undo();
    read_cel(6, x);
    if (std::memcmp(x, c6, 4096)) fails += "cel copy undo; ";
    // restore point: mark, rotate cel 6, restore -> cel 6 is back; the restore made its own point
    add_point("selftest mark");
    const size_t mark = points_.size() - 1;
    cel_op(6, "test rotate", [](uint8_t* p) {
      uint8_t o[4096];
      for (int y = 0; y < 64; ++y)
        for (int xx = 0; xx < 64; ++xx) o[y * 64 + xx] = p[(63 - xx) * 64 + y];
      std::memcpy(p, o, 4096);
    });
    restore_to(mark);
    read_cel(6, x);
    if (std::memcmp(x, c6, 4096)) fails += "restore point; ";
    if (points_.back().desc.find("Before restoring") != 0) fails += "restore marker; ";
    points_.resize(mark);  // drop the test's points
    // structure: frames, sprites and cels added / moved / removed, all undone again
    {
      const std::string sf = spr_for(cel_file()), cf = cel_file();
      std::vector<uint8_t> spr0;
      rom_.read(sf, &spr0, &err);
      const uint32_t cel0 = file_size(cf);
      const uint64_t free0 = rom_.free_bytes();
      const size_t undo0 = rundo_.size(), n0 = spr_.size(), f8 = spr_[8].frames.size();
      const auto fr0 = spr_[8].frames[0], fr1 = spr_[8].frames[1];
      sprite_ = 8;
      frame_ = 0;
      frame_op(1);  // copy after
      ensure_spr();
      if (spr_[8].frames.size() != f8 + 1 || frame_ != 1 || spr_[8].frames[1].cel[0] != fr0.cel[0]) fails += "frame copy; ";
      frame_op(5);  // move right: [f0, f0', f1] -> [f0, f1, f0']
      ensure_spr();
      if (spr_[8].frames[1].cel[0] != fr1.cel[0] || frame_ != 2) fails += "frame move; ";
      frame_op(3);  // delete it again
      ensure_spr();
      if (spr_[8].frames.size() != f8) fails += "frame delete; ";
      sprite_op(1);  // duplicate sprite 8 -> new last ID
      ensure_spr();
      if (spr_.size() != n0 + 1 || sprite_ != int(n0) || spr_.back().frames.size() != f8) fails += "duplicate; ";
      sprite_ = 9;
      sprite_op(2, int(n0));  // swap 9 with the copy of 8
      ensure_spr();
      if (spr_[9].frames[0].cel[0] != fr0.cel[0]) fails += "swap; ";
      sprite_ = 3;
      const int c4 = spr_[4].frames[0].cel[0];
      sprite_op(3);  // delete 3: 4 moves to 3
      ensure_spr();
      if (spr_.size() != n0 || spr_[3].frames[0].cel[0] != c4) fails += "delete shift; ";
      add_cels(3);
      if (file_size(cf) != cel0 + 3 * 3072 || sheet_sel_ != int(cel0 / 3072)) fails += "add cels; ";
      ensure_spr();
      if (!remove_last_cel() || file_size(cf) != cel0 + 2 * 3072) fails += "remove cel; ";
      while (rundo_.size() > undo0) rom_undo();
      std::vector<uint8_t> spr1;
      rom_.read(sf, &spr1, &err);
      if (spr1 != spr0 || file_size(cf) != cel0 || rom_.free_bytes() != free0) fails += "structure undo; ";
      ensure_spr();
    }
    return fails;
  }

  void files_tab() {
    ImGui::SetNextItemWidth(200);
    ImGui::InputTextWithHint("##filter", "filter", filter_, sizeof filter_);
    ImGui::BeginChild("##files", ImVec2(-1, 300), ImGuiChildFlags_Borders);
    const auto& fs = rom_.files();
    for (size_t i = 0; i < fs.size(); ++i) {
      if (filter_[0] && fs[i].path.find(filter_) == std::string::npos) continue;
      char line[600];
      std::snprintf(line, sizeof line, "%-52s %10u", fs[i].path.c_str(), fs[i].size);
      if (ImGui::Selectable(line, file_sel_ == int(i))) {
        file_sel_ = int(i);
        const std::string base = fs[i].path.substr(fs[i].path.find_last_of('/') + 1);
        std::snprintf(file_path_, sizeof file_path_, "%s", base.c_str());
      }
    }
    ImGui::EndChild();
    if (file_sel_ < 0 || size_t(file_sel_) >= fs.size()) return (void)ImGui::TextDisabled("select a file");
    const auto& f = fs[size_t(file_sel_)];
    ImGui::Text("%s  (%u bytes)", f.path.c_str(), f.size);
    ImGui::SetNextItemWidth(-1);
    ImGui::InputText("##fpath", file_path_, sizeof file_path_);
    if (ImGui::Button("Export to that path")) {
      std::vector<uint8_t> d;
      std::string err;
      if (!rom_.read(f.path, &d, &err)) return say(err, true);
      FILE* o = std::fopen(file_path_, "wb");
      if (!o) return say(std::string("cannot write ") + file_path_, true);
      std::fwrite(d.data(), 1, d.size(), o);
      std::fclose(o);
      say("exported " + f.path + " to " + file_path_);
    }
    ImGui::SameLine();
    if (ImGui::Button("Import from that path (same size)")) {
      FILE* in = std::fopen(file_path_, "rb");
      if (!in) return say(std::string("cannot read ") + file_path_, true);
      std::vector<uint8_t> d;
      uint8_t b[65536];
      for (size_t n; (n = std::fread(b, 1, sizeof b, in)) > 0;) d.insert(d.end(), b, b + n);
      std::fclose(in);
      std::string err;
      op_begin();
      const bool rok = rom_.replace(f.path, d, &err);
      op_end("replace " + base_name(f.path));
      if (rok) say("replaced " + f.path);
      else say(err, true);
    }
    ImGui::TextDisabled("Files keep their size. Sounds are easier in the Sound Editor (it encodes WAVs).");
  }
};
