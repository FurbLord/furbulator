// ui_theme.h - the furbulator look: one palette, fonts and a few small widgets, shared by the emulator
// window (furbulator.cpp) and the ROM Creator (furbulator_creator.cpp). Header-only; needs Dear ImGui.
//
// Fonts: a system sans-serif for the interface and a monospace face for hex, logs and registers,
// found at the usual places on Linux, Windows and macOS. Without them ImGui's built-in font is used,
// so nothing here is required for the programs to run.
#pragma once

#include <algorithm>
#include <cstdarg>
#include <cstdio>

#include "imgui.h"

namespace furby::ui {

// ---- palette (dark graphite, one blue accent) ----
inline const ImVec4 kBg = ImVec4(0.086f, 0.094f, 0.114f, 1.0f);       // window background, around the eyes
inline const ImVec4 kPanel = ImVec4(0.118f, 0.129f, 0.157f, 1.0f);    // tool windows, bars
inline const ImVec4 kFrame = ImVec4(0.161f, 0.176f, 0.212f, 1.0f);    // input fields, buttons
inline const ImVec4 kFrameHi = ImVec4(0.212f, 0.231f, 0.278f, 1.0f);  // hovered
inline const ImVec4 kBorder = ImVec4(0.204f, 0.220f, 0.259f, 1.0f);
inline const ImVec4 kText = ImVec4(0.902f, 0.910f, 0.925f, 1.0f);
inline const ImVec4 kMuted = ImVec4(0.545f, 0.576f, 0.631f, 1.0f);
inline const ImVec4 kAccent = ImVec4(0.357f, 0.553f, 0.937f, 1.0f);
inline const ImVec4 kAccentHi = ImVec4(0.451f, 0.627f, 0.965f, 1.0f);
inline const ImVec4 kOk = ImVec4(0.298f, 0.765f, 0.541f, 1.0f);
inline const ImVec4 kWarn = ImVec4(0.898f, 0.647f, 0.294f, 1.0f);
inline const ImVec4 kErr = ImVec4(0.898f, 0.376f, 0.302f, 1.0f);
inline const ImVec4 kInfo = ImVec4(0.416f, 0.663f, 1.0f, 1.0f);

inline ImVec4 alpha(ImVec4 c, float a) { return ImVec4(c.x, c.y, c.z, a); }
inline ImU32 u32(ImVec4 c) { return ImGui::ColorConvertFloat4ToU32(c); }

// ---- fonts ----
inline ImFont*& mono_font() {
  static ImFont* f = nullptr;
  return f;
}

inline bool file_exists(const char* p) {
  if (FILE* f = std::fopen(p, "rb")) {
    std::fclose(f);
    return true;
  }
  return false;
}

inline ImFont* add_first(ImGuiIO& io, const char* const* paths, float px) {
  for (const char* const* p = paths; *p; ++p)
    if (file_exists(*p))
      if (ImFont* f = io.Fonts->AddFontFromFileTTF(*p, px)) return f;
  return nullptr;
}

inline void load_fonts(ImGuiIO& io) {
  static const char* const kSans[] = {
      "/usr/share/fonts/truetype/noto/NotoSans-Regular.ttf", "/usr/share/fonts/noto/NotoSans-Regular.ttf",
      "/usr/share/fonts/google-noto/NotoSans-Regular.ttf", "/usr/share/fonts/truetype/ubuntu/Ubuntu-R.ttf",
      "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", "/usr/share/fonts/TTF/DejaVuSans.ttf",
      "/usr/share/fonts/dejavu/DejaVuSans.ttf", "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
      "C:/Windows/Fonts/segoeui.ttf", "/System/Library/Fonts/Supplemental/Arial.ttf", "/Library/Fonts/Arial.ttf",
      nullptr};
  static const char* const kMono[] = {
      "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf", "/usr/share/fonts/TTF/DejaVuSansMono.ttf",
      "/usr/share/fonts/dejavu/DejaVuSansMono.ttf", "/usr/share/fonts/truetype/noto/NotoSansMono-Regular.ttf",
      "/usr/share/fonts/truetype/liberation/LiberationMono-Regular.ttf", "C:/Windows/Fonts/consola.ttf",
      "/System/Library/Fonts/Menlo.ttc", "/System/Library/Fonts/Monaco.ttf", nullptr};
  // The first font added is the default one.
  if (!add_first(io, kSans, 16.0f)) io.Fonts->AddFontDefault();
  mono_font() = add_first(io, kMono, 14.0f);
}

// Monospace text for a scope: { ui::Mono m; ImGui::Text(...); }
struct Mono {
  bool on;
  Mono() : on(mono_font() != nullptr) {
    if (on) ImGui::PushFont(mono_font());
  }
  ~Mono() {
    if (on) ImGui::PopFont();
  }
  Mono(const Mono&) = delete;
  Mono& operator=(const Mono&) = delete;
};

// ---- style ----
inline void apply_style() {
  ImGuiStyle& s = ImGui::GetStyle();
  ImGui::StyleColorsDark(&s);
  s.WindowPadding = ImVec2(12, 10);
  s.FramePadding = ImVec2(8, 5);
  s.CellPadding = ImVec2(6, 3);
  s.ItemSpacing = ImVec2(8, 6);
  s.ItemInnerSpacing = ImVec2(6, 4);
  s.IndentSpacing = 18;
  s.ScrollbarSize = 12;
  s.GrabMinSize = 10;
  s.WindowBorderSize = 1;
  s.ChildBorderSize = 1;
  s.PopupBorderSize = 1;
  s.FrameBorderSize = 0;
  s.TabBorderSize = 0;
  s.WindowRounding = 8;
  s.ChildRounding = 6;
  s.FrameRounding = 5;
  s.PopupRounding = 6;
  s.ScrollbarRounding = 6;
  s.GrabRounding = 4;
  s.TabRounding = 5;
  s.WindowTitleAlign = ImVec2(0.0f, 0.5f);
  s.WindowMenuButtonPosition = ImGuiDir_None;
  s.SeparatorTextBorderSize = 1;
  s.SeparatorTextPadding = ImVec2(0, 4);

  ImVec4* c = s.Colors;
  c[ImGuiCol_Text] = kText;
  c[ImGuiCol_TextDisabled] = kMuted;
  c[ImGuiCol_WindowBg] = kPanel;
  c[ImGuiCol_ChildBg] = alpha(kBg, 0.6f);
  c[ImGuiCol_PopupBg] = ImVec4(0.137f, 0.149f, 0.180f, 0.98f);
  c[ImGuiCol_Border] = kBorder;
  c[ImGuiCol_BorderShadow] = ImVec4(0, 0, 0, 0);
  c[ImGuiCol_FrameBg] = kFrame;
  c[ImGuiCol_FrameBgHovered] = kFrameHi;
  c[ImGuiCol_FrameBgActive] = ImVec4(0.247f, 0.267f, 0.318f, 1.0f);
  c[ImGuiCol_TitleBg] = kPanel;
  c[ImGuiCol_TitleBgActive] = ImVec4(0.149f, 0.165f, 0.200f, 1.0f);
  c[ImGuiCol_TitleBgCollapsed] = kPanel;
  c[ImGuiCol_MenuBarBg] = kPanel;
  c[ImGuiCol_ScrollbarBg] = ImVec4(0, 0, 0, 0);
  c[ImGuiCol_ScrollbarGrab] = kFrameHi;
  c[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.290f, 0.314f, 0.373f, 1.0f);
  c[ImGuiCol_ScrollbarGrabActive] = kAccent;
  c[ImGuiCol_CheckMark] = kAccentHi;
  c[ImGuiCol_SliderGrab] = kAccent;
  c[ImGuiCol_SliderGrabActive] = kAccentHi;
  c[ImGuiCol_Button] = kFrame;
  c[ImGuiCol_ButtonHovered] = kFrameHi;
  c[ImGuiCol_ButtonActive] = alpha(kAccent, 0.55f);
  c[ImGuiCol_Header] = alpha(kAccent, 0.22f);
  c[ImGuiCol_HeaderHovered] = alpha(kAccent, 0.32f);
  c[ImGuiCol_HeaderActive] = alpha(kAccent, 0.45f);
  c[ImGuiCol_Separator] = kBorder;
  c[ImGuiCol_SeparatorHovered] = kAccent;
  c[ImGuiCol_SeparatorActive] = kAccentHi;
  c[ImGuiCol_ResizeGrip] = ImVec4(0, 0, 0, 0);
  c[ImGuiCol_ResizeGripHovered] = alpha(kAccent, 0.5f);
  c[ImGuiCol_ResizeGripActive] = kAccent;
  c[ImGuiCol_Tab] = ImVec4(0, 0, 0, 0);
  c[ImGuiCol_TabHovered] = kFrameHi;
  c[ImGuiCol_TabSelected] = kFrame;
  c[ImGuiCol_TabSelectedOverline] = kAccent;
  c[ImGuiCol_TabDimmed] = ImVec4(0, 0, 0, 0);
  c[ImGuiCol_TabDimmedSelected] = kFrame;
  c[ImGuiCol_TabDimmedSelectedOverline] = kBorder;
  c[ImGuiCol_PlotHistogram] = kAccent;
  c[ImGuiCol_PlotHistogramHovered] = kAccentHi;
  c[ImGuiCol_TableHeaderBg] = kFrame;
  c[ImGuiCol_TableBorderStrong] = kBorder;
  c[ImGuiCol_TableBorderLight] = alpha(kBorder, 0.6f);
  c[ImGuiCol_TableRowBg] = ImVec4(0, 0, 0, 0);
  c[ImGuiCol_TableRowBgAlt] = ImVec4(1, 1, 1, 0.025f);
  c[ImGuiCol_TextSelectedBg] = alpha(kAccent, 0.35f);
  c[ImGuiCol_NavCursor] = kAccent;
  c[ImGuiCol_ModalWindowDimBg] = ImVec4(0, 0, 0, 0.55f);
}

// Theme + fonts: call once after ImGui::CreateContext().
inline void setup(ImGuiIO& io) {
  apply_style();
  load_fonts(io);
}

// ---- small widgets ----

// A button that shows an on/off state with the accent colour. Returns true when clicked.
inline bool toggle_button(const char* label, bool on, ImVec2 size = ImVec2(0, 0)) {
  if (on) {
    ImGui::PushStyleColor(ImGuiCol_Button, alpha(kAccent, 0.30f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, alpha(kAccent, 0.42f));
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.85f, 0.90f, 1.0f, 1.0f));
  }
  const bool r = ImGui::Button(label, size);
  if (on) ImGui::PopStyleColor(3);
  return r;
}

