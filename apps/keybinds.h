// keybinds.h - furbulator's keyboard actions and their (rebindable) keys.
//
// Every key the emulator window reacts to is an Action with a default combo (key + Ctrl/Shift/Alt).
// Users rebind them in Settings -> Keys; changes are saved in settings.ini as "key.<id>=<combo>"
// (e.g. "key.reboot=Shift+F5", empty = unbound). Hold actions (sensors, tilt, shake, noise) stay
// active while the key is down; the others fire once per press. The Game group replaces the normal
// bindings while game controls are on (F2).
#pragma once

#include <SDL.h>

#include <map>
#include <string>
#include <vector>

namespace furby::keys {

enum Mod : unsigned { kCtrl = 1, kShift = 2, kAlt = 4 };

struct Combo {
  SDL_Keycode key = SDLK_UNKNOWN;
  unsigned mods = 0;
  bool bound() const { return key != SDLK_UNKNOWN; }
  bool operator==(const Combo& o) const { return key == o.key && mods == o.mods; }
};

enum class Act {
  // Emulation
  Pause, RealTime, Reboot, RebootFresh, TestA, TestSelect,
  // Furby (hold)
  Antenna1, Antenna2, Antenna3, Antenna4, Tongue, Tail, Contact,
  TouchHead, TouchTummy, TouchLeft, TouchRight,
  // Position and sound
  TiltLeft, TiltRight, TiltForward, TiltBack, UpsideDown, Shake, Noise,
  // Furby (press)
  SleepMask, CycleMask, LcdDebug,
  // Window
  ViewToggle, Screenshot, Mute, GameControls, OpenPack, Bluetooth, FunPanel, Settings, Help, Quit,
  // Game controls (replace the above while on)
  GameAntenna1, GameAntenna2, GameAntenna3, GameAntenna4, GameTongue, GameTail,
  Count
};

struct Info {
  const char* id;     // settings key
  const char* label;  // shown in Settings -> Keys and the shortcut list
  const char* group;
  bool hold;
  Combo def;
};

inline const Info& info(Act a) {
  static const Info k[] = {
      {"pause", "Pause / resume", "Emulation", false, {SDLK_SPACE, 0}},
      {"realtime", "Real-time speed limit", "Emulation", false, {SDLK_f, 0}},
      {"reboot", "Reboot (NAND kept)", "Emulation", false, {SDLK_r, 0}},
      {"reboot_fresh", "Reboot with fresh NAND", "Emulation", false, {SDLK_r, kShift}},
      {"test_a", "Production test mode A", "Emulation", false, {SDLK_t, 0}},
      {"test_select", "Production test selection", "Emulation", false, {SDLK_t, kShift}},
      {"antenna1", "Antenna 1", "Sensors (hold)", true, {SDLK_1, 0}},
      {"antenna2", "Antenna 2", "Sensors (hold)", true, {SDLK_2, 0}},
      {"antenna3", "Antenna 3", "Sensors (hold)", true, {SDLK_3, 0}},
      {"antenna4", "Antenna 4", "Sensors (hold)", true, {SDLK_4, 0}},
      {"tongue", "Tongue", "Sensors (hold)", true, {SDLK_5, 0}},
      {"tail", "Tail", "Sensors (hold)", true, {SDLK_6, 0}},
      {"contact", "Test contact", "Sensors (hold)", true, {SDLK_7, 0}},
      {"touch_head", "Touch head", "Sensors (hold)", true, {SDLK_8, 0}},
      {"touch_tummy", "Touch tummy", "Sensors (hold)", true, {SDLK_9, 0}},
      {"touch_left", "Touch left side", "Sensors (hold)", true, {SDLK_0, 0}},
      {"touch_right", "Touch right side", "Sensors (hold)", true, {SDLK_MINUS, 0}},
      {"tilt_left", "Tilt left", "Position", true, {SDLK_LEFT, 0}},
      {"tilt_right", "Tilt right", "Position", true, {SDLK_RIGHT, 0}},
      {"tilt_forward", "Tilt forward", "Position", true, {SDLK_UP, 0}},
      {"tilt_back", "Tilt back", "Position", true, {SDLK_DOWN, 0}},
      {"upside_down", "Upside down / upright", "Position", false, {SDLK_u, 0}},
      {"shake", "Shake", "Position", true, {SDLK_k, 0}},
      {"noise", "Noise into the microphone", "Position", true, {SDLK_n, 0}},
      {"sleep_mask", "Sleep mask on / off", "Furby", false, {SDLK_z, 0}},
      {"cycle_mask", "Cycle mask codes (personalities)", "Furby", false, {SDLK_p, 0}},
      {"lcd_debug", "LCD debug page (BLE DB)", "Furby", false, {SDLK_d, 0}},
      {"view", "Eyes / engine frame", "Window", false, {SDLK_TAB, 0}},
      {"screenshot", "Screenshot", "Window", false, {SDLK_s, 0}},
      {"mute", "Mute", "Window", false, {SDLK_m, 0}},
      {"game_controls", "Game controls on / off", "Window", false, {SDLK_F2, 0}},
      {"open_pack", "Open a ROM pack", "Window", false, {SDLK_o, kCtrl}},
      {"bluetooth", "Bluetooth window", "Window", false, {SDLK_b, kCtrl}},
      {"fun_panel", "Fun panel (controlled glitches)", "Window", false, {SDLK_F3, 0}},
      {"settings", "Settings", "Window", false, {SDLK_COMMA, kCtrl}},
      {"help", "Keyboard shortcuts", "Window", false, {SDLK_F1, 0}},
      {"quit", "Quit", "Window", false, {SDLK_q, kCtrl}},
      {"game_antenna1", "Antenna 1", "Game controls (hold)", true, {SDLK_UP, 0}},
      {"game_antenna2", "Antenna 2", "Game controls (hold)", true, {SDLK_DOWN, 0}},
      {"game_antenna3", "Antenna 3", "Game controls (hold)", true, {SDLK_LEFT, 0}},
      {"game_antenna4", "Antenna 4", "Game controls (hold)", true, {SDLK_RIGHT, 0}},
      {"game_tongue", "Tongue", "Game controls (hold)", true, {SDLK_z, 0}},
      {"game_tail", "Tail", "Game controls (hold)", true, {SDLK_x, 0}},
  };
  static_assert(sizeof k / sizeof k[0] == size_t(Act::Count), "one entry per action");
  return k[size_t(a)];
}

inline bool is_game(Act a) { return a >= Act::GameAntenna1; }

inline unsigned mods_of(Uint16 m) {
  unsigned r = 0;
  if (m & KMOD_CTRL) r |= kCtrl;
  if (m & KMOD_SHIFT) r |= kShift;
  if (m & KMOD_ALT) r |= kAlt;
  return r;
}

inline bool is_modifier(SDL_Keycode k) {
  return k == SDLK_LCTRL || k == SDLK_RCTRL || k == SDLK_LSHIFT || k == SDLK_RSHIFT || k == SDLK_LALT ||
         k == SDLK_RALT || k == SDLK_LGUI || k == SDLK_RGUI;
}

// "Ctrl+Shift+R", "" when unbound.
inline std::string to_string(const Combo& c) {
  if (!c.bound()) return "";
  std::string s;
  if (c.mods & kCtrl) s += "Ctrl+";
  if (c.mods & kShift) s += "Shift+";
  if (c.mods & kAlt) s += "Alt+";
  const char* n = SDL_GetKeyName(c.key);
  return s + (n && *n ? n : "?");
}

inline bool parse(const std::string& text, Combo* out) {
  Combo c;
  std::string rest = text;
  for (;;) {
    if (rest.rfind("Ctrl+", 0) == 0) c.mods |= kCtrl, rest.erase(0, 5);
    else if (rest.rfind("Shift+", 0) == 0) c.mods |= kShift, rest.erase(0, 6);
    else if (rest.rfind("Alt+", 0) == 0) c.mods |= kAlt, rest.erase(0, 4);
    else break;
  }
  if (rest.empty()) {  // unbound
    *out = Combo{};
    return true;
  }
  c.key = SDL_GetKeyFromName(rest.c_str());
  if (c.key == SDLK_UNKNOWN) return false;
  *out = c;
  return true;
}

class Bindings {
 public:
  Bindings() { reset(); }
  void reset() {
    for (size_t i = 0; i < size_t(Act::Count); ++i) b_[i] = info(Act(i)).def;
  }
  const Combo& get(Act a) const { return b_[size_t(a)]; }
  void set(Act a, Combo c) { b_[size_t(a)] = c; }
  bool is_default(Act a) const { return get(a) == info(a).def; }
  std::string label(Act a) const { return to_string(get(a)); }

