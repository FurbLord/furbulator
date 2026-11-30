// Building and changing Furby Connect DLC files (the "injection" bluefluff does by hand with byte
// offsets, util/inject_binary.py), on the container layout of dlc.h:
//   0x000 "FURBY" UTF-16LE, zero padded to 0x20; 0x020 u32 magic; 0x024 u32 (0 in every sample);
//   0x028 16 x 38-byte entries {name[26] UTF-16LE, u32 id, u32 size, u32 pad}; 0x288 section data in
//   table order. read() + write() give back every sample DLC byte for byte (tests).
// Edits:
//   - a whole section from a file (any size: the table follows);
//   - a sound clip of the .AMF section from 16 kHz PCM (amf_audio.h). Clips keep their length
//     (shorter audio is padded with silence, longer is cut): their offsets are also listed in the AMF's
//     second index (table entry 0), whose layout isn't decoded, so clips can't move;
//   - a 64x64 cel of the .CEL section from ARGB pixels, matched to one of the .PAL palettes.
// A firmware DLC is the stock firmware update's layout (fu001680.dlc): magic 0xD0A6D55C and one
// section "DLCCode.bin" holding a GameCode.bin image (id 0x0009C77B as in the stock file: the
// GameCode address of the string "A:\DLCCode.bin"). What the Furby does with it is in
// docs: load copies it to A:\Downloads\DLCCode.bin, activate writes Flags.bin and resets the chip.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "furby/amf_audio.h"

namespace furby::dlcedit {

constexpr uint32_t kMagicContent = 0x12345678, kMagicFirmware = 0xD0A6D55C;
constexpr uint32_t kFirmwareId = 0x0009C77B;
constexpr uint32_t kMaxFirmwareBytes = 1u << 20;  // the SPI boot flash (GPR25L081B, 1 MiB)
// For a firmware DLC: the DLCCode.bin section, checked as make_firmware checks a GameCode (boot
// header, whole words, at most kMaxFirmwareBytes). False + *err otherwise.
bool check_firmware_payload(const struct File& f, uint32_t* payload_size, std::string* err);

struct Section {
  unsigned index = 0;  // table slot 0..15
  std::string name;    // up to 13 characters
  uint32_t id = 0, pad = 0;
  std::vector<uint8_t> data;
};

struct File {
  uint32_t magic = kMagicContent;
  uint32_t word24 = 0;  // 0x024, kept as read
  std::vector<Section> sections;  // table order
  bool firmware() const { return magic == kMagicFirmware; }
  Section* find(const std::string& name_or_ext);  // "DLC_0000.AMF", or an extension "AMF" / ".AMF"
};

bool read(const std::vector<uint8_t>& bytes, File* out, std::string* err);
std::vector<uint8_t> write(const File& f);
bool read_file(const std::string& path, File* out, std::string* err);
bool write_file(const std::string& path, const File& f, std::string* err);

// Firmware DLC holding a GameCode.bin image (must start with the "GPspispisp" SPI boot header).
bool make_firmware(const std::vector<uint8_t>& gamecode, File* out, std::string* err);

bool replace_section(File& f, const std::string& name_or_ext, std::vector<uint8_t> data, std::string* err);

std::vector<amf::Clip> clips(const File& f);  // clips of the .AMF section (empty if none)
// note: what happened to the audio (padded / cut).
bool replace_clip(File& f, int clip, const std::vector<int16_t>& pcm16k, std::string* note, std::string* err);

unsigned cel_count(const File& f);
unsigned palette_count(const File& f);
// argb: 64x64 pixels; colours go to the nearest entry of palette `pal` (alpha < 128 = transparent).
bool replace_cel(File& f, int cel, const std::vector<uint32_t>& argb, int pal, std::string* err);

// Adler-32 of the whole file: what the Furby reports for a slot (73 reply, furby-web-bluetooth).
uint32_t adler32(const std::vector<uint8_t>& bytes);
// The 12-character name an upload announces (50 command): stem upper-cased and cut to 8, ".DLC",
// padded at the front with '_' to 12 as furby-web-bluetooth does.
std::string upload_name(const std::string& path);

// One edit as text, for the command line and the GUI list:
//   clip N=FILE.wav    cel N=FILE.png[@PALETTE]    section NAME=FILE    add NAME=FILE (new section)
//   firmware=GameCode.bin | firmware=PACK.fcrom (the pack's built GameCode, e.g. from the ROM Creator)
// Applies it; `log` gets one line about what was done.
bool apply_edit(File& f, const std::string& edit, std::string* log, std::string* err);

}  // namespace furby::dlcedit