// A primary (filled accent) button.
inline bool primary_button(const char* label, ImVec2 size = ImVec2(0, 0)) {
  ImGui::PushStyleColor(ImGuiCol_Button, kAccent);
  ImGui::PushStyleColor(ImGuiCol_ButtonHovered, kAccentHi);
  ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.29f, 0.47f, 0.85f, 1.0f));
  ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1, 1, 1, 1));
  const bool r = ImGui::Button(label, size);
  ImGui::PopStyleColor(4);
  return r;
}

// A button for actions that damage something (corrupters): red instead of the accent.
inline bool danger_button(const char* label, ImVec2 size = ImVec2(0, 0)) {
  ImGui::PushStyleColor(ImGuiCol_Button, alpha(kErr, 0.55f));
  ImGui::PushStyleColor(ImGuiCol_ButtonHovered, alpha(kErr, 0.75f));
  ImGui::PushStyleColor(ImGuiCol_ButtonActive, kErr);
  ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1, 1, 1, 1));
  const bool r = ImGui::Button(label, size);
  ImGui::PopStyleColor(4);
  return r;
}

// A rounded label with a coloured dot, for states ("Running", "Paused").
inline void pill(const char* text, ImVec4 col) {
  ImDrawList* dl = ImGui::GetWindowDrawList();
  const ImVec2 ts = ImGui::CalcTextSize(text);
  const float h = ImGui::GetTextLineHeight() + 4, dot = 7, pad = 9;
  const ImVec2 p = ImGui::GetCursorScreenPos();
  const ImVec2 sz(pad + dot + 6 + ts.x + pad, h);
  dl->AddRectFilled(p, ImVec2(p.x + sz.x, p.y + sz.y), u32(alpha(col, 0.16f)), h * 0.5f);
  dl->AddCircleFilled(ImVec2(p.x + pad + dot * 0.5f, p.y + h * 0.5f), dot * 0.5f, u32(col));
  dl->AddText(ImVec2(p.x + pad + dot + 6, p.y + 2), u32(col), text);
  ImGui::Dummy(sz);
}

