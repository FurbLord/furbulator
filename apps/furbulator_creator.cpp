// furbulator ROM Creator: a dedicated app for modding Furby Connect ROM packs (.fcrom).
//
//   furbulator-creator [PACK.fcrom]
//
// The editor (rom_editor_ui.h) changes eye art, palettes, firmware code and NAND files. "Test ROM"
// boots the edited ROM in a built-in test emulator for a set length of time (Test length, 30 s - 10
// min, default 2 min); when the time is up the session ends on its own and you are back to editing.
// Restarting is a deliberate click. Nothing is written to your packs until you "Save as".
#include <SDL.h>

#include <chrono>
#include <cstdio>
#include <fstream>
#include <memory>
#include <string>
#include <vector>

#include "furby/machine.h"
#include "furby/rom_editor.h"
#include "imgui.h"
#include "ui_theme.h"
#include "imgui_impl_sdl2.h"
#include "imgui_impl_sdlrenderer2.h"
#include "rom_editor_ui.h"

using namespace furby;

namespace {

constexpr unsigned kEye = 128;

std::string pref_dir() {
  std::string p;
  if (char* d = SDL_GetPrefPath("furbulator", "creator")) {
    p = d;
    SDL_free(d);
  }
  return p;
}

bool exists(const std::string& p) { return std::ifstream(p).good(); }

// A test session: the edited ROM in its own emulator, ended by the time limit.
struct TestSession {
  std::unique_ptr<FurbyMachine> m;
  std::string pack;
  double limit_s = 120, started = 0, wall_emulated = 0;
  bool trapped = false;
  std::string ended_msg;
};

struct Sensor {
  const char* name;
  const char* key_name;
  SDL_Keycode key;
  int kind;  // 0 = IOA pin (active low), 1 = touch pad bit
  uint16_t mask;
};
const Sensor kSensors[] = {
    {"Antenna 1", "1", SDLK_1, 0, 0x0100}, {"Antenna 2", "2", SDLK_2, 0, 0x0200}, {"Antenna 3", "3", SDLK_3, 0, 0x0400},
    {"Antenna 4", "4", SDLK_4, 0, 0x0800}, {"Tongue", "5", SDLK_5, 0, 0x1000},    {"Tail", "6", SDLK_6, 0, 0x2000},
    {"Head", "8", SDLK_8, 1, Daughterboard::Head}, {"Tummy", "9", SDLK_9, 1, Daughterboard::Tummy},
    {"Left side", "0", SDLK_0, 1, Daughterboard::Left}, {"Right side", "-", SDLK_MINUS, 1, Daughterboard::Right},
};
constexpr int kNumSensors = int(sizeof kSensors / sizeof kSensors[0]);

}  // namespace

