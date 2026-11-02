// furbulator - the Furby Connect emulator: the emulated toy in a window: both eyes, sound, inputs, and a
// Dear ImGui front end (menu bar, status bar, settings and debug tools).
//
//   furbulator [PACK.fcrom | --pack PACK.fcrom] [--nand raw.bin] [--spi spi.bin | --spi-from-image GameCode.bin] [--rom rom.bin]
//     (with no media options it looks for the repo's datasets next to the executable:
//      <exe>/../../datasets/... and <exe>/../../extracted/nand/fs/GameCode.bin)
//             [--scale N] [--cpi N] [--video-hz HZ] [--gp-cmd SECONDS:HEX]... [--hle-boot]
//             [--mic] [--mic-wav F] [--mute] [--audio-stretch PCT]
//             [--quit-after SECONDS] [--shot FILE.ppm] [--shot-every S PREFIX] [--reboot-at S]
//
// What is shown is the MAME-derived renderer (gpl_video_render.h), NOT the real panel output,
// whose path is undocumented. The eye view crops 128x128 (the ST7735S window the firmware
// programs) at the origin held in 0x706C / 0x706E, an inference. The firmware renders one eye
// per frame and sends it to the panel whose chip select (IOC5 or IOC9) is low (PanelTap in
// machine.h); which one is the left eye is not known.
//
// Menus: File (screenshot, quit), Emulation (pause, speed, reboot, power, production test),
// Input (sensors, accelerometer, sleep mask, microphone), View (eyes / engine, scale, backlight),
// Tools (Bluetooth console, controls, settings), Debug (CPU, memory, I/O registers, firmware state).
// Keyboard (when no text field has focus):
//   Space pause, F real-time limit, Tab eyes <-> full engine view, S screenshot, M mute,
//   hold N noise into the microphone, U upside down, arrows tilt, hold K shake,
//   hold 1-4 antenna (IOA8-11), 5 tongue (IOA12), 6 tail (IOA13), 7 test contact (IOB14),
//   Z sleep mask, P cycle mask codes (personalities), D BLE command DB (LCD debug menu),
//   R reboot (NAND kept), Shift+R reboot with fresh NAND, T production test mode A,
//   Shift+T production test selection window, F1 key help, Ctrl+Q quit.
// The terminal also takes hex bytes + Enter as a GeneralPlusWrite ("raw .." = link records).
#include <SDL.h>

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <fstream>
#include <iostream>
#include <map>
#include <mutex>
#include <new>
#include <random>
#include <set>
#include <sstream>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#include "imgui.h"
#include "imgui_impl_sdl2.h"
#include "imgui_impl_sdlrenderer2.h"

#include "furby/fluff_ble.h"
#include "furby/machine.h"
#include "furby/rom_pack.h"

using namespace furby;

namespace {

int usage() {
  std::fputs(
      "usage: furbulator [PACK.fcrom | --pack PACK.fcrom] [--nand raw.bin (--spi spi.bin | --spi-from-image GameCode.bin)]\n"
      "                 [--rom rom.bin]\n"
      "                 [--scale N] [--cpi N] [--video-hz HZ] [--sdram-cs N] [--gp-cmd SECONDS:HEX]... [--hle-boot]\n"
      "                 [--mic] [--mic-wav F] [--mute] [--audio-stretch PCT]\n"
      "                 [--quit-after SECONDS] [--shot FILE.ppm] [--shot-every S PREFIX] [--reboot-at S]\n"
      "                 [--gui-shot FILE.ppm]   (whole window incl. menus and tool windows, saved at exit)\n"
      "                 [--dlc-upload SECONDS:FILE[:fast]]   upload a DLC like the app\n"
      "Menus and Help -> Keys list the controls; settings are saved in the user's SDL pref folder.\n",
      stderr);
  return 2;
}

constexpr unsigned kEye = FurbyMachine::kEyeSize, kGap = 8, kEyesW = 2 * kEye + kGap;

// Unlit LCD: the picture is still there but only faintly visible. With the backlight off
// (IOB13 low, FurbyMachine::backlight) the eyes are shown at this fraction of their brightness;
// powered off, they are black.
constexpr unsigned kUnlitPercent = 8;

uint32_t dim(uint32_t c, unsigned pct) {
  return (((c >> 16) & 255) * pct / 100) << 16 | (((c >> 8) & 255) * pct / 100) << 8 | ((c & 255) * pct / 100);
}

void compose_eyes(const FurbyMachine& m, bool backlight_effect, std::vector<uint32_t>* out) {
  out->assign(size_t(kEyesW) * kEye, 0x181820);
  unsigned pct = 100;
  if (m.powered_off()) pct = 0;
  else if (backlight_effect && !m.backlight()) pct = kUnlitPercent;
  for (unsigned y = 0; y < kEye; ++y)
    for (unsigned x = 0; x < kEye; ++x) {
      uint32_t a = m.eye[0][y * kEye + x], b = m.eye[1][y * kEye + x];
      if (pct != 100) {
        a = dim(a, pct);
        b = dim(b, pct);
      }
      (*out)[size_t(y) * kEyesW + x] = a;
      (*out)[size_t(y) * kEyesW + kEye + kGap + x] = b;
    }
}

bool exists(const std::string& p) { return std::ifstream(p).good(); }

int fail(const std::string& msg) {
  std::fprintf(stderr, "furbulator: %s\n", msg.c_str());
  SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "furbulator", msg.c_str(), nullptr);
  return 1;
}

// ---- settings (key=value file in the SDL pref folder) ----
struct Settings {
  int scale = 4;
  bool realtime = true, muted = false, hle_boot = false, full_view = false, backlight_effect = true;
  bool status_bar = true, log_ble_to_terminal = true, show_nrf_requests = true, show_sensor_stream = false;
  bool warn_glitch = true, detect_glitch = true;  // static-glitch warning before sending / outcome check
  double audio_stretch = 3.0;
  std::string nand, spi_image, rom, pack;  // empty = defaults / command line
  bool w_ble = false, w_controls = false, w_settings = false, w_cpu = false, w_mem = false, w_io = false,
       w_state = false, w_keys = false;
};

std::string settings_path() {
  std::string p;
  if (char* d = SDL_GetPrefPath("furbulator", "furbulator")) {
    p = d;
    SDL_free(d);
  }
  return p;
}

void load_settings(const std::string& file, Settings* s) {
  std::ifstream f(file);
  std::string line;
  while (std::getline(f, line)) {
    const auto eq = line.find('=');
    if (eq == std::string::npos) continue;
    const std::string k = line.substr(0, eq), v = line.substr(eq + 1);
    auto b = [&](bool* x) { *x = v == "1"; };
    if (k == "scale") s->scale = std::max(1, std::min(8, std::atoi(v.c_str())));
    else if (k == "realtime") b(&s->realtime);
    else if (k == "muted") b(&s->muted);
    else if (k == "hle_boot") b(&s->hle_boot);
    else if (k == "full_view") b(&s->full_view);
    else if (k == "backlight_effect") b(&s->backlight_effect);
    else if (k == "status_bar") b(&s->status_bar);
    else if (k == "log_ble_to_terminal") b(&s->log_ble_to_terminal);
    else if (k == "show_nrf_requests") b(&s->show_nrf_requests);
    else if (k == "show_sensor_stream") b(&s->show_sensor_stream);
    else if (k == "warn_glitch") b(&s->warn_glitch);
    else if (k == "detect_glitch") b(&s->detect_glitch);
    else if (k == "audio_stretch") s->audio_stretch = std::max(0.0, std::atof(v.c_str()));
    else if (k == "nand") s->nand = v;
    else if (k == "spi_image") s->spi_image = v;
    else if (k == "rom") s->rom = v;
    else if (k == "pack") s->pack = v;
    else if (k == "w_ble") b(&s->w_ble);
    else if (k == "w_controls") b(&s->w_controls);
    else if (k == "w_cpu") b(&s->w_cpu);
    else if (k == "w_mem") b(&s->w_mem);
    else if (k == "w_io") b(&s->w_io);
    else if (k == "w_state") b(&s->w_state);
  }
}

void save_settings(const std::string& file, const Settings& s) {
  std::ofstream f(file);
  f << "scale=" << s.scale << "\nrealtime=" << s.realtime << "\nmuted=" << s.muted << "\nhle_boot=" << s.hle_boot
    << "\nfull_view=" << s.full_view << "\nbacklight_effect=" << s.backlight_effect << "\nstatus_bar=" << s.status_bar
    << "\nlog_ble_to_terminal=" << s.log_ble_to_terminal << "\nshow_nrf_requests=" << s.show_nrf_requests
    << "\nshow_sensor_stream=" << s.show_sensor_stream << "\nwarn_glitch=" << s.warn_glitch
    << "\ndetect_glitch=" << s.detect_glitch << "\naudio_stretch=" << s.audio_stretch << "\nnand=" << s.nand
    << "\nspi_image=" << s.spi_image << "\nrom=" << s.rom << "\npack=" << s.pack << "\nw_ble=" << s.w_ble << "\nw_controls=" << s.w_controls
    << "\nw_cpu=" << s.w_cpu << "\nw_mem=" << s.w_mem << "\nw_io=" << s.w_io << "\nw_state=" << s.w_state << "\n";
}

std::string hex_bytes(const std::vector<uint8_t>& b) {
  std::string s;
  char t[4];
  for (uint8_t x : b) {
    std::snprintf(t, sizeof t, "%s%02X", s.empty() ? "" : " ", x);
    s += t;
  }
  return s;
}

const char* mode_name(uint16_t m) {  // 0x53FC, names from what each mode was seen doing
  switch (m) {
    case 1: return "sleep";
    case 2: return "wake-up";
    case 3: return "awake";
    case 6: return "play";
    case 8: return "app (BLE)";
    case 10: return "sleep (mask)";
    case 0xFFFF: return "switching";
    default: return "?";
  }
}

const char* app_state_name(uint16_t s) {  // 0x4370, top-level main-loop state
  switch (s) {
    case 0: return "start-up";
    case 1: return "normal";
    case 6: return "production test A";
    case 7: return "production test B";
    case 8: return "production test C";
    case 9: return "production test D";
    default: return "?";
  }
}

const char* personality_name(uint16_t p) {  // 0x4FDF; 1..6 from the sleep-mask table order
  static const char* const kNames[7] = {"base", "Cat", "DJ", "Ninja", "Pirate", "Popstar", "Princess"};
  return p < 7 ? kNames[p] : "?";
}

struct BleLogEntry {
  double t;
  int kind;  // 0 = sent by us, 1 = GeneralPlusListen from the firmware, 2 = request to the nRF
  std::string text;
};

}  // namespace