  // The action a key press means. Hold actions match the key whatever the modifiers (so Shift held
  // while pressing a sensor still works); press actions need the exact modifiers. With game controls
  // on, the game group is looked at first and keys it uses don't fall through to the normal actions.
  bool find(SDL_Keycode k, unsigned mods, bool game, Act* out) const {
    if (game)
      for (size_t i = size_t(Act::GameAntenna1); i < size_t(Act::Count); ++i)
        if (b_[i].bound() && b_[i].key == k) return *out = Act(i), true;
    for (int pass = 0; pass < 2; ++pass)
      for (size_t i = 0; i < size_t(Act::GameAntenna1); ++i) {
        const Info& in = info(Act(i));
        if (!b_[i].bound() || b_[i].key != k) continue;
        if (pass == 0 ? b_[i].mods == mods : in.hold) return *out = Act(i), true;
      }
    return false;
  }

  // Other actions in the same context (normal or game) that use this combo.
  std::vector<Act> conflicts(Act a, const Combo& c) const {
    std::vector<Act> v;
    if (!c.bound()) return v;
    for (size_t i = 0; i < size_t(Act::Count); ++i)
      if (Act(i) != a && is_game(Act(i)) == is_game(a) && b_[i] == c) v.push_back(Act(i));
    return v;
  }

  // settings.ini lines: only the bindings that differ from the defaults.
  std::map<std::string, std::string> save() const {
    std::map<std::string, std::string> m;
    for (size_t i = 0; i < size_t(Act::Count); ++i)
      if (!is_default(Act(i))) m[std::string("key.") + info(Act(i)).id] = to_string(b_[i]);
    return m;
  }
  // Applies "key.<id>" entries; returns the ones that could not be read.
  std::vector<std::string> load(const std::map<std::string, std::string>& kv) {
    std::vector<std::string> bad;
    for (const auto& [k, v] : kv) {
      if (k.rfind("key.", 0) != 0) continue;
      bool found = false;
      for (size_t i = 0; i < size_t(Act::Count); ++i)
        if (k.compare(4, std::string::npos, info(Act(i)).id) == 0) {
          found = true;
          Combo c;
          if (parse(v, &c)) b_[i] = c;
          else bad.push_back(k + "=" + v);
        }
      if (!found) bad.push_back(k + "=" + v);
    }
    return bad;
  }

 private:
  Combo b_[size_t(Act::Count)];
};

}  // namespace furby::keys