// A thin vertical divider between items on one line (status bar, toolbar).
inline void vdivider() {
  ImGui::SameLine();
  const ImVec2 p = ImGui::GetCursorScreenPos();
  const float h = ImGui::GetFrameHeight();
  const float y0 = p.y + h * 0.2f, y1 = p.y + h * 0.8f;
  ImGui::GetWindowDrawList()->AddLine(ImVec2(p.x, y0), ImVec2(p.x, y1), u32(kBorder));
  ImGui::Dummy(ImVec2(1, h));
  ImGui::SameLine();
}

// Muted, wrapped explanatory text.
inline void hint(const char* fmt, ...) {
  char b[1024];
  va_list ap;
  va_start(ap, fmt);
  std::vsnprintf(b, sizeof b, fmt, ap);
  va_end(ap);
  ImGui::PushStyleColor(ImGuiCol_Text, kMuted);
  ImGui::TextWrapped("%s", b);
  ImGui::PopStyleColor();
}

// "(?)" with a tooltip.
inline void help_marker(const char* text) {
  ImGui::SameLine();
  ImGui::TextDisabled("(?)");
  if (ImGui::BeginItemTooltip()) {
    ImGui::PushTextWrapPos(ImGui::GetFontSize() * 32.0f);
    ImGui::TextUnformatted(text);
    ImGui::PopTextWrapPos();
    ImGui::EndTooltip();
  }
}