int main(int argc, char** argv) {
  MachineConfig cfg;
  Settings set;
  const std::string pref = settings_path();
  const std::string settings_file = pref.empty() ? std::string() : pref + "settings.ini";
  if (!settings_file.empty()) load_settings(settings_file, &set);
  bool use_mic = false;
  double quit_after = 0, reboot_at = -1, dlc_at = -1;
  std::string dlc_cli;
  bool dlc_cli_fast = false;
  std::string shot, shot_prefix, gui_shot;
  double shot_every = 0;
  int cli_scale = 0;
  std::vector<std::pair<double, std::vector<uint8_t>>> gp_cmds;
  for (int i = 1; i < argc; ++i) {
    const std::string a = argv[i];
    auto next = [&]() -> std::string { return i + 1 < argc ? argv[++i] : ""; };
    if (a == "--nand") cfg.nand_path = next();
    else if (a == "--pack") cfg.pack_path = next();
    else if (!a.empty() && a[0] != '-' && rompack::is_pack(a)) cfg.pack_path = a;  // "open with" a pack
    else if (a == "--spi") cfg.spi_path = next();
    else if (a == "--spi-from-image") cfg.spi_image = next();
    else if (a == "--rom") cfg.rom_path = next();
    else if (a == "--hle-boot") set.hle_boot = true;
    else if (a == "--mic") use_mic = true;  // live microphone -> ADC auto-sample input
    else if (a == "--mute") set.muted = true;
    else if (a == "--reboot-at") reboot_at = std::strtod(next().c_str(), nullptr);
    else if (a == "--audio-stretch") set.audio_stretch = std::max(0.0, std::strtod(next().c_str(), nullptr));
    else if (a == "--mic-wav") cfg.mic_wav = next();
    else if (a == "--sdram-cs") cfg.sdram_cs = std::strtol(next().c_str(), nullptr, 0);
    else if (a == "--cpi") cfg.cpi = std::strtol(next().c_str(), nullptr, 0);
    else if (a == "--video-hz") cfg.video_hz = std::strtod(next().c_str(), nullptr);
    else if (a == "--scale") cli_scale = std::max(1, int(std::strtol(next().c_str(), nullptr, 0)));
    else if (a == "--quit-after") quit_after = std::strtod(next().c_str(), nullptr);
    else if (a == "--shot") shot = next();
    else if (a == "--gui-shot") gui_shot = next();  // whole window incl. menus, saved at exit
    else if (a == "--dlc-upload") {  // SECONDS:FILE[:fast], as furbyemu
      const std::string v = next();
      const auto c = v.find(':');
      if (c == std::string::npos) return usage();
      dlc_at = std::strtod(v.substr(0, c).c_str(), nullptr);
      dlc_cli = v.substr(c + 1);
      if (dlc_cli.size() > 5 && dlc_cli.compare(dlc_cli.size() - 5, 5, ":fast") == 0) {
        dlc_cli_fast = true;
        dlc_cli.resize(dlc_cli.size() - 5);
      }
    }
    else if (a == "--shot-every") {
      shot_every = std::strtod(next().c_str(), nullptr);
      shot_prefix = next();
    } else if (a == "--gp-cmd") {  // SECONDS:HEX, a GeneralPlusWrite (bluefluff format)
      const std::string kv = next();
      const auto c = kv.find(':');
      std::vector<uint8_t> bytes;
      if (c == std::string::npos || !ble::parse_hex_bytes(kv.substr(c + 1), &bytes) || bytes.size() > 29)
        return usage();
      gp_cmds.emplace_back(std::strtod(kv.substr(0, c).c_str(), nullptr), bytes);
    } else return usage();
  }
  if (cli_scale) set.scale = cli_scale;
  // Media: command line, then the saved settings (pack or files), then a furby-connect.fcrom next to
  // the executable or at the repo root, then the repo's dataset layout.
  auto no_media = [&] { return cfg.pack_path.empty() && cfg.nand_path.empty() && cfg.spi_path.empty() && cfg.spi_image.empty(); };
  if (no_media() && !set.pack.empty() && rompack::is_pack(set.pack)) cfg.pack_path = set.pack;
  if (no_media() && !set.nand.empty() && exists(set.nand) && exists(set.spi_image)) {
    cfg.nand_path = set.nand;
    cfg.spi_image = set.spi_image;
    if (cfg.rom_path.empty() && exists(set.rom)) cfg.rom_path = set.rom;
  }
  if (no_media()) {
    std::string exe_dir, root;
    if (char* base = SDL_GetBasePath()) {
      exe_dir = base;
      root = exe_dir + "../../";
      SDL_free(base);
    }
    // Release layout: roms/furby-connect.fcrom next to the executable, one level up (build/) or
    // two (build/Release/); the research repo keeps it at the root.
    for (const std::string& r : {exe_dir, exe_dir + "roms/", exe_dir + "../roms/", exe_dir + "../../roms/", root,
                                 std::string("roms/"), std::string()})
      if (cfg.pack_path.empty() && rompack::is_pack(r + "furby-connect.fcrom")) cfg.pack_path = r + "furby-connect.fcrom";
    for (const std::string& r : {root, std::string()}) {
      if (!cfg.pack_path.empty()) break;
      const std::string nand = r + "datasets/furbhax/firmware/extracted/NANDmainFLASH.BIN";
      const std::string img = r + "extracted/nand/fs/GameCode.bin";
      if (exists(nand) && exists(img)) {
        cfg.nand_path = nand;
        cfg.spi_image = img;
        const std::string rom = r + "extracted/rom/gpl162004a_rom_008000-017FFF.bin";
        if (cfg.rom_path.empty() && exists(rom)) cfg.rom_path = rom;  // enables speech decoding
        break;
      }
    }
    if (no_media()) {
      usage();
      return fail("No ROM pack or dumps given, and none found next to the executable.\n"
                  "Start it with a .fcrom file (furbyemu pack makes one) or --nand/--spi-from-image.");
    }
  }
  if (cfg.pack_path.empty() && (cfg.nand_path.empty() || (cfg.spi_path.empty() && cfg.spi_image.empty()))) return usage();
  if (!cfg.pack_path.empty()) std::printf("using ROM pack %s\n", cfg.pack_path.c_str());
  else
    std::printf("using %s and %s%s%s\n", cfg.nand_path.c_str(), cfg.spi_image.empty() ? cfg.spi_path.c_str() : cfg.spi_image.c_str(),
                cfg.rom_path.empty() ? "" : ", internal ROM ", cfg.rom_path.c_str());

  // Window first, so something appears at once even if booting fails.
  if (SDL_Init(SDL_INIT_VIDEO) != 0) return fail(std::string("SDL_Init failed: ") + SDL_GetError());
  const bool have_audio = SDL_InitSubSystem(SDL_INIT_AUDIO) == 0;
  if (!have_audio) std::printf("no audio: %s\n", SDL_GetError());
  std::printf("SDL video driver: %s\n", SDL_GetCurrentVideoDriver());
  constexpr int kMenuH = 22, kStatusH = 24;  // initial guesses; the real heights come from ImGui
  auto view_size = [&](int* w, int* h) {
    if (set.full_view) {
      *w = 320 * set.scale / 2;
      *h = 240 * set.scale / 2;
    } else {
      *w = int(kEyesW) * set.scale;
      *h = int(kEye) * set.scale;
    }
    *h += kMenuH + (set.status_bar ? kStatusH : 0);
  };
  int ww0, wh0;
  view_size(&ww0, &wh0);
  SDL_Window* win = SDL_CreateWindow("furbulator", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, ww0, wh0,
                                     SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
  if (!win) return fail(std::string("SDL_CreateWindow failed: ") + SDL_GetError());
  SDL_RaiseWindow(win);
  // No vsync: presenting must not block, or it eats into the emulation budget of each frame.
  SDL_Renderer* ren = SDL_CreateRenderer(win, -1, 0);
  if (!ren) return fail(std::string("SDL_CreateRenderer failed: ") + SDL_GetError());
  SDL_SetRenderDrawColor(ren, 24, 24, 32, 255);
  SDL_RenderClear(ren);
  SDL_RenderPresent(ren);
  auto resize_window = [&] {
    int w, h;
    view_size(&w, &h);
    SDL_SetWindowSize(win, w, h);
  };

  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImGuiIO& io = ImGui::GetIO();
  const std::string imgui_ini = pref.empty() ? std::string() : pref + "imgui.ini";
  io.IniFilename = imgui_ini.empty() ? nullptr : imgui_ini.c_str();
  ImGui::StyleColorsDark();
  ImGui_ImplSDL2_InitForSDLRenderer(win, ren);
  ImGui_ImplSDLRenderer2_Init(ren);

  FurbyMachine m(cfg);
  std::string err;
  if (!m.setup(&err)) return fail(err);

  // ---- Bluetooth: log of what we send and what the firmware sends back ----
  std::deque<BleLogEntry> ble_log;
  bool ble_log_scroll = false;
  auto log_ble = [&](int kind, const std::string& text) {
    ble_log.push_back({m.seconds(), kind, text});
    while (ble_log.size() > 3000) ble_log.pop_front();
    ble_log_scroll = true;
  };
  std::map<std::vector<uint8_t>, uint64_t> nrf_requests;
  ble::DlcUploader dlc;
  uint32_t slots_filled = 0, slots_active = 0;
  bool slots_known = false;
  auto on_gp = [&](const std::vector<uint8_t>& p) {
    if (p.size() >= 3 && p[1] == 0x00) {
      const std::vector<uint8_t> d(p.begin() + 2, p.end());
      dlc.on_listen(d, m.seconds());
      if (d.size() >= 9 && d[0] == 0x72) {  // SlotsInfo: filled bits in bytes 3-4, active in 7-8 (furble.js)
        slots_filled = uint32_t(d[3]) << 8 | d[4];
        slots_active = uint32_t(d[7]) << 8 | d[8];
        slots_known = true;
      }
    }
    const bool request = p.size() >= 2 && p[1] != 0x00;
    if (request && nrf_requests[p]++ && !(p.size() == 2 && p[1] == 0x0D)) return;  // each request once
    const bool stream = !request && p.size() >= 3 && p[2] == 0x21;
    const std::string text = ble::format_gp_link_packet(p);
    if (!stream || set.show_sensor_stream) log_ble(request ? 2 : 1, text);
    if (set.log_ble_to_terminal && !stream) {
      std::printf("t=%.2fs %s\n", m.seconds(), text.c_str());
      std::fflush(stdout);
    }
  };
  m.nrf.on_gp_packet = on_gp;
  struct ConsoleCmd { std::vector<uint8_t> bytes; bool raw; };
  std::mutex console_mu;
  std::vector<ConsoleCmd> console_q;
  std::thread([&console_mu, &console_q] {  // terminal console (hex + Enter)
    std::string line;
    while (std::getline(std::cin, line)) {
      bool raw = false;
      size_t p = line.find_first_not_of(" \t");
      if (p == std::string::npos) continue;
      if (line.compare(p, 3, "raw") == 0) {
        raw = true;
        p += 3;
      }
      std::vector<uint8_t> b;
      if (!ble::parse_hex_bytes(line.substr(p), &b) || (!raw && b.size() > 29)) {
        std::printf("console: expected hex bytes (max 29), e.g. \"14 ff 00 00\" or \"raw 07 00 00 14 ff 00 00\"\n");
        continue;
      }
      std::lock_guard<std::mutex> lk(console_mu);
      console_q.push_back({b, raw});
    }
  }).detach();
  auto send_ble = [&](const std::vector<uint8_t>& b, bool raw) {
    if (!raw && set.warn_glitch && ble::is_static_glitch_command(b))
      std::printf("WARNING: %s triggers the static glitch (name specific %u > 128): the firmware plays a wrong clip\n"
                  "         and loops on a junk sequence pointer until a reboot; eyes/sound may corrupt and the toy\n"
                  "         may crash (131). Sending anyway (the terminal / --gp-cmd don't ask).\n",
                  hex_bytes(b).c_str(), unsigned(b[5]));
    const std::string name = raw ? "" : ble::describe_gp_write(b);
    const std::string text = std::string(raw ? "nRF->GP records: " : "GeneralPlusWrite: ") + hex_bytes(b) +
                             (name.empty() ? "" : " (" + name + ")");
    log_ble(0, text);
    if (set.log_ble_to_terminal) std::printf("t=%.2fs %s\n", m.seconds(), text.c_str());
    if (raw) m.nrf.queue_records(b);
    else m.nrf.queue_app_write(b);
    m.sync();
  };

  std::string dlc_msg;
  bool dlc_fast = false;
  auto start_dlc = [&](const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    std::vector<uint8_t> d((std::istreambuf_iterator<char>(f)), {});
    std::string base = path.substr(path.find_last_of("/\\") + 1);
    for (auto& ch : base) ch = char(std::toupper(static_cast<unsigned char>(ch)));
    if (d.empty()) {
      dlc_msg = "cannot read " + path;
      return;
    }
    if (!dlc.start(m.nrf, d, base.substr(0, 12), 0x02, dlc_fast, m.seconds())) {
      dlc_msg = "cannot start the upload";
      return;
    }
    m.sync();
    log_ble(0, "DLC upload: " + path + " (" + std::to_string(d.size()) + " bytes) as " + base.substr(0, 12));
    dlc_msg.clear();
  };
  if (m.spi_synth_bytes) std::printf("SPI NOR synthesized from %s - assumption, not a dump\n", cfg.spi_image.c_str());
  auto do_boot = [&]() -> bool {
    if (m.soc.internal_rom_mapped() && !set.hle_boot) {
      m.soc.reset();  // real boot: the internal ROM runs from its reset vector (0xF000)
      std::printf("booting through the internal ROM (reset vector %04X)\n", m.soc.bus().read(0xFFF7));
      return true;
    }
    const auto rep = m.boot();
    if (rep.outcome == BootRomHle::Outcome::Booted) return true;
    for (const auto& l : rep.log) std::printf("  rom: %s\n", l.c_str());
    return false;
  };
  if (!do_boot()) return fail("The boot ROM did not start user code (see the terminal for its log).");

  // ---- sound ----
  SDL_AudioDeviceID out_dev = 0;
  int out_rate = 0;
  auto open_out = [&](int rate) {
    if (!have_audio) return;
    if (out_dev) SDL_CloseAudioDevice(out_dev);
    SDL_AudioSpec want{}, have{};
    want.freq = rate;
    want.format = AUDIO_S16SYS;
    want.channels = 2;
    want.samples = 512;
    out_dev = SDL_OpenAudioDevice(nullptr, 0, &want, &have, 0);
    out_rate = rate;
    if (!out_dev) std::printf("cannot open audio output: %s\n", SDL_GetError());
    else SDL_PauseAudioDevice(out_dev, set.muted ? 1 : 0);
  };
  m.dac.capture = true;
  SDL_AudioDeviceID in_dev = 0;
  std::deque<int16_t> mic_q;
  bool noise = false;
  auto open_mic = [&](bool on) {
    if (in_dev) {
      SDL_CloseAudioDevice(in_dev);
      in_dev = 0;
    }
    mic_q.clear();
    if (!on || !have_audio) return;
    SDL_AudioSpec want{}, have{};
    want.freq = 20000;
    want.format = AUDIO_S16SYS;
    want.channels = 1;
    want.samples = 512;
    in_dev = SDL_OpenAudioDevice(nullptr, 1, &want, &have, 0);
    if (!in_dev) std::printf("cannot open microphone: %s\n", SDL_GetError());
    else SDL_PauseAudioDevice(in_dev, 0);
  };
  open_mic(use_mic);
  std::vector<int16_t> resampled;  // dynamic rate control state
  double rs_pos = 0, rs_ratio_sum = 0, rs_ratio = 1.0, rs_queue_avg = 0.10;
  int16_t rs_last_l = 0, rs_last_r = 0;
  uint64_t rs_ratio_n = 0, rs_dropped = 0;
  std::mt19937 rng(1);
  auto live_mic = [&]() -> uint16_t {
    if (noise) return uint16_t(int16_t(std::uniform_int_distribution<int>(-20000, 20000)(rng)) ^ 0x8000);
    if (mic_q.empty()) return 0x8000;  // silence
    const int16_t v = mic_q.front();
    mic_q.pop_front();
    return uint16_t(v ^ 0x8000);
  };
  const bool use_live_mic = cfg.mic_wav.empty();
  if (use_live_mic) m.adc.mic = live_mic;

  // ---- inputs ----
  // Orientation presets (gravity in g; names as the firmware's debug page prints them).
  struct Orient { const char* name; double x, y, z; };
  static const Orient kOrient[] = {{"Upright", 0, -1, 0},       {"Upside down", 0, 1, 0},
                                   {"Lying on left", 1, 0, 0},  {"Lying on right", -1, 0, 0},
                                   {"Lying on back", 0, 0, 1},  {"Lying on face", 0, 0, -1}};
  int orient = 0;
  bool shake = false;
  int tilt_x = 0, tilt_z = 0;  // -1/0/+1 while arrow keys are held
  std::mt19937 shake_rng(7);
  std::uniform_real_distribution<double> shake_d(-2.0, 2.0);
  auto update_accel = [&] {
    const Orient& o = kOrient[orient];
    double x = o.x, y = o.y, z = o.z;
    if (tilt_x || tilt_z) {  // ~45 degrees from the chosen orientation's "up" axis
      const double c = 0.7071;
      x = x * c + tilt_x * c;
      y = y * c;
      z = z * c + tilt_z * c;
    }
    if (shake) {
      x += shake_d(shake_rng);
      y += shake_d(shake_rng);
      z += shake_d(shake_rng);
    }
    m.accel.set_g(x, y, z);
  };
  // Sensor lines: {port, mask, active level}. IOA inputs are active low, IOB14 active high.
  struct Sensor { const char* name; unsigned port; uint16_t mask; bool level; };
  static const Sensor kSensor[7] = {{"Antenna 1", 0, 0x0100, false}, {"Antenna 2", 0, 0x0200, false},
                                    {"Antenna 3", 0, 0x0400, false}, {"Antenna 4", 0, 0x0800, false},
                                    {"Tongue", 0, 0x1000, false},    {"Tail", 0, 0x2000, false},
                                    {"Test contact", 1, 0x4000, true}};
  bool sensor_key[7] = {}, sensor_gui[7] = {}, sensor_now[7] = {};
  auto apply_sensors = [&] {
    for (int i = 0; i < 7; ++i) {
      const bool on = sensor_key[i] || sensor_gui[i];
      if (on == sensor_now[i]) continue;
      sensor_now[i] = on;
      const Sensor& s = kSensor[i];
      if (on) m.gpio.drive_input(s.port, s.mask, s.level ? s.mask : 0);
      else m.gpio.release_input(s.port, s.mask);
      m.sync();
    }
  };
  struct SchedInput { double t; unsigned port; uint16_t mask; int level; };
  std::vector<SchedInput> sched;
  int mask = -1;  // fitted sleep-mask entry, kept across reboots
  auto fit_mask = [&](int entry) {
    mask = entry;
    m.set_sleep_mask(entry);
    std::printf("t=%.2fs sleep mask: %s\n", m.seconds(), FurbyMachine::sleep_mask_name(m.sleep_mask()));
  };

  // ---- run state ----
  using clock = std::chrono::steady_clock;
  const auto t0 = clock::now();
  bool running = true, paused = false, trapped = false;
  double wall_emulated = 0;
  double speed = 0, speed_emu = 0, speed_wall = 0;
  auto speed_at = clock::now();
  auto frame_start = clock::now();
  std::vector<uint32_t> px, img;
  unsigned img_w = 0, img_h = 0;
  SDL_Texture* tex = nullptr;
  unsigned tex_w = 0, tex_h = 0;
  double render_s = 0, emu_s = 0;
  uint64_t renders = 0;
  double next_shot = shot_every;
  std::set<uint32_t> breakpoints;
  std::string status_msg;
  double status_msg_until = 0;
  auto note = [&](const std::string& s) {
    status_msg = s;
    status_msg_until = std::chrono::duration<double>(clock::now() - t0).count() + 4;
    std::printf("%s\n", s.c_str());
  };

  // Reboot: rebuild the machine in place (every chip back to its power-on state; references to
  // `m` held by the callbacks stay valid), optionally keeping the NAND contents.
  auto reboot = [&](bool keep_nand) {
    std::vector<uint8_t> nand;
    if (keep_nand) nand.assign(m.nand.image(), m.nand.image() + NandTc58bvg0s3::kImageSize);
    m.~FurbyMachine();
    new (&m) FurbyMachine(cfg);
    std::string e2;
    if (!m.setup(&e2)) {
      note("reboot failed: " + e2);
      trapped = true;
      return;
    }
    if (keep_nand) std::copy(nand.begin(), nand.end(), m.nand.image());
    nrf_requests.clear();
    m.nrf.on_gp_packet = on_gp;
    m.dac.capture = true;
    if (use_live_mic) m.adc.mic = live_mic;
    if (mask >= 0) m.set_sleep_mask(mask);
    for (bool& s : sensor_now) s = false;
    if (!do_boot()) {
      note("reboot: the boot ROM did not start user code");
      trapped = true;
      return;
    }
    trapped = false;
    wall_emulated = 0;
    rs_pos = 0;
    if (out_dev) SDL_ClearQueuedAudio(out_dev);
    note(keep_nand ? "rebooted (NAND contents kept)" : "rebooted (NAND reloaded from the image)");
  };
  // Switch to a ROM pack (File menu, drag and drop, Settings): the pack replaces all media.
  auto load_pack = [&](const std::string& path) {
    std::string e2;
    std::vector<rompack::SectionInfo> t;
    uint16_t ver;
    if (!rompack::read_table(path, &t, &ver, &e2)) {
      note(e2);
      return;
    }
    cfg.pack_path = path;
    cfg.nand_path.clear();
    cfg.spi_path.clear();
    cfg.spi_image.clear();
    cfg.rom_path.clear();
    set.pack = path;
    reboot(false);
    note("loaded ROM pack " + path);
  };
  auto test_mode = [&](bool select) {  // production test: contact (IOB14) touched at power-on
    reboot(true);
    m.gpio.drive_input(1, 0x4000, 0x4000);
    sched.clear();
    sched.push_back({1.0, 1, 0x4000, -1});
    if (!select) {  // touch again inside the selection window -> mode A
      sched.push_back({1.5, 1, 0x4000, 1});
      sched.push_back({2.0, 1, 0x4000, -1});
    }
    note(select ? "production test: selection window open ~0.5-3 s (7 = A, 6 = B, 5 = C, 1-4 = D)"
                : "production test: entering mode A (TM A01); 7 = next test");
  };
  auto save_screenshot = [&] {
    char nm[64];
    std::snprintf(nm, sizeof nm, "furbulator_%07.2fs.ppm", m.seconds());
    if (!img.empty() && GplSpriteRenderer::write_ppm(nm, img, img_w, img_h)) note(std::string("screenshot -> ") + nm);
  };
  auto set_muted = [&](bool mu) {
    set.muted = mu;
    if (out_dev) SDL_PauseAudioDevice(out_dev, mu ? 1 : 0);
  };
  auto wake = [&] {
    note("power on (wake input; the real wake source is not known)");
    reboot(true);
  };

  // ---- static glitch: confirmation before sending, outcome check after ----
  std::vector<uint8_t> pending_glitch;  // command waiting for confirmation
  bool open_glitch_confirm = false, glitch_seen = false, show_glitch_notice = false;
  uint32_t glitch_ptr = 0;
  double glitch_at = 0;
  auto request_send = [&](const std::vector<uint8_t>& b, bool raw) {  // GUI senders
    if (!raw && set.warn_glitch && ble::is_static_glitch_command(b)) {
      pending_glitch = b;
      open_glitch_confirm = true;
      return;
    }
    send_ble(b, raw);
  };

  // ---- debug tool state ----
  char pack_input[512] = "";
  bool open_pack_popup = false;
  char ble_input[256] = "";
  char dlc_path[512] = "";
  int dlc_slot = 0;
  bool ble_raw = false;
  float antenna_rgb[3] = {1, 0, 0};
  int act[4] = {0x21, 0, 0, 0};  // trigger action: input, index, subindex, specific
  int mem_region = 0;
  uint32_t mem_goto = 0;
  bool mem_goto_pending = false;
  int mem_edit = -1;  // index being edited
  char mem_edit_buf[16] = "";
  bool io_writes = false;
  char io_filter[32] = "";
  bool io_named_only = true;
  char bp_input[16] = "";

  auto io_value = [&](uint16_t a) { return m.soc.io().peek(a); };
  std::vector<uint16_t> io_named;  // addresses with a known name (built once)
  for (uint32_t a = 0x7000; a < 0x8000; ++a)
    if (gpl_reg_info(uint16_t(a))) io_named.push_back(uint16_t(a));
  auto ram = [&](uint16_t a) { return m.soc.sram().words()[a]; };

  // ---- main loop ----
  while (running) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
      ImGui_ImplSDL2_ProcessEvent(&e);
      if (e.type == SDL_QUIT) running = false;
      if (e.type == SDL_WINDOWEVENT && e.window.event == SDL_WINDOWEVENT_CLOSE) running = false;
      if (e.type == SDL_DROPFILE) {  // drag and drop a .fcrom onto the window
        const std::string f = e.drop.file;
        SDL_free(e.drop.file);
        if (rompack::is_pack(f)) {
          load_pack(f);
        } else if (f.size() > 4 && (f.substr(f.size() - 4) == ".dlc" || f.substr(f.size() - 4) == ".DLC")) {
          start_dlc(f);  // drop a DLC: upload it like the app does
          set.w_ble = true;
          note("DLC upload started: " + f);
        } else {
          note("not a Furby ROM pack or DLC: " + f);
        }
      }
      const bool typing = io.WantTextInput;
      if ((e.type == SDL_KEYDOWN || e.type == SDL_KEYUP) && !e.key.repeat && !typing) {
        const SDL_Keycode k = e.key.keysym.sym;
        const bool down = e.type == SDL_KEYDOWN;
        const bool ctrl = e.key.keysym.mod & KMOD_CTRL, shift = e.key.keysym.mod & KMOD_SHIFT;
        if (m.powered_off() && down &&
            ((k >= SDLK_1 && k <= SDLK_7) || k == SDLK_k || k == SDLK_u || k == SDLK_LEFT || k == SDLK_RIGHT ||
             k == SDLK_UP || k == SDLK_DOWN)) {
          wake();
          continue;
        }
        if (k >= SDLK_1 && k <= SDLK_7) {
          sensor_key[k - SDLK_1] = down;
        } else if (k == SDLK_LEFT || k == SDLK_RIGHT) {
          tilt_x = down ? (k == SDLK_LEFT ? -1 : 1) : 0;
        } else if (k == SDLK_UP || k == SDLK_DOWN) {
          tilt_z = down ? (k == SDLK_UP ? 1 : -1) : 0;
        } else if (k == SDLK_k) {
          shake = down;
        } else if (k == SDLK_n) {
          noise = down;
        } else if (down) {
          switch (k) {
            case SDLK_q: if (ctrl) running = false; break;
            case SDLK_SPACE:
              paused = !paused;
              if (out_dev) SDL_ClearQueuedAudio(out_dev);
              break;
            case SDLK_f: set.realtime = !set.realtime; break;
            case SDLK_d: send_ble({0xDB}, false); break;
            case SDLK_r: reboot(!shift); break;
            case SDLK_z: fit_mask(mask == 0 ? -1 : 0); break;
            case SDLK_p: fit_mask(mask >= 7 ? -1 : mask < 0 ? 0 : (mask == 0 ? 2 : mask + 1)); break;
            case SDLK_t: test_mode(shift); break;
            case SDLK_u: orient = orient == 1 ? 0 : 1; break;
            case SDLK_m: set_muted(!set.muted); break;
            case SDLK_TAB:
              set.full_view = !set.full_view;
              resize_window();
              break;
            case SDLK_s: save_screenshot(); break;
            case SDLK_F1: set.w_keys = !set.w_keys; break;
            default: break;
          }
        }
      }
    }
    apply_sensors();

    // ---- emulation ----
    const auto now = clock::now();
    const double dt = std::chrono::duration<double>(now - frame_start).count();
    frame_start = now;
    if (!paused && !trapped && !m.powered_off()) {
      wall_emulated += dt;
      const double target = set.realtime ? wall_emulated : 1e300;
      const auto e0 = clock::now();
      const auto deadline = e0 + std::chrono::milliseconds(15);
      while (m.seconds() < target) {
        update_accel();
        if (!breakpoints.empty()) {  // instruction by instruction while breakpoints are set
          bool hit = false;
          for (int i = 0; i < 4096 && !hit; ++i) {
            if (!m.step()) break;
            if (breakpoints.count(m.soc.cpu().pc22())) hit = true;
          }
          if (hit) {
            paused = true;
            char b[64];
            std::snprintf(b, sizeof b, "breakpoint at %06X", m.soc.cpu().pc22());
            note(b);
            set.w_cpu = true;
            break;
          }
          if (m.soc.cpu().trapped()) trapped = true;
        } else if (m.run(4096) < 4096) {
          if (!m.powered_off()) trapped = true;
        }
        if (m.powered_off()) {
          note("powered off (firmware sent nRF request 0D); touch a sensor (1-7), tilt or shake to wake");
          if (out_dev) SDL_ClearQueuedAudio(out_dev);
          break;
        }
        for (size_t i = 0; i < sched.size();) {
          if (m.seconds() < sched[i].t) {
            ++i;
            continue;
          }
          if (sched[i].level < 0) m.gpio.release_input(sched[i].port, sched[i].mask);
          else m.gpio.drive_input(sched[i].port, sched[i].mask, sched[i].level ? sched[i].mask : 0);
          m.sync();
          sched.erase(sched.begin() + long(i));
        }
        if (reboot_at >= 0 && m.seconds() >= reboot_at) {
          reboot_at = -1;
          reboot(true);
          break;
        }
        for (auto& gc : gp_cmds)
          if (!gc.second.empty() && m.seconds() >= gc.first) {
            send_ble(gc.second, false);
            gc.second.clear();
          }
        {
          std::lock_guard<std::mutex> lk(console_mu);
          for (auto& c : console_q) send_ble(c.bytes, c.raw);
          console_q.clear();
        }
        if (dlc_at >= 0 && m.seconds() >= dlc_at) {
          dlc_at = -1;
          dlc_fast = dlc_cli_fast;
          start_dlc(dlc_cli);
        }
        if (dlc.state() == ble::DlcUploader::State::Sending) {
          const size_t before = m.nrf.queued();
          dlc.pump(m.nrf, m.seconds());
          if (m.nrf.queued() != before) m.sync();
        }
        if (trapped || clock::now() >= deadline) break;
      }
      emu_s += std::chrono::duration<double>(clock::now() - e0).count();
      if (trapped) {
        const auto& t = m.soc.cpu().trap();
        char b[160];
        std::snprintf(b, sizeof b, "CPU trap at %06X op %04X: %s", t.addr, t.op, t.reason.c_str());
        note(b);
      }
      // Sound: dynamic rate control (~100 ms queued; the ratio follows the smoothed queue level
      // within +-audio_stretch %, so emulation-vs-real-time differences don't cause gaps).
      if (have_audio) {
        const int rate = int(m.dac.service_hz() + 0.5);
        if (rate != out_rate) open_out(rate);
        if (out_dev && !m.dac.out.empty()) {
          const double queued = double(SDL_GetQueuedAudioSize(out_dev)) / (4.0 * rate);
          if (queued < 0.4) {
            const double target_q = 0.10;
            rs_queue_avg += (queued - rs_queue_avg) * 0.02;
            const double dev = set.audio_stretch / 100.0;
            const double want = std::min(1.0 + dev, std::max(1.0 - dev, 1.0 + dev * (target_q - rs_queue_avg) / target_q));
            rs_ratio += (want - rs_ratio) * 0.01;
            const double ratio = rs_ratio;
            const size_t in_frames = m.dac.out.size() / 2;
            resampled.clear();
            while (rs_pos + 1.0 < double(in_frames) + 1.0) {
              const size_t i = size_t(rs_pos);
              const double f = rs_pos - double(i);
              const int16_t l0 = i ? m.dac.out[2 * (i - 1)] : rs_last_l, r0 = i ? m.dac.out[2 * (i - 1) + 1] : rs_last_r;
              const int16_t l1 = m.dac.out[2 * i], r1 = m.dac.out[2 * i + 1];
              resampled.push_back(int16_t(l0 + (l1 - l0) * f));
              resampled.push_back(int16_t(r0 + (r1 - r0) * f));
              rs_pos += 1.0 / ratio;
              if (size_t(rs_pos) >= in_frames) break;
            }
            rs_pos -= double(in_frames);
            if (rs_pos < 0) rs_pos = 0;
            rs_last_l = m.dac.out[2 * (in_frames - 1)];
            rs_last_r = m.dac.out[2 * (in_frames - 1) + 1];
            SDL_QueueAudio(out_dev, resampled.data(), Uint32(resampled.size() * sizeof(int16_t)));
            rs_ratio_sum += ratio;
            ++rs_ratio_n;
          } else {
            ++rs_dropped;
          }
        }
        m.dac.out.clear();
      }
      if (set.realtime && m.seconds() + 0.1 < target) wall_emulated = m.seconds();  // fell behind
    } else {
      m.dac.out.clear();
    }
    if (in_dev) {  // microphone samples for the ADC (bounded to ~0.5 s)
      int16_t buf[1024];
      Uint32 got;
      while ((got = SDL_DequeueAudio(in_dev, buf, sizeof buf)) > 0)
        for (Uint32 i = 0; i < got / 2; ++i) mic_q.push_back(buf[i]);
      while (mic_q.size() > 10000) mic_q.pop_front();
    }
    {  // speed (emulated seconds per wall second, over ~0.5 s)
      const double w = std::chrono::duration<double>(clock::now() - speed_at).count();
      if (w >= 0.5) {
        speed = (m.seconds() - speed_emu) / w;
        speed_emu = m.seconds();
        speed_at = clock::now();
      }
      (void)speed_wall;
    }

    // ---- static glitch outcome ----
    if (set.detect_glitch && !m.powered_off()) {
      const bool active = m.static_glitch_active();
      if (active && !glitch_seen) {
        glitch_ptr = m.sequence_pointer();
        glitch_at = m.seconds();
        char b[200];
        std::snprintf(b, sizeof b,
                      "STATIC GLITCH detected: sequence pointer %08X is outside memory; the firmware loops until a reboot",
                      glitch_ptr);
        note(b);
        log_ble(3, b);
        show_glitch_notice = true;
      }
      glitch_seen = active;
    }

    // ---- picture ----
    const auto r0 = clock::now();
    if (set.full_view) {
      unsigned fw, fh;
      img = m.renderer.render(&fw, &fh);
      img_w = fw;
      img_h = fh;
    } else {
      compose_eyes(m, set.backlight_effect, &img);
      img_w = kEyesW;
      img_h = kEye;
    }
    render_s += std::chrono::duration<double>(clock::now() - r0).count();
    ++renders;
    if (!tex || tex_w != img_w || tex_h != img_h) {
      if (tex) SDL_DestroyTexture(tex);
      tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, int(img_w), int(img_h));
      tex_w = img_w;
      tex_h = img_h;
    }
    SDL_UpdateTexture(tex, nullptr, img.data(), int(img_w * sizeof(uint32_t)));

    // ---- GUI ----
    ImGui_ImplSDLRenderer2_NewFrame();
    ImGui_ImplSDL2_NewFrame();
    ImGui::NewFrame();
    float menu_h = 0;
    if (ImGui::BeginMainMenuBar()) {
      menu_h = ImGui::GetWindowSize().y;
      if (ImGui::BeginMenu("File")) {
        if (ImGui::MenuItem("Open ROM pack...")) {
          std::snprintf(pack_input, sizeof pack_input, "%s", cfg.pack_path.c_str());
          open_pack_popup = true;
        }
        ImGui::TextDisabled("(or drop a .fcrom file on the window)");
        ImGui::Separator();
        if (ImGui::MenuItem("Save screenshot", "S")) save_screenshot();
        ImGui::Separator();
        if (ImGui::MenuItem("Quit", "Ctrl+Q")) running = false;
        ImGui::EndMenu();
      }
      if (ImGui::BeginMenu("Emulation")) {
        if (ImGui::MenuItem(paused ? "Resume" : "Pause", "Space")) {
          paused = !paused;
          if (out_dev) SDL_ClearQueuedAudio(out_dev);
        }
        ImGui::MenuItem("Real-time speed limit", "F", &set.realtime);
        ImGui::Separator();
        if (ImGui::MenuItem("Reboot (keep NAND)", "R")) reboot(true);
        if (ImGui::MenuItem("Reboot with fresh NAND", "Shift+R")) reboot(false);
        if (ImGui::MenuItem("Power on", nullptr, false, m.powered_off())) wake();
        ImGui::Separator();
        if (ImGui::BeginMenu("Production test mode")) {
          if (ImGui::MenuItem("Mode A (TM A01)", "T")) test_mode(false);
          if (ImGui::MenuItem("Selection window", "Shift+T")) test_mode(true);
          ImGui::TextDisabled("In the window: 7 = A, 6 = B, 5 = C, 1-4 = D");
          ImGui::TextDisabled("In a test: 7 (test contact) = next test");
          ImGui::EndMenu();
        }
        ImGui::Separator();
        bool real = !set.hle_boot;
        if (ImGui::MenuItem("Boot through the internal ROM", nullptr, &real, m.soc.internal_rom_mapped()))
          set.hle_boot = !real;
        ImGui::TextDisabled("(boot choice applies at the next reboot)");
        ImGui::EndMenu();
      }
      if (ImGui::BeginMenu("Input")) {
        if (ImGui::BeginMenu("Accelerometer")) {
          for (int i = 0; i < 6; ++i)
            if (ImGui::MenuItem(kOrient[i].name, i == 1 ? "U" : nullptr, orient == i)) orient = i;
          ImGui::Separator();
          ImGui::MenuItem("Shake (hold K)", nullptr, &shake);
          ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Sleep mask")) {
          if (ImGui::MenuItem("None", nullptr, mask < 0)) fit_mask(-1);
          for (int i = 0; i < 8; ++i) {
            if (i == 1) continue;  // second sleep code: same effect
            if (ImGui::MenuItem(FurbyMachine::sleep_mask_name(i), i == 0 ? "Z" : nullptr, mask == i)) fit_mask(i);
          }
          ImGui::TextDisabled("P cycles the codes; 2-7 select a personality");
          ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Microphone")) {
          bool live = in_dev != 0;
          if (ImGui::MenuItem("Live microphone", nullptr, &live, have_audio && use_live_mic)) open_mic(live);
          ImGui::MenuItem("Noise (hold N)", nullptr, &noise);
          ImGui::EndMenu();
        }
        ImGui::Separator();
        ImGui::MenuItem("Controls window...", nullptr, &set.w_controls);
        ImGui::EndMenu();
      }
      if (ImGui::BeginMenu("View")) {
        if (ImGui::MenuItem("Both eyes", "Tab", !set.full_view)) {
          set.full_view = false;
          resize_window();
        }
        if (ImGui::MenuItem("Full engine frame (320x240)", "Tab", set.full_view)) {
          set.full_view = true;
          resize_window();
        }
        if (ImGui::BeginMenu("Window size")) {
          for (int s = 1; s <= 6; ++s) {
            char l[16];
            std::snprintf(l, sizeof l, "%dx", s);
            if (ImGui::MenuItem(l, nullptr, set.scale == s)) {
              set.scale = s;
              resize_window();
            }
          }
          ImGui::EndMenu();
        }
        ImGui::MenuItem("Simulate the eye backlight", nullptr, &set.backlight_effect);
        if (ImGui::MenuItem("Status bar", nullptr, &set.status_bar)) resize_window();
        ImGui::EndMenu();
      }
      if (ImGui::BeginMenu("Tools")) {
        ImGui::MenuItem("Bluetooth console", nullptr, &set.w_ble);
        ImGui::MenuItem("Controls", nullptr, &set.w_controls);
        if (ImGui::MenuItem("LCD debug menu (BLE DB)", "D")) send_ble({0xDB}, false);
        ImGui::Separator();
        ImGui::MenuItem("Settings", nullptr, &set.w_settings);
        ImGui::EndMenu();
      }
      if (ImGui::BeginMenu("Debug")) {
        ImGui::MenuItem("CPU", nullptr, &set.w_cpu);
        ImGui::MenuItem("Memory", nullptr, &set.w_mem);
        ImGui::MenuItem("I/O registers", nullptr, &set.w_io);
        ImGui::MenuItem("Firmware state", nullptr, &set.w_state);
        ImGui::EndMenu();
      }
      if (ImGui::BeginMenu("Help")) {
        ImGui::MenuItem("Keys", "F1", &set.w_keys);
        ImGui::Separator();
        ImGui::TextDisabled("furbulator: Furby Connect emulator");
        ImGui::TextDisabled("Dear ImGui %s", IMGUI_VERSION);
        ImGui::EndMenu();
      }
      ImGui::EndMainMenuBar();
    }

    // Status bar.
    float status_h = 0;
    if (set.status_bar) {
      const ImGuiViewport* vp = ImGui::GetMainViewport();
      status_h = ImGui::GetFrameHeight() + 4;
      ImGui::SetNextWindowPos(ImVec2(vp->Pos.x, vp->Pos.y + vp->Size.y - status_h));
      ImGui::SetNextWindowSize(ImVec2(vp->Size.x, status_h));
      ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8, 2));
      ImGui::Begin("##status", nullptr,
                   ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings |
                       ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav);
      const double wall_now = std::chrono::duration<double>(clock::now() - t0).count();
      const uint16_t mode = ram(0x53FC), pers = ram(0x4FDF);
      std::string state = m.powered_off() ? "POWERED OFF" : trapped ? "TRAP" : paused ? "PAUSED" : "running";
      ImGui::Text("%s  t=%.1f s  %3.0f%%%s | mode %u %s | %s | personality %s%s%s%s", state.c_str(), m.seconds(),
                  speed * 100, set.realtime ? "" : " (unlimited)", mode, mode_name(mode), app_state_name(ram(0x4370)),
                  personality_name(pers), mask >= 0 ? " | mask " : "", mask >= 0 ? FurbyMachine::sleep_mask_name(mask) : "",
                  m.backlight() ? "" : " | backlight off");
      if (glitch_seen) {
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(1, 0.35f, 0.3f, 1), "| STATIC GLITCH (R reboots)");
      }
      if (!status_msg.empty() && wall_now < status_msg_until) {
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(1, 0.8f, 0.3f, 1), "| %s", status_msg.c_str());
      }
      ImGui::End();
      ImGui::PopStyleVar();
    }

    // Bluetooth console.
    if (set.w_ble) {
      ImGui::SetNextWindowPos(ImVec2(30, 60), ImGuiCond_FirstUseEver);
      ImGui::SetNextWindowSize(ImVec2(520, 420), ImGuiCond_FirstUseEver);
      if (ImGui::Begin("Bluetooth console", &set.w_ble)) {
        ImGui::TextDisabled("App writes to GeneralPlusWrite (bluefluff format), carried over the inferred nRF link.");
        ImGui::SetNextItemWidth(-160);
        bool enter = ImGui::InputTextWithHint("##blein", "hex bytes, e.g. 20 06", ble_input, sizeof ble_input,
                                             ImGuiInputTextFlags_EnterReturnsTrue);
        ImGui::SameLine();
        ImGui::Checkbox("raw", &ble_raw);
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("Send nRF->GP link records ([len][cmd]...) instead");
        ImGui::SameLine();
        if (ImGui::Button("Send") || enter) {
          std::vector<uint8_t> b;
          if (ble::parse_hex_bytes(ble_input, &b) && (ble_raw || b.size() <= 29)) request_send(b, ble_raw);
          else note("Bluetooth console: expected hex bytes (max 29)");
          ImGui::SetKeyboardFocusHere(-1);
        }
        if (ImGui::CollapsingHeader("Presets")) {
          struct Preset { const char* label; std::vector<uint8_t> b; const char* tip; };
          static const Preset kPresets[] = {
              {"Firmware version", {0xFE}, "FE -> FE 04"},
              {"ImHere", {0x20, 0x06}, "20 06 -> 22 + 18 bytes (ID, mood)"},
              {"App mode on", {0x20, 0x02}, "20 02 -> 20 04 EnteredAppMode"},
              {"Sensor stream on", {0x20, 0x0D}, "20 0D (in app mode) -> 21 ... ~30/s"},
              {"Sensor stream off", {0x20, 0x0E}, "20 0E"},
              {"LCD debug menu", {0xDB}, "DB cycles the firmware's debug pages"},
              {"Eyes off", {0xCD, 0x00}, "CD 00 -> backlight off, 20 18"},
              {"Eyes on", {0xCD, 0x01}, "CD 01 -> backlight on, 20 17"},
              {"Slots info", {0x72}, "72 -> DLC slot table"},
          };
          int n = 0;
          for (const auto& p : kPresets) {
            if (n++ % 3) ImGui::SameLine();
            if (ImGui::Button(p.label, ImVec2(160, 0))) request_send(p.b, false);
            if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s", p.tip);
          }
          ImGui::ColorEdit3("##ant", antenna_rgb, ImGuiColorEditFlags_NoInputs);
          ImGui::SameLine();
          if (ImGui::Button("Set antenna colour (14)"))
            send_ble({0x14, uint8_t(antenna_rgb[0] * 255), uint8_t(antenna_rgb[1] * 255), uint8_t(antenna_rgb[2] * 255)},
                     false);
          ImGui::SetNextItemWidth(240);
          ImGui::InputInt4("##act", act);
          for (int& v : act) v = std::max(0, std::min(255, v));
          ImGui::SameLine();
          if (ImGui::Button("Trigger action (13)"))
            request_send({0x13, 0x00, uint8_t(act[0]), uint8_t(act[1]), uint8_t(act[2]), uint8_t(act[3])}, false);
          if (act[0] == 0x21 && act[3] > 128) {
            ImGui::SameLine();
            ImGui::TextColored(ImVec4(1, 0.5f, 0.3f, 1), "static glitch");
          }
          if (ImGui::IsItemHovered())
            ImGui::SetTooltip("13 00 input index subindex specific (bluefluff action list).\n"
                              "Input 33 = names; specific > 128 is out of range (the 'static glitch').");
        }
        if (dlc.state() != ble::DlcUploader::State::Idle && dlc.state() != ble::DlcUploader::State::Done &&
            dlc.state() != ble::DlcUploader::State::Failed)
          ImGui::SetNextItemOpen(true);  // show progress while an upload runs
        if (ImGui::CollapsingHeader("DLC")) {
          ImGui::TextDisabled("Upload like the app: 50 announce, data to FileWrite, 24 05 when stored (or drop a .dlc).");
          ImGui::SetNextItemWidth(-90);
          ImGui::InputTextWithHint("##dlcpath", "path to a .dlc file", dlc_path, sizeof dlc_path);
          ImGui::SameLine();
          const bool busy = dlc.state() == ble::DlcUploader::State::Announced ||
                            dlc.state() == ble::DlcUploader::State::Sending ||
                            dlc.state() == ble::DlcUploader::State::WaitingResult;
          ImGui::BeginDisabled(busy || m.powered_off());
          if (ImGui::Button("Upload", ImVec2(80, 0))) start_dlc(dlc_path);
          ImGui::EndDisabled();
          ImGui::Checkbox("Fast (as fast as the firmware takes it; app pace is ~4 kB/s)", &dlc_fast);
          if (dlc.state() != ble::DlcUploader::State::Idle) {
            ImGui::ProgressBar(dlc.size() ? float(dlc.sent()) / float(dlc.size()) : 0.f, ImVec2(-1, 0));
            ImGui::TextWrapped("%s", dlc.status().c_str());
          }
          if (!dlc_msg.empty()) ImGui::TextColored(ImVec4(1, 0.5f, 0.3f, 1), "%s", dlc_msg.c_str());
          ImGui::Separator();
          if (ImGui::Button("Slots info (72)")) request_send({0x72}, false);
          if (slots_known) {
            ImGui::SameLine();
            ImGui::TextDisabled("filled %04X, active %04X", slots_filled, slots_active);
            for (int i = 0; i < 16; ++i) {
              const bool fil = slots_filled & (1u << i), act = slots_active & (1u << i);
              if (!fil && !act) continue;
              ImGui::Text("  slot %2d: %s", i, act ? "active" : "filled");
            }
          }
          ImGui::SetNextItemWidth(90);
          ImGui::InputInt("Slot", &dlc_slot);
          dlc_slot = std::max(0, std::min(15, dlc_slot));
          const uint8_t sl = uint8_t(dlc_slot);
          if (ImGui::Button("Info (73)")) request_send({0x73, sl}, false);
          ImGui::SameLine();
          if (ImGui::Button("Load (60)")) request_send({0x60, sl}, false);
          ImGui::SameLine();
          if (ImGui::Button("Activate loaded (61)")) request_send({0x61}, false);
          ImGui::SameLine();
          if (ImGui::Button("Deactivate (62)")) request_send({0x62, sl}, false);
          ImGui::SameLine();
          if (ImGui::Button("Delete (74)")) request_send({0x74, sl}, false);
          ImGui::TextDisabled("DLC content plays through action input 75 (bluefluff), e.g. Trigger action 75 0 0 0.");
        }
        ImGui::Separator();
        ImGui::Checkbox("Show sensor stream (21)", &set.show_sensor_stream);
        ImGui::SameLine();
        ImGui::Checkbox("Show nRF requests", &set.show_nrf_requests);
        ImGui::SameLine();
        if (ImGui::SmallButton("Clear")) ble_log.clear();
        ImGui::BeginChild("##blelog", ImVec2(0, 0), ImGuiChildFlags_Borders);
        for (const auto& l : ble_log) {
          if (l.kind == 2 && !set.show_nrf_requests) continue;
          const ImVec4 col = l.kind == 0   ? ImVec4(0.6f, 0.8f, 1, 1)
                             : l.kind == 1 ? ImVec4(0.6f, 1, 0.6f, 1)
                             : l.kind == 3 ? ImVec4(1, 0.45f, 0.35f, 1)
                                           : ImVec4(0.7f, 0.7f, 0.7f, 1);
          ImGui::TextColored(col, "%8.2f %s %s", l.t, l.kind == 0 ? "->" : l.kind == 3 ? "!!" : "<-", l.text.c_str());
        }
        if (ble_log_scroll) ImGui::SetScrollHereY(1.0f);
        ble_log_scroll = false;
        ImGui::EndChild();
      }
      ImGui::End();
    }

    // Controls.
    if (set.w_controls) {
      ImGui::SetNextWindowPos(ImVec2(570, 60), ImGuiCond_FirstUseEver);
      ImGui::SetNextWindowSize(ImVec2(330, 380), ImGuiCond_FirstUseEver);
      if (ImGui::Begin("Controls", &set.w_controls)) {
        ImGui::TextDisabled("Hold a button (or keys 1-7) to press a sensor");
        for (int i = 0; i < 7; ++i) {
          if (i % 2) ImGui::SameLine();
          ImGui::Button(kSensor[i].name, ImVec2(140, 0));
          sensor_gui[i] = ImGui::IsItemActive();
          if (ImGui::IsItemActivated() && m.powered_off()) wake();
        }
        ImGui::Separator();
        ImGui::SetNextItemWidth(160);
        ImGui::Combo("Orientation", &orient, [](void*, int i) { return kOrient[i].name; }, nullptr, 6);
        ImGui::Checkbox("Shake", &shake);
        ImGui::SameLine();
        ImGui::Checkbox("Mic noise", &noise);
        ImGui::Separator();
        int mi = mask < 0 ? 0 : (mask == 0 ? 1 : mask);
        static const char* const kMaskItems[] = {"none", "sleep", "", "Princess", "Popstar", "Pirate", "Ninja", "DJ", "Cat"};
        (void)kMaskItems;
        const char* mask_items[] = {"none", "sleep", "Princess", "Popstar", "Pirate", "Ninja", "DJ", "Cat"};
        int sel = mi == 0 ? 0 : (mi == 1 ? 1 : mi);
        ImGui::SetNextItemWidth(160);
        if (ImGui::Combo("Sleep mask", &sel, mask_items, 8)) fit_mask(sel == 0 ? -1 : (sel == 1 ? 0 : sel));
        ImGui::Separator();
        if (ImGui::Button("Reboot")) reboot(true);
        ImGui::SameLine();
        if (ImGui::Button("Test mode A")) test_mode(false);
        ImGui::SameLine();
        if (ImGui::Button("Test select")) test_mode(true);
        if (m.powered_off()) {
          ImGui::TextColored(ImVec4(1, 0.6f, 0.3f, 1), "Powered off at %.1f s", m.powered_off_at());
          if (ImGui::Button("Power on")) wake();
        }
      }
      ImGui::End();
    }

    // Settings.
    if (set.w_settings) {
      ImGui::SetNextWindowPos(ImVec2(120, 80), ImGuiCond_FirstUseEver);
      ImGui::SetNextWindowSize(ImVec2(520, 330), ImGuiCond_FirstUseEver);
      if (ImGui::Begin("Settings", &set.w_settings)) {
        if (ImGui::BeginTabBar("##tabs")) {
          if (ImGui::BeginTabItem("General")) {
            if (ImGui::SliderInt("Window scale", &set.scale, 1, 8)) resize_window();
            ImGui::Checkbox("Real-time speed limit", &set.realtime);
            bool real = !set.hle_boot;
            if (ImGui::Checkbox("Boot through the internal ROM (next reboot)", &real)) set.hle_boot = !real;
            ImGui::Checkbox("Simulate the eye backlight (IOB13)", &set.backlight_effect);
            if (ImGui::Checkbox("Status bar", &set.status_bar)) resize_window();
            ImGui::EndTabItem();
          }
          if (ImGui::BeginTabItem("Audio")) {
            bool mu = set.muted;
            if (ImGui::Checkbox("Mute", &mu)) set_muted(mu);
            float st = float(set.audio_stretch);
            if (ImGui::SliderFloat("Max speed stretch %", &st, 0, 15, "%.1f")) set.audio_stretch = st;
            ImGui::TextDisabled("Larger = fewer gaps on a slow machine, at a lower pitch.");
            ImGui::Text("Output %d Hz, average ratio %.3f, %llu chunks dropped", out_rate,
                        rs_ratio_n ? rs_ratio_sum / double(rs_ratio_n) : 1.0, (unsigned long long)rs_dropped);
            bool live = in_dev != 0;
            if (ImGui::Checkbox("Live microphone", &live)) open_mic(live);
            ImGui::EndTabItem();
          }
          if (ImGui::BeginTabItem("Media")) {
            ImGui::Text("Current: %s", cfg.pack_path.empty() ? "separate dump files" : ("ROM pack " + cfg.pack_path).c_str());
            static char pack_b[512];
            static bool pack_init = false;
            if (!pack_init) {
              std::snprintf(pack_b, sizeof pack_b, "%s", cfg.pack_path.c_str());
              pack_init = true;
            }
            ImGui::InputText("ROM pack (.fcrom)", pack_b, sizeof pack_b);
            if (ImGui::Button("Load pack and reboot")) load_pack(pack_b);
            ImGui::Separator();
            ImGui::TextDisabled("or separate files:");
            static char nand_b[512], spi_b[512], rom_b[512];
            static bool init = false;
            if (!init) {
              std::snprintf(nand_b, sizeof nand_b, "%s", cfg.nand_path.c_str());
              std::snprintf(spi_b, sizeof spi_b, "%s", cfg.spi_image.c_str());
              std::snprintf(rom_b, sizeof rom_b, "%s", cfg.rom_path.c_str());
              init = true;
            }
            ImGui::InputText("NAND image", nand_b, sizeof nand_b);
            ImGui::InputText("GameCode.bin (SPI)", spi_b, sizeof spi_b);
            ImGui::InputText("Internal ROM", rom_b, sizeof rom_b);
            if (ImGui::Button("Apply and reboot with these files")) {
              if (!exists(nand_b) || !exists(spi_b)) {
                note("Settings: NAND or GameCode file not found");
              } else {
                cfg.pack_path.clear();
                set.pack.clear();
                cfg.nand_path = nand_b;
                cfg.spi_image = spi_b;
                cfg.spi_path.clear();
                cfg.rom_path = exists(rom_b) ? rom_b : "";
                set.nand = cfg.nand_path;
                set.spi_image = cfg.spi_image;
                set.rom = cfg.rom_path;
                reboot(false);
              }
            }
            ImGui::EndTabItem();
          }
          if (ImGui::BeginTabItem("Debug")) {
            ImGui::Checkbox("Print Bluetooth traffic in the terminal", &set.log_ble_to_terminal);
            ImGui::Checkbox("Warn before sending static-glitch commands (13 00 21 .. .. >128)", &set.warn_glitch);
            ImGui::Checkbox("Detect the static glitch (sequence pointer outside memory)", &set.detect_glitch);
            ImGui::Checkbox("Allow writes to I/O registers (Memory / I/O windows)", &io_writes);
            ImGui::Text("Machine: CPI %ld, video IRQ %.1f Hz, DAC fallback %.0f Hz", cfg.cpi, cfg.video_hz, cfg.dac_hz);
            ImGui::Text("Renders %llu (%.2f ms each), emulation time %.1f s", (unsigned long long)renders,
                        renders ? 1000.0 * render_s / double(renders) : 0.0, emu_s);
            ImGui::EndTabItem();
          }
          ImGui::EndTabBar();
        }
        ImGui::Separator();
        ImGui::TextDisabled("Saved to %s", settings_file.empty() ? "(no pref folder)" : settings_file.c_str());
      }
      ImGui::End();
    }

    // CPU.
    if (set.w_cpu) {
      ImGui::SetNextWindowPos(ImVec2(60, 90), ImGuiCond_FirstUseEver);
      ImGui::SetNextWindowSize(ImVec2(360, 420), ImGuiCond_FirstUseEver);
      if (ImGui::Begin("CPU", &set.w_cpu)) {
        Unsp& cpu = m.soc.cpu();
        if (ImGui::Button(paused ? "Continue" : "Pause")) paused = !paused;
        ImGui::SameLine();
        ImGui::BeginDisabled(!paused || m.powered_off());
        if (ImGui::Button("Step")) m.step();
        ImGui::SameLine();
        if (ImGui::Button("Step 100"))
          for (int i = 0; i < 100 && m.step(); ++i) {}
        ImGui::SameLine();
        if (ImGui::Button("Step 1 ms")) {
          const double t = m.seconds() + 0.001;
          while (m.seconds() < t && m.step()) {}
        }
        ImGui::EndDisabled();
        ImGui::Text("PC %06X   SR %04X   FR %04X", cpu.pc22(), cpu.reg(Unsp::SR), cpu.fr());
        static const char* const kRegs[] = {"SP", "R1", "R2", "R3", "R4", "BP"};
        for (int i = 0; i < 6; ++i) {
          uint16_t v = cpu.reg(i);
          ImGui::SetNextItemWidth(70);
          if (i % 3) ImGui::SameLine();
          char id[8];
          std::snprintf(id, sizeof id, "%s", kRegs[i]);
          if (ImGui::InputScalar(id, ImGuiDataType_U16, &v, nullptr, nullptr, "%04X",
                                 ImGuiInputTextFlags_CharsHexadecimal | ImGuiInputTextFlags_EnterReturnsTrue) &&
              paused)
            cpu.set_reg(i, v);
        }
        ImGui::TextDisabled("Register edits apply while paused (Enter).");
        ImGui::Text("Code at PC:");
        for (int k = 0; k < 8; ++k) {
          const uint32_t a = cpu.pc22() + uint32_t(k);
          ImGui::Text("%s %06X  %04X", k == 0 ? ">" : " ", a, m.soc.bus().cpu_read(a));
        }
        if (cpu.trapped()) {
          const auto& t = cpu.trap();
          ImGui::TextColored(ImVec4(1, 0.4f, 0.4f, 1), "Trap at %06X op %04X: %s", t.addr, t.op, t.reason.c_str());
        }
        ImGui::Separator();
        ImGui::SetNextItemWidth(90);
        bool add = ImGui::InputTextWithHint("##bp", "PC (hex)", bp_input, sizeof bp_input,
                                            ImGuiInputTextFlags_CharsHexadecimal | ImGuiInputTextFlags_EnterReturnsTrue);
        ImGui::SameLine();
        if ((ImGui::Button("Add breakpoint") || add) && bp_input[0]) {
          breakpoints.insert(uint32_t(std::strtoul(bp_input, nullptr, 16)) & 0x3FFFFF);
          bp_input[0] = 0;
        }
        uint32_t remove = 0xFFFFFFFF;
        for (uint32_t bp : breakpoints) {
          ImGui::Text("  %06X", bp);
          ImGui::SameLine();
          ImGui::PushID(int(bp));
          if (ImGui::SmallButton("x")) remove = bp;
          ImGui::PopID();
        }
        if (remove != 0xFFFFFFFF) breakpoints.erase(remove);
        if (!breakpoints.empty()) ImGui::TextDisabled("Breakpoints slow emulation (single-stepping).");
      }
      ImGui::End();
    }

    // Memory.
    if (set.w_mem) {
      ImGui::SetNextWindowPos(ImVec2(90, 120), ImGuiCond_FirstUseEver);
      ImGui::SetNextWindowSize(ImVec2(620, 440), ImGuiCond_FirstUseEver);
      if (ImGui::Begin("Memory", &set.w_mem)) {
        static const char* const kRegions[] = {"Internal SRAM (words 0x0000-0x6FFF)", "I/O registers (0x7000-0x7FFF)",
                                               "SDRAM (8M words)", "CPU address space (22-bit, banked)",
                                               "NAND image (bytes)"};
        ImGui::SetNextItemWidth(300);
        if (ImGui::Combo("Region", &mem_region, kRegions, 5)) mem_edit = -1;
        ImGui::SameLine();
        ImGui::SetNextItemWidth(100);
        if (ImGui::InputScalar("Address##goto", ImGuiDataType_U32, &mem_goto, nullptr, nullptr, "%X",
                               ImGuiInputTextFlags_CharsHexadecimal | ImGuiInputTextFlags_EnterReturnsTrue))
          mem_goto_pending = true;
        ImGui::SameLine();
        if (ImGui::Button("Go")) mem_goto_pending = true;
        const bool bytes = mem_region == 4;
        size_t size = 0;
        uint32_t base = 0;
        switch (mem_region) {
          case 0: size = 0x7000; break;
          case 1: size = 0x1000; base = 0x7000; break;
          case 2: size = m.sdram.words().size(); break;
          case 3: size = 0x400000; break;
          case 4: size = NandTc58bvg0s3::kImageSize; break;
        }
        auto read = [&](size_t i) -> unsigned {
          switch (mem_region) {
            case 0: return m.soc.sram().words()[i];
            case 1: return io_value(uint16_t(0x7000 + i));
            case 2: return m.sdram.words()[i];
            case 3: {
              const uint32_t a = uint32_t(i);
              if (a >= 0x7000 && a < 0x8000) return io_value(uint16_t(a));  // no read side effects
              return m.soc.bus().cpu_read(a);
            }
            default: return m.nand.image()[i];
          }
        };
        auto write = [&](size_t i, unsigned v) {
          switch (mem_region) {
            case 0: m.soc.sram().words()[i] = uint16_t(v); break;
            case 1:
              if (io_writes) m.soc.bus().write(0x7000 + uint32_t(i), uint16_t(v));
              else note("I/O writes are off (Settings -> Debug)");
              break;
            case 2: m.sdram.words()[i] = uint16_t(v); break;
            case 3:
              if (i >= 0x7000 && i < 0x8000 && !io_writes) note("I/O writes are off (Settings -> Debug)");
              else m.soc.bus().cpu_write(uint32_t(i), uint16_t(v));
              break;
            default: m.nand.image()[i] = uint8_t(v); break;
          }
        };
        ImGui::TextDisabled("Double-click a value to edit (hex, Enter). Values update live.");
        const int cols = bytes ? 16 : 8;
        const size_t rows = (size + size_t(cols) - 1) / size_t(cols);
        ImGui::BeginChild("##mem", ImVec2(0, 0), ImGuiChildFlags_Borders);
        const float line_h = ImGui::GetTextLineHeightWithSpacing();
        if (mem_goto_pending) {
          const size_t want = size_t(mem_goto) - (mem_region == 1 && mem_goto >= 0x7000 ? 0x7000 : 0);
          const size_t idx = std::min(size - 1, want);
          ImGui::SetScrollY(float(idx / size_t(cols)) * line_h);
          mem_goto_pending = false;
        }
        ImGuiListClipper clip;
        clip.Begin(int(std::min<size_t>(rows, 0x7FFFFFFF)), line_h);
        while (clip.Step()) {
          for (int r = clip.DisplayStart; r < clip.DisplayEnd; ++r) {
            const size_t row0 = size_t(r) * size_t(cols);
            ImGui::Text("%07zX:", base + row0);
            for (int c = 0; c < cols; ++c) {
              const size_t i = row0 + size_t(c);
              if (i >= size) break;
              ImGui::SameLine();
              ImGui::PushID(int(i & 0x7FFFFFFF));
              if (mem_edit == int(i)) {
                ImGui::SetNextItemWidth(bytes ? 24 : 40);
                ImGui::SetKeyboardFocusHere();
                if (ImGui::InputText("##e", mem_edit_buf, sizeof mem_edit_buf,
                                     ImGuiInputTextFlags_CharsHexadecimal | ImGuiInputTextFlags_EnterReturnsTrue)) {
                  write(i, unsigned(std::strtoul(mem_edit_buf, nullptr, 16)));
                  mem_edit = -1;
                } else if (ImGui::IsItemDeactivated()) {
                  mem_edit = -1;
                }
              } else {
                const unsigned v = read(i);
                ImGui::Text(bytes ? "%02X" : "%04X", v);
                if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(0)) {
                  mem_edit = int(i);
                  std::snprintf(mem_edit_buf, sizeof mem_edit_buf, bytes ? "%02X" : "%04X", v);
                }
              }
              ImGui::PopID();
            }
          }
        }
        ImGui::EndChild();
      }
      ImGui::End();
    }

    // I/O registers.
    if (set.w_io) {
      ImGui::SetNextWindowPos(ImVec2(120, 150), ImGuiCond_FirstUseEver);
      ImGui::SetNextWindowSize(ImVec2(520, 420), ImGuiCond_FirstUseEver);
      if (ImGui::Begin("I/O registers", &set.w_io)) {
        ImGui::SetNextItemWidth(160);
        ImGui::InputTextWithHint("##iof", "filter (name or address)", io_filter, sizeof io_filter);
        ImGui::SameLine();
        ImGui::Checkbox("named only", &io_named_only);
        ImGui::SameLine();
        ImGui::Checkbox("allow writes", &io_writes);
        ImGui::TextDisabled("Latched values (no read side effects). Names: GPL162004A doc, * = GPL162002A sibling.");
        if (ImGui::BeginTable("##io", 3, ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY | ImGuiTableFlags_BordersInnerV)) {
          ImGui::TableSetupColumn("Addr", ImGuiTableColumnFlags_WidthFixed, 50);
          ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthFixed, 70);
          ImGui::TableSetupColumn("Name");
          ImGui::TableSetupScrollFreeze(0, 1);
          ImGui::TableHeadersRow();
          const std::string filt = io_filter;
          std::vector<uint16_t> all;
          if (!io_named_only)
            for (uint32_t a = 0x7000; a < 0x8000; ++a) all.push_back(uint16_t(a));
          for (uint16_t a : io_named_only ? io_named : all) {
            const GplRegInfo* ri = io_named_only ? gpl_reg_info(a) : gpl_reg_info(a);
            const uint16_t v = io_value(a);
            if (!io_named_only && !ri && !v) continue;
            char as[8];
            std::snprintf(as, sizeof as, "%04X", a);
            if (!filt.empty()) {
              std::string hay = std::string(as) + " " + (ri ? ri->name : "");
              std::string lf = filt, lh = hay;
              std::transform(lf.begin(), lf.end(), lf.begin(), ::tolower);
              std::transform(lh.begin(), lh.end(), lh.begin(), ::tolower);
              if (lh.find(lf) == std::string::npos) continue;
            }
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(as);
            ImGui::TableNextColumn();
            ImGui::PushID(int(a));
            uint16_t nv = v;
            ImGui::SetNextItemWidth(-1);
            if (ImGui::InputScalar("##v", ImGuiDataType_U16, &nv, nullptr, nullptr, "%04X",
                                   ImGuiInputTextFlags_CharsHexadecimal | ImGuiInputTextFlags_EnterReturnsTrue)) {
              if (io_writes) m.soc.bus().write(a, nv);
              else note("I/O writes are off (tick 'allow writes')");
            }
            ImGui::PopID();
            ImGui::TableNextColumn();
            if (ri) {
              ImGui::Text("%s%s", ri->name, ri->src == 2 ? "*" : "");
              if (ImGui::IsItemHovered() && ri->desc && *ri->desc) ImGui::SetTooltip("%s", ri->desc);
            }
          }
          ImGui::EndTable();
        }
      }
      ImGui::End();
    }

    // Firmware state.
    if (set.w_state) {
      ImGui::SetNextWindowPos(ImVec2(600, 90), ImGuiCond_FirstUseEver);
      ImGui::SetNextWindowSize(ImVec2(400, 440), ImGuiCond_FirstUseEver);
      if (ImGui::Begin("Firmware state", &set.w_state)) {
        ImGui::TextDisabled("Firmware variables found by disassembly (see emu/README.md).");
        const uint16_t mode = ram(0x53FC);
        ImGui::Text("Mode (0x53FC)            %u  %s", mode, mode_name(mode));
        ImGui::Text("App state (0x4370)       %u  %s", ram(0x4370), app_state_name(ram(0x4370)));
        ImGui::Text("Personality (0x4FDF)     %u  %s", ram(0x4FDF), personality_name(ram(0x4FDF)));
        const uint32_t rtc = uint32_t(ram(0x549E)) | uint32_t(ram(0x549F)) << 16;
        const uint32_t last = uint32_t(ram(0x4F77)) | uint32_t(ram(0x4F78)) << 16;
        ImGui::Text("RTC (0x549E)             %.1f s", rtc / 2.0);
        if (mode == 3)
          ImGui::Text("Inactivity               %.1f s of 60 s (then sleep)", rtc >= last ? (rtc - last) / 2.0 : 0.0);
        ImGui::Separator();
        ImGui::Text("Power                    %s", m.powered_off() ? "OFF (nRF request 0D)" : "on");
        ImGui::Text("Eye backlight (IOB13)    %s", m.backlight() ? "on" : "off");
        ImGui::Text("Fade 0x7030              %02X", io_value(0x7030) & 0xFF);
        ImGui::Text("Sleep mask               %s  (detect pin IOE15 %s)", FurbyMachine::sleep_mask_name(m.sleep_mask()),
                    (m.gpio.pins(4) & 0x8000) ? "high" : "low");
        ImGui::Text("Mask readings A/B        %04X / %04X", ram(0x5A76), ram(0x5A77));
        ImGui::Text("Accelerometer            %s%s", kOrient[orient].name, shake ? " + shake" : "");
        const uint16_t ioa = m.gpio.pins(0), iob = m.gpio.pins(1);
        ImGui::Text("Sensors                  ant %c%c%c%c tongue %c tail %c contact %c", (ioa & 0x100) ? '-' : '1',
                    (ioa & 0x200) ? '-' : '2', (ioa & 0x400) ? '-' : '3', (ioa & 0x800) ? '-' : '4',
                    (ioa & 0x1000) ? '-' : 'X', (ioa & 0x2000) ? '-' : 'X', (iob & 0x4000) ? 'X' : '-');
        ImGui::Separator();
        ImGui::Text("BLE app link             %s, ID from nRF %s", ram(0x531C) ? "connected flag set" : "idle",
                    ram(0x534C) ? "received" : "not yet");
        ImGui::Text("nRF packets              %llu to GP, %zu from GP", (unsigned long long)m.nrf.packets_delivered,
                    m.nrf.gp_packets.size());
        ImGui::Text("DAC                      %.0f Hz, %llu words played", m.dac.service_hz(),
                    (unsigned long long)m.dac.words_played);
        ImGui::Text("Eye frames               IOC5 %llu, IOC9 %llu", (unsigned long long)m.eye_commits[0],
                    (unsigned long long)m.eye_commits[1]);
        ImGui::Text("CPU                      PC %06X, %llu cycles", m.soc.cpu().pc22(), (unsigned long long)m.elapsed);
      }
      ImGui::End();
    }

    // Keys.
    if (set.w_keys) {
      ImGui::SetNextWindowPos(ImVec2(200, 70), ImGuiCond_FirstUseEver);
      ImGui::SetNextWindowSize(ImVec2(470, 400), ImGuiCond_FirstUseEver);
      if (ImGui::Begin("Keys", &set.w_keys)) {
        static const char* const kKeys[][2] = {
            {"Space", "pause / resume"}, {"F", "real-time limit on/off"}, {"Tab", "eyes <-> full engine frame"},
            {"S", "screenshot (PPM)"}, {"M", "mute"}, {"R / Shift+R", "reboot (NAND kept / fresh NAND)"},
            {"T / Shift+T", "production test mode A / selection window"}, {"1-4", "antenna (hold)"},
            {"5", "tongue (hold)"}, {"6", "tail (hold)"}, {"7", "test contact (hold)"},
            {"U", "upside down / upright"}, {"Arrows", "tilt (hold)"}, {"K", "shake (hold)"},
            {"N", "noise into the microphone (hold)"}, {"Z", "sleep mask on/off"},
            {"P", "cycle sleep-mask codes (personalities)"}, {"D", "BLE command DB (LCD debug menu)"},
            {"F1", "this list"}, {"Ctrl+Q", "quit"}};
        if (ImGui::BeginTable("##keys", 2, ImGuiTableFlags_RowBg)) {
          for (const auto& k : kKeys) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(k[0]);
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(k[1]);
          }
          ImGui::EndTable();
        }
        ImGui::TextDisabled("Sensor names come from the production-test selection (inferred).");
      }
      ImGui::End();
    }

    // Open ROM pack (ImGui has no file dialog: path box; drag and drop also works).
    if (open_pack_popup) {
      ImGui::OpenPopup("Open ROM pack");
      open_pack_popup = false;
    }
    ImGui::SetNextWindowSize(ImVec2(560, 0), ImGuiCond_Appearing);
    if (ImGui::BeginPopupModal("Open ROM pack", nullptr, ImGuiWindowFlags_NoSavedSettings)) {
      ImGui::TextWrapped("Path of a Furby ROM pack (.fcrom; make one with: furbyemu pack OUT.fcrom --nand ... "
                         "--spi-from-image ... --rom ...). The emulator reboots with it.");
      ImGui::SetNextItemWidth(-1);
      const bool enter = ImGui::InputText("##pack", pack_input, sizeof pack_input, ImGuiInputTextFlags_EnterReturnsTrue);
      if (ImGui::Button("Open", ImVec2(120, 0)) || enter) {
        load_pack(pack_input);
        ImGui::CloseCurrentPopup();
      }
      ImGui::SameLine();
      if (ImGui::Button("Cancel", ImVec2(120, 0)) || ImGui::IsKeyPressed(ImGuiKey_Escape)) ImGui::CloseCurrentPopup();
      ImGui::EndPopup();
    }

    // Static glitch: confirmation before sending.
    if (open_glitch_confirm) {
      ImGui::OpenPopup("Static glitch warning");
      open_glitch_confirm = false;
    }
    ImGui::SetNextWindowSize(ImVec2(520, 0), ImGuiCond_Appearing);
    if (ImGui::BeginPopupModal("Static glitch warning", nullptr, ImGuiWindowFlags_NoSavedSettings)) {
      ImGui::TextColored(ImVec4(1, 0.6f, 0.3f, 1), "%s will trigger the static glitch.", hex_bytes(pending_glitch).c_str());
      ImGui::Separator();
      ImGui::TextWrapped(
          "Input 33 (names) has %s; specific %u is past them. The firmware does not range-check this input: it plays "
          "the wrong sound clip and then loops on a junk sequence pointer, so the Furby behaves unexpectedly until it "
          "is rebooted: garbled audio, no further actions, and for some values (129, 157 seen) static on the eyes. "
          "On a real Furby, bluefluff reports 131 as a hard crash and fans report bricked toys; in the emulator it is "
          "harmless and R reboots.",
          "129 entries (0-128)", pending_glitch.size() >= 6 ? unsigned(pending_glitch[5]) : 0u);
      ImGui::Spacing();
      bool dont = !set.warn_glitch;
      ImGui::Checkbox("Don't warn again (Settings -> Debug)", &dont);
      set.warn_glitch = !dont;
      if (ImGui::Button("Send anyway", ImVec2(140, 0))) {
        send_ble(pending_glitch, false);
        pending_glitch.clear();
        ImGui::CloseCurrentPopup();
      }
      ImGui::SameLine();
      if (ImGui::Button("Cancel", ImVec2(140, 0)) || ImGui::IsKeyPressed(ImGuiKey_Escape)) {
        pending_glitch.clear();
        ImGui::CloseCurrentPopup();
      }
      ImGui::EndPopup();
    }
    // Static glitch: outcome notice.
    if (show_glitch_notice) {
      const ImGuiViewport* vp = ImGui::GetMainViewport();
      ImGui::SetNextWindowPos(ImVec2(vp->Pos.x + vp->Size.x * 0.5f, vp->Pos.y + vp->Size.y * 0.5f), ImGuiCond_Appearing,
                              ImVec2(0.5f, 0.5f));
      ImGui::SetNextWindowSize(ImVec2(440, 0), ImGuiCond_Appearing);
      if (ImGui::Begin("Static glitch detected", &show_glitch_notice,
                       ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoCollapse)) {
        ImGui::TextWrapped("At %.2f s the sequence player's pointer became %08X, outside memory. The firmware is now "
                           "stuck in the glitch loop (no SequenceEnded; new actions are ignored). Reboot to recover.",
                           glitch_at, glitch_ptr);
        if (ImGui::Button("Reboot now", ImVec2(140, 0))) {
          show_glitch_notice = false;
          reboot(true);
        }
        ImGui::SameLine();
        if (ImGui::Button("Keep running", ImVec2(140, 0))) show_glitch_notice = false;
      }
      ImGui::End();
    }

    ImGui::Render();

    // Screen area: below the menu bar, above the status bar, aspect kept.
    int ww, wh;
    SDL_GetRendererOutputSize(ren, &ww, &wh);
    SDL_SetRenderDrawColor(ren, 16, 16, 22, 255);
    SDL_RenderClear(ren);
    const float sx = io.DisplayFramebufferScale.x, sy = io.DisplayFramebufferScale.y;
    const int top = int(menu_h * sy), bottom = int(status_h * sy);
    const int aw = ww, ah = std::max(1, wh - top - bottom);
    const double ar = double(img_w) / double(img_h);
    int dw = aw, dh = int(aw / ar);
    if (dh > ah) {
      dh = ah;
      dw = int(ah * ar);
    }
    const SDL_Rect dst{(aw - dw) / 2, top + (ah - dh) / 2, dw, dh};
    SDL_RenderCopy(ren, tex, nullptr, &dst);
    if (!set.full_view && (m.eye_commits[0] + m.eye_commits[1]) == 0 && !m.powered_off()) {
      const double frac = std::min(1.0, m.seconds() / 3.0);  // boot progress until the first frame
      const SDL_Rect frame{dst.x + dw / 8, dst.y + dh / 2 - 6, dw * 3 / 4, 12};
      const SDL_Rect bar{frame.x + 2, frame.y + 2, int((frame.w - 4) * frac), 8};
      SDL_SetRenderDrawColor(ren, 90, 90, 110, 255);
      SDL_RenderDrawRect(ren, &frame);
      SDL_SetRenderDrawColor(ren, 120, 160, 255, 255);
      SDL_RenderFillRect(ren, &bar);
    }
    (void)sx;
    ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), ren);
    if (quit_after > 0 && m.seconds() >= quit_after) running = false;
    if (!running && !gui_shot.empty()) {  // read back the finished frame before presenting
      std::vector<uint32_t> win_px(size_t(ww) * size_t(wh));
      if (SDL_RenderReadPixels(ren, nullptr, SDL_PIXELFORMAT_ARGB8888, win_px.data(), ww * 4) == 0)
        std::printf("%s -> %s\n",
                    GplSpriteRenderer::write_ppm(gui_shot, win_px, unsigned(ww), unsigned(wh)) ? "window saved"
                                                                                              : "could not save window",
                    gui_shot.c_str());
    }
    SDL_RenderPresent(ren);

    if (shot_every > 0 && m.seconds() >= next_shot) {
      char nm[512];
      std::snprintf(nm, sizeof nm, "%s_%07.2fs.ppm", shot_prefix.c_str(), m.seconds());
      GplSpriteRenderer::write_ppm(nm, img, img_w, img_h);
      next_shot += shot_every;
    }
    if (quit_after > 0 && m.seconds() >= quit_after) running = false;
    if (set.realtime && !paused && m.seconds() >= wall_emulated) SDL_Delay(1);
  }

  const double wall = std::chrono::duration<double>(clock::now() - t0).count();
  std::printf("emulated %.2f s in %.2f s wall (%.0f%% of real time); %llu renders, %.1f ms each\n", m.seconds(), wall,
              100.0 * m.seconds() / wall, (unsigned long long)renders, renders ? 1000.0 * render_s / double(renders) : 0.0);
  if (rs_ratio_n)
    std::printf("sound: average resampling ratio %.3f, %llu chunks dropped after stalls\n", rs_ratio_sum / double(rs_ratio_n),
                (unsigned long long)rs_dropped);
  if (!shot.empty() && !img.empty())
    std::printf("%s -> %s\n", GplSpriteRenderer::write_ppm(shot, img, img_w, img_h) ? "view saved" : "could not save view",
                shot.c_str());
  if (!settings_file.empty()) save_settings(settings_file, set);
  ImGui_ImplSDLRenderer2_Shutdown();
  ImGui_ImplSDL2_Shutdown();
  ImGui::DestroyContext();
  if (out_dev) SDL_CloseAudioDevice(out_dev);
  if (in_dev) SDL_CloseAudioDevice(in_dev);
  if (tex) SDL_DestroyTexture(tex);
  SDL_DestroyRenderer(ren);
  SDL_DestroyWindow(win);
  SDL_Quit();
  return 0;
}