int main(int argc, char** argv) {
  std::string arg_pack;
  for (int i = 1; i < argc; ++i) {
    const std::string a = argv[i];
    if (a == "-h" || a == "--help") {
      std::printf("furbulator ROM Creator - mod Furby Connect ROM packs\n  furbulator-creator [PACK.fcrom]\n"
                  "  --dlc                          the DLC Creator: firmware DLCs are the output\n"
                  "  --export-dlc OUT.dlc [--tag NAME=TEXT] [--template FILE.c]\n"
                  "                                 build PACK's firmware (plus a C mod) into a firmware DLC and exit\n"
                  "  --test  --selftest  --tab N  --windows 5,6  --gui-shot PNG --quit-after S\n");
      return 0;
    }
    if (a == "--gui-shot" && i + 1 < argc) continue;  // handled below
    if (a.size() > 6 && a.compare(a.size() - 6, 6, ".fcrom") == 0) arg_pack = a;
  }
  std::string gui_shot;
  double quit_after = 0;
  int tab = -1;
  std::string windows_arg;
  uint32_t fw_goto_arg = 0;
  bool test_at_start = false;
  for (int i = 1; i + 1 < argc; ++i) {  // testing aids (headless screenshots)
    const std::string a = argv[i];
    if (a == "--gui-shot") gui_shot = argv[i + 1];
    if (a == "--quit-after") quit_after = std::atof(argv[i + 1]);
    if (a == "--tab") tab = std::atoi(argv[i + 1]);
    if (a == "--windows") windows_arg = argv[i + 1];  // e.g. 5,6 (see RomEditorUi::Win)
    if (a == "--fw-goto") fw_goto_arg = uint32_t(std::strtoul(argv[i + 1], nullptr, 16));
  }
  for (int i = 1; i < argc; ++i)
    if (std::string(argv[i]) == "--test") test_at_start = true;
  bool dlc_mode = false;
  std::string export_dlc, export_tag, export_template;
  for (int i = 1; i < argc; ++i) {
    const std::string a = argv[i];
    if (a == "--dlc") dlc_mode = true;
    if (a == "--export-dlc" && i + 1 < argc) export_dlc = argv[i + 1];
    if (a == "--tag" && i + 1 < argc) export_tag = argv[i + 1];
    if (a == "--template" && i + 1 < argc) export_template = argv[i + 1];
  }
  if (!export_dlc.empty()) {  // headless: PACK's firmware -> firmware DLC
    if (arg_pack.empty()) return std::fprintf(stderr, "--export-dlc: give the ROM pack (.fcrom) too\n"), 1;
    furby::RomImage rom;
    std::string err;
    if (!rom.load(arg_pack, &err)) return std::fprintf(stderr, "%s: %s\n", arg_pack.c_str(), err.c_str()), 1;
    if (!export_template.empty()) {
      std::ifstream tf(export_template, std::ios::binary);
      const std::string src((std::istreambuf_iterator<char>(tf)), {});
      if (src.empty()) return std::fprintf(stderr, "can't read %s\n", export_template.c_str()), 1;
      std::vector<std::string> errs, notes;
      if (!apply_c_mod(rom, src, &errs, &notes)) {
        for (const auto& e : errs) std::fprintf(stderr, "%s: %s\n", export_template.c_str(), e.c_str());
        return 1;
      }
      for (const auto& n : notes) std::printf("  %s\n", n.c_str());
    }
    const size_t eq = export_tag.find('=');
    const std::string tag_name = export_tag.substr(0, eq), tag_text = eq == std::string::npos ? "" : export_tag.substr(eq + 1);
    FirmwareDlcReport rep;
    if (!export_firmware_dlc(rom, export_dlc, tag_name, tag_text, &rep, &err))
      return std::fprintf(stderr, "not exported: %s\n", err.c_str()), 1;
    std::printf("wrote %s: firmware DLC, %zu bytes (firmware %zu), Adler-32 %08X, upload name %s\n%s", export_dlc.c_str(),
                rep.bytes, rep.firmware_bytes, rep.adler, rep.upload.c_str(), rep.notes.c_str());
    return 0;
  }

  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0 && SDL_Init(SDL_INIT_VIDEO) != 0) {
    std::fprintf(stderr, "SDL: %s\n", SDL_GetError());
    return 1;
  }
  const bool have_audio = SDL_WasInit(SDL_INIT_AUDIO);
  SDL_Window* win = SDL_CreateWindow(dlc_mode ? "furbulator DLC Creator" : "furbulator ROM Creator", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1280, 820,
                                     SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
  SDL_Renderer* ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_PRESENTVSYNC);
  if (!win || !ren) {
    std::fprintf(stderr, "SDL window: %s\n", SDL_GetError());
    return 1;
  }
  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  const std::string pref = pref_dir();
  const std::string ini = pref + "imgui.ini";
  ImGui::GetIO().IniFilename = (pref.empty() || !gui_shot.empty()) ? nullptr : ini.c_str();  // screenshots: default layout
  furby::ui::setup(ImGui::GetIO());  // the furbulator theme (ui_theme.h); windows are opaque
  ImGui_ImplSDL2_InitForSDLRenderer(win, ren);
  ImGui_ImplSDLRenderer2_Init(ren);

  // settings: test length
  double test_len = 120;
  {
    std::ifstream f(pref + "creator.ini");
    for (std::string l; std::getline(f, l);)
      if (l.rfind("test_length=", 0) == 0) test_len = std::atof(l.c_str() + 12);
    test_len = std::min(600.0, std::max(30.0, test_len));
  }
  auto save_settings = [&] {
    if (pref.empty()) return;
    std::ofstream f(pref + "creator.ini");
    f << "test_length=" << int(test_len) << "\n";
  };

  // default pack: argument, else the bundled ROM next to the program or in roms/
  std::string default_pack = arg_pack;
  if (default_pack.empty()) {
    std::string base;
    if (char* b = SDL_GetBasePath()) {
      base = b;
      SDL_free(b);
    }
    for (const std::string& c : {base + "roms/furby-connect.fcrom", base + "furby-connect.fcrom",
                                 std::string("roms/furby-connect.fcrom"), std::string("furby-connect.fcrom")})
      if (exists(c)) {
        default_pack = c;
        break;
      }
  }

  RomEditorUi editor;
  RomEditorHost host;
  host.ren = ren;
  host.pref = pref;
  host.default_pack = default_pack;
  TestSession test;
  std::string status;
  SDL_AudioDeviceID out_dev = 0;
  int out_rate = 0;
  bool sound = true;
  bool sensor_key[kNumSensors] = {}, sensor_btn[kNumSensors] = {};
  SDL_Texture* eyes_tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, 2 * kEye + 8, kEye);
  using clock = std::chrono::steady_clock;
  const auto t_start = clock::now();
  auto now_s = [&] { return std::chrono::duration<double>(clock::now() - t_start).count(); };

  auto end_test = [&](const std::string& why) {
    if (!test.m) return;
    test.m.reset();
    host.m = nullptr;
    if (out_dev) {
      SDL_CloseAudioDevice(out_dev);
      out_dev = 0;
      out_rate = 0;
    }
    test.ended_msg = why;
  };
  auto boot = [&](FurbyMachine& m) {
    if (m.soc.internal_rom_mapped()) {
      m.boot_real();  // real boot through the internal ROM, as furbulator does
      return true;
    }
    return m.boot().outcome == BootRomHle::Outcome::Booted;
  };
  auto start_test = [&](RomImage& rom) {
    end_test("");
    std::string err;
    test.pack = pref + "creator-test.fcrom";
    const bool was_dirty = rom.dirty;
    const std::string was_path = rom.path;
    if (!rom.save(test.pack, 0, &err)) {
      test.ended_msg = "cannot write the test ROM: " + err;
      return;
    }
    rom.dirty = was_dirty;  // a test is not a save
    rom.path = was_path;
    MachineConfig cfg;
    cfg.pack_path = test.pack;
    test.m = std::make_unique<FurbyMachine>(cfg);
    if (!test.m->setup(&err) || !boot(*test.m)) {
      test.m.reset();
      test.ended_msg = "the test ROM did not boot: " + err;
      return;
    }
    test.m->dac.capture = true;
    test.limit_s = test_len;
    test.started = now_s();
    test.wall_emulated = 0;
    test.trapped = false;
    test.ended_msg.clear();
    host.debug.paused = false;  // (breakpoints stay)
    host.debug.step = 0;
    host.debug.run_to = 0;
    host.debug.reason.clear();
    host.m = test.m.get();
  };
  host.test = start_test;
  int test_len_i = int(test_len);
  host.test_len = &test_len_i;
  host.settings_changed = [&] {
    test_len = test_len_i;
    save_settings();
  };
  bool quit_requested = false;
  host.quit = [&] { quit_requested = true; };
  editor.select_windows = windows_arg;
  editor.fw_goto = fw_goto_arg;
  editor.dlc_mode = dlc_mode;
  if (!arg_pack.empty()) editor.open_pack(arg_pack, host);
  else if (!default_pack.empty()) editor.open_pack(default_pack, host);
  editor.select_tab = tab;
  if (test_at_start && editor.rom().loaded()) start_test(editor.rom());
  for (int i = 1; i < argc; ++i)
    if (std::string(argv[i]) == "--selftest") {
      const std::string r = editor.selftest();
      std::printf("eye editor self-test: %s\n", r.empty() ? "all passed" : ("FAILED: " + r).c_str());
      return r.empty() ? 0 : 1;
    }

  bool running = true;
  auto frame_prev = clock::now();
  std::vector<uint32_t> eyes(size_t(2 * kEye + 8) * kEye);
  while (running) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
      ImGui_ImplSDL2_ProcessEvent(&e);
      if (e.type == SDL_QUIT) running = false;
      if (e.type == SDL_DROPFILE) {
        const std::string f = e.drop.file;
        SDL_free(e.drop.file);
        if (f.size() > 6 && f.compare(f.size() - 6, 6, ".fcrom") == 0) {
          end_test("");
          editor.open_pack(f, host);
        }
      }
      if ((e.type == SDL_KEYDOWN || e.type == SDL_KEYUP) && !e.key.repeat && !ImGui::GetIO().WantTextInput)
        for (int i = 0; i < kNumSensors; ++i)
          if (e.key.keysym.sym == kSensors[i].key) sensor_key[i] = e.type == SDL_KEYDOWN;
    }
    const auto fnow = clock::now();
    const double dt = std::chrono::duration<double>(fnow - frame_prev).count();
    frame_prev = fnow;

    // ---- test emulator ----
    if (test.m) {
      FurbyMachine& m = *test.m;
      const double left = test.limit_s - (now_s() - test.started);
      if (left <= 0) {
        char b[96];
        std::snprintf(b, sizeof b, "Test over: the %d s test length is up. Back to editing.", int(test.limit_s));
        end_test(b);
      } else {
        bool any = false;
        uint8_t caps = 0;
        for (int i = 0; i < kNumSensors; ++i) {
          const bool on = sensor_key[i] || sensor_btn[i];
          any |= on;
          if (kSensors[i].kind == 0) {
            if (on) m.gpio.drive_input(0, kSensors[i].mask, 0);
            else m.gpio.release_input(0, kSensors[i].mask);
          } else if (on) {
            caps |= uint8_t(kSensors[i].mask);
          }
        }
        m.daughter.caps = caps;
        if (m.powered_off() && any) {  // wake: a fresh boot of the same ROM (the real wake source is unknown)
          MachineConfig cfg;
          cfg.pack_path = test.pack;
          std::string err;
          test.m = std::make_unique<FurbyMachine>(cfg);
          if (test.m->setup(&err) && boot(*test.m)) {
            test.m->dac.capture = true;
            host.m = test.m.get();
            test.wall_emulated = 0;
          }
        } else if (!m.powered_off() && !test.trapped && host.debug.paused) {
          auto& D = host.debug;
          test.started += dt;  // the test-length clock stops while paused
          for (; D.step > 0; --D.step)
            if (!m.step()) { test.trapped = true; break; }
          D.step = 0;
          test.wall_emulated = m.seconds();
        } else if (!m.powered_off() && !test.trapped) {
          auto& D = host.debug;
          test.wall_emulated += std::min(dt, 0.1);
          const auto deadline = clock::now() + std::chrono::milliseconds(15);
          const bool stepping = !D.breakpoints.empty() || D.run_to;
          while (m.seconds() < test.wall_emulated && clock::now() < deadline) {
            if (stepping) {  // instruction by instruction while breakpoints are set
              bool hit = false;
              for (int i = 0; i < 4096 && !hit; ++i) {
                if (!m.step()) { test.trapped = !m.powered_off(); break; }
                const uint32_t pc = m.soc.cpu().pc22();
                if (pc == D.run_to || D.breakpoints.count(pc)) hit = true;
              }
              if (hit) {
                char b[64];
                std::snprintf(b, sizeof b, "%s at %06X", m.soc.cpu().pc22() == D.run_to ? "stopped" : "breakpoint", m.soc.cpu().pc22());
                D.reason = b;
                D.paused = true;
                D.run_to = 0;
                break;
              }
              if (test.trapped) break;
            } else if (m.run(4096) < 4096 && !m.powered_off()) {
              test.trapped = true;
              break;
            }
          }
          if (m.seconds() + 0.2 < test.wall_emulated) test.wall_emulated = m.seconds();  // slower than real time
          // sound: queue the DAC output (no rate correction; short tests)
          if (have_audio && sound) {
            const int rate = int(m.dac.service_hz() + 0.5);
            if (rate > 1000 && rate != out_rate) {
              if (out_dev) SDL_CloseAudioDevice(out_dev);
              SDL_AudioSpec want{}, have{};
              want.freq = rate;
              want.format = AUDIO_S16SYS;
              want.channels = 2;
              want.samples = 512;
              out_dev = SDL_OpenAudioDevice(nullptr, 0, &want, &have, 0);
              out_rate = rate;
              if (out_dev) SDL_PauseAudioDevice(out_dev, 0);
            }
            if (out_dev && !m.dac.out.empty() && SDL_GetQueuedAudioSize(out_dev) < Uint32(rate) * 4 / 3)
              SDL_QueueAudio(out_dev, m.dac.out.data(), Uint32(m.dac.out.size() * sizeof(int16_t)));
          }
          m.dac.out.clear();
        }
      }
    }

    ImGui_ImplSDLRenderer2_NewFrame();
    ImGui_ImplSDL2_NewFrame();
    ImGui::NewFrame();
    const ImGuiViewport* vp = ImGui::GetMainViewport();
    const float test_w = test.m ? 340.f : 0.f;
    ImGui::SetNextWindowPos(vp->WorkPos);
    ImGui::SetNextWindowSize(ImVec2(vp->WorkSize.x - test_w, vp->WorkSize.y));
    ImGui::Begin("##editor", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
                                          ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoBringToFrontOnFocus |
                                          ImGuiWindowFlags_MenuBar);
    if (test.m) {
      const double left = std::max(0.0, test.limit_s - (now_s() - test.started));
      char tb[64];
      std::snprintf(tb, sizeof tb, "testing: %d:%02d left", int(left) / 60, int(left) % 60);
      host.test_status = tb;
    } else {
      host.test_status = test.ended_msg;
    }
    editor.draw(host);
    ImGui::End();

    if (test.m) {
      FurbyMachine& m = *test.m;
      ImGui::SetNextWindowPos(ImVec2(vp->WorkPos.x + vp->WorkSize.x - test_w, vp->WorkPos.y));
      ImGui::SetNextWindowSize(ImVec2(test_w, vp->WorkSize.y));
      ImGui::Begin("Test emulator", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
      const double left = std::max(0.0, test.limit_s - (now_s() - test.started));
      ImGui::ProgressBar(float(left / test.limit_s), ImVec2(-1, 0));
      ImGui::Text("Test ends in %d:%02d", int(left) / 60, int(left) % 60);
      ImGui::SameLine(ImGui::GetWindowWidth() - 90);
      if (ImGui::Button("End test", ImVec2(80, 0))) end_test("Test ended. Back to editing.");
      if (test.m) {
        for (unsigned y = 0; y < kEye; ++y)
          for (unsigned x = 0; x < 2 * kEye + 8; ++x) {
            uint32_t c = 0xFF181820;
            if (x < kEye) c = 0xFF000000 | m.eye[0][y * kEye + x];
            else if (x >= kEye + 8) c = 0xFF000000 | m.eye[1][y * kEye + x - kEye - 8];
            if (m.powered_off()) c = 0xFF101014;
            eyes[size_t(y) * (2 * kEye + 8) + x] = c;
          }
        SDL_UpdateTexture(eyes_tex, nullptr, eyes.data(), int((2 * kEye + 8) * 4));
        ImGui::Image(reinterpret_cast<ImTextureID>(eyes_tex), ImVec2(float(2 * kEye + 8) * 1.2f, float(kEye) * 1.2f));
        ImGui::Text("t = %.1f s%s%s", m.seconds(), m.powered_off() ? "   (switched off: press a sensor)" : "",
                    test.trapped ? "   CPU stopped (unknown instruction)" : "");
        ImGui::Checkbox("Sound", &sound);
        ImGui::Separator();
        ImGui::TextDisabled("Hold to press (or keys 1-6, 8 9 0 -)");
        for (int i = 0; i < kNumSensors; ++i) {
          if (i % 2) ImGui::SameLine();
          char lbl[48];
          std::snprintf(lbl, sizeof lbl, "%s [%s]", kSensors[i].name, kSensors[i].key_name);
          ImGui::Button(lbl, ImVec2(150, 0));
          sensor_btn[i] = ImGui::IsItemActive();
        }
        const auto g = m.sg_guard();
        if (g.present) ImGui::TextDisabled("static glitch guard: %s", g.error == 2 ? "SG-02 halted" : g.error ? "SG-01 seen" : "ok");
      }
      ImGui::End();
    }

    ImGui::Render();
    SDL_SetRenderDrawColor(ren, 22, 24, 29, 255);  // ui::kBg
    SDL_RenderClear(ren);
    ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), ren);
    if (!gui_shot.empty() && quit_after > 0 && now_s() >= quit_after) {
      int w, h;
      SDL_GetRendererOutputSize(ren, &w, &h);
      std::vector<uint32_t> px(size_t(w) * h);
      SDL_RenderReadPixels(ren, nullptr, SDL_PIXELFORMAT_ARGB8888, px.data(), w * 4);
      std::string err;
      png::write(gui_shot, unsigned(w), unsigned(h), [&] {
        for (auto& c : px) c |= 0xFF000000;
        return px;
      }(), &err);
      running = false;
    }
    SDL_RenderPresent(ren);
    if (quit_after > 0 && gui_shot.empty() && now_s() >= quit_after) running = false;
    if (quit_requested) running = false;
  }
  end_test("");
  ImGui_ImplSDLRenderer2_Shutdown();
  ImGui_ImplSDL2_Shutdown();
  ImGui::DestroyContext();
  SDL_DestroyRenderer(ren);
  SDL_DestroyWindow(win);
  SDL_Quit();
  return 0;
}