// Two-column property table: if (ui::begin_props("##id")) { ui::prop("Name", "%d", v); ... ui::end_props(); }
inline bool begin_props(const char* id, float label_w = 170) {
  if (!ImGui::BeginTable(id, 2, ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingFixedFit)) return false;
  ImGui::TableSetupColumn("k", ImGuiTableColumnFlags_WidthFixed, label_w);
  ImGui::TableSetupColumn("v", ImGuiTableColumnFlags_WidthStretch);
  return true;
}
inline void prop_v(const ImVec4* col, const char* label, const char* fmt, va_list ap) {
  char b[512];
  std::vsnprintf(b, sizeof b, fmt, ap);
  ImGui::TableNextRow();
  ImGui::TableNextColumn();
  ImGui::TextDisabled("%s", label);
  ImGui::TableNextColumn();
  if (col) ImGui::TextColored(*col, "%s", b);
  else ImGui::TextUnformatted(b);
}
inline void prop(const char* label, const char* fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  prop_v(nullptr, label, fmt, ap);
  va_end(ap);
}
inline void prop_c(ImVec4 col, const char* label, const char* fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  prop_v(&col, label, fmt, ap);
  va_end(ap);
}
inline void end_props() { ImGui::EndTable(); }

// Position a tool window on first use, relative to the area below the bars.
inline void place_window(float x, float y, float w, float h, float top) {
  const ImGuiViewport* vp = ImGui::GetMainViewport();
  ImGui::SetNextWindowPos(ImVec2(vp->Pos.x + x, vp->Pos.y + top + y), ImGuiCond_FirstUseEver);
  ImGui::SetNextWindowSize(ImVec2(w, h), ImGuiCond_FirstUseEver);
}

// Call inside a tool window: pulls it back into the main window if a resize left it (partly) outside.
inline void keep_in_view(float top, float bottom) {
  if (ImGui::IsMouseDragging(ImGuiMouseButton_Left)) return;
  const ImGuiViewport* vp = ImGui::GetMainViewport();
  const ImVec2 p = ImGui::GetWindowPos();
  ImVec2 sz = ImGui::GetWindowSize();
  const float x0 = vp->Pos.x, y0 = vp->Pos.y + top, x1 = vp->Pos.x + vp->Size.x, y1 = vp->Pos.y + vp->Size.y - bottom;
  if (sz.x > x1 - x0 || sz.y > y1 - y0) {
    sz = ImVec2(std::min(sz.x, x1 - x0), std::min(sz.y, y1 - y0));
    ImGui::SetWindowSize(sz);
  }
  const ImVec2 q(std::max(x0, std::min(p.x, x1 - sz.x)), std::max(y0, std::min(p.y, y1 - sz.y)));
  if (q.x != p.x || q.y != p.y) ImGui::SetWindowPos(q);
}

}  // namespace furby::ui
