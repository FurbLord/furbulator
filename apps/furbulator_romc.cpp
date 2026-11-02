// furbulator-romc - the furbulator ROM compiler: builds a Furby ROM pack (.fcrom, rom_pack.h)
// from Furby Connect dumps, inspects packs and unpacks them again.
//
//   furbulator-romc NAND.BIN                      build NAND.fcrom next to the dump (drag and drop)
//   furbulator-romc build -o OUT.fcrom --nand NAND.BIN [--gamecode GameCode.bin | --spi spi.bin]
//                         [--rom rom.bin | --no-rom] [--name TEXT] [--level 0-9]
//   furbulator-romc info PACK.fcrom               list and verify the sections
//   furbulator-romc unpack PACK.fcrom DIR         write each section back to a file
//
// Anything not given is taken from the NAND dump itself: GameCode.bin from its FAT volume and the
// internal ROM from the save-slot memory dumps (rompack::extract_from_nand).
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

#include "furby/rom_pack.h"

using namespace furby;

namespace {

int usage() {
  std::fputs(
      "furbulator-romc - build Furby ROM packs (.fcrom) for furbulator\n"
      "\n"
      "  furbulator-romc NAND.BIN\n"
      "      build NAND.fcrom next to the dump; GameCode.bin and the internal ROM are taken from the dump\n"
      "  furbulator-romc build -o OUT.fcrom --nand NAND.BIN [--gamecode GameCode.bin | --spi spi.bin]\n"
      "                        [--rom rom.bin | --no-rom] [--name TEXT] [--level 0-9]\n"
      "  furbulator-romc info PACK.fcrom\n"
      "  furbulator-romc unpack PACK.fcrom DIR\n"
      "\n"
      "NAND.BIN: raw TC58BVG0S3 dump with spare area (138,412,032 bytes). spi.bin: 1 MiB SPI NOR dump.\n"
      "rom.bin: GPL162004A internal ROM 0x008000-0x017FFF (131,072 bytes).\n",
      stderr);
  return 2;
}

bool read_file(const std::string& path, std::vector<uint8_t>* out) {
  std::ifstream f(path, std::ios::binary);
  if (!f) return false;
  out->assign(std::istreambuf_iterator<char>(f), {});
  return true;
}

std::string basename_of(const std::string& p) { return p.substr(p.find_last_of("/\\") + 1); }

// Pause before exiting when started by drag and drop on Windows (the console would close at once).
void maybe_pause(bool dropped) {
#ifdef _WIN32
  if (dropped) {
    std::printf("\nPress Enter to close.");
    std::getchar();
  }
#else
  (void)dropped;
#endif
}

int build(const std::string& out, const std::string& nand_path, const std::string& gamecode_path,
          const std::string& spi_path, const std::string& rom_path, bool no_rom, std::string name, int level) {
  rompack::Pack p;
  std::string info = "format: Furby ROM pack v1\n";
  std::vector<uint8_t> nand, gamecode, spi, rom;
  if (!read_file(nand_path, &nand)) return std::fprintf(stderr, "cannot read %s\n", nand_path.c_str()), 1;
  std::printf("NAND: %s (%zu bytes)\n", nand_path.c_str(), nand.size());
  if (!gamecode_path.empty() && !read_file(gamecode_path, &gamecode))
    return std::fprintf(stderr, "cannot read %s\n", gamecode_path.c_str()), 1;
  if (!spi_path.empty() && !read_file(spi_path, &spi)) return std::fprintf(stderr, "cannot read %s\n", spi_path.c_str()), 1;
  if (!rom_path.empty() && !read_file(rom_path, &rom)) return std::fprintf(stderr, "cannot read %s\n", rom_path.c_str()), 1;
  const bool need_gamecode = gamecode_path.empty() && spi_path.empty();
  const bool need_rom = rom_path.empty() && !no_rom;
  std::string report, err;
  if (need_gamecode || need_rom) {
    std::printf("reading the NAND filesystem...\n");
    if (!rompack::extract_from_nand(nand, need_gamecode ? &gamecode : nullptr, need_rom ? &rom : nullptr, &report, &err))
      return std::fprintf(stderr, "%s\n", err.c_str()), 1;
    std::printf("%s", report.c_str());
  }
  if (name.empty()) name = "Furby Connect (" + basename_of(nand_path) + ")";
  info += "name: " + name + "\n";
  const std::time_t now = std::time(nullptr);
  char when[32];
  std::strftime(when, sizeof when, "%Y-%m-%d %H:%M:%S UTC", std::gmtime(&now));
  info += std::string("created: ") + when + "\ntool: furbulator-romc\n";
  auto src = [&](const char* what, const std::string& from, const std::vector<uint8_t>& d) {
    char line[700];
    std::snprintf(line, sizeof line, "source.%s: %s (%zu bytes, crc32 %08X)\n", what, from.c_str(), d.size(),
                  rompack::crc32(d.data(), d.size()));
    info += line;
  };
  src("nand", basename_of(nand_path), nand);
  p.set(rompack::Section::Nand, nand);
  if (!spi.empty()) {
    src("spi_dump", basename_of(spi_path), spi);
    p.set(rompack::Section::SpiDump, spi);
  } else {
    src("spi_image", gamecode_path.empty() ? "GameCode.bin from the NAND" : basename_of(gamecode_path), gamecode);
    p.set(rompack::Section::SpiImage, gamecode);
  }
  if (!rom.empty()) {
    src("internal_rom", rom_path.empty() ? "save slots in the NAND" : basename_of(rom_path), rom);
    p.set(rompack::Section::InternalRom, rom);
  }
  p.set(rompack::Section::Info, std::vector<uint8_t>(info.begin(), info.end()));
  std::stable_sort(p.sections.begin(), p.sections.end(), [](const auto& a, const auto& b) { return a.type < b.type; });
  std::printf("compressing...\n");
  if (!rompack::write(out, p, level, &err)) return std::fprintf(stderr, "%s\n", err.c_str()), 1;
  std::vector<rompack::SectionInfo> t;
  uint16_t ver;
  if (!rompack::read_table(out, &t, &ver, &err)) return std::fprintf(stderr, "%s\n", err.c_str()), 1;
  uint64_t total = 0, stored = 0;
  for (const auto& s : t) {
    total += s.size;
    stored += s.stored;
  }
  std::printf("wrote %s: %zu sections, %llu bytes stored in %llu%s\n", out.c_str(), t.size(),
              (unsigned long long)total, (unsigned long long)stored,
              rom.empty() ? " (no internal ROM: furbulator will use its built-in boot, without speech)" : "");
  return 0;
}

int info(const std::string& path) {
  std::vector<rompack::SectionInfo> t;
  uint16_t ver = 0;
  std::string err;
  if (!rompack::read_table(path, &t, &ver, &err)) return std::fprintf(stderr, "%s\n", err.c_str()), 1;
  std::printf("%s: Furby ROM pack, format version %u, %zu sections\n", path.c_str(), ver, t.size());
  std::printf("  %-26s %12s %12s  %-8s %s\n", "section", "size", "stored", "crc32", "flags");
  for (const auto& s : t)
    std::printf("  %-26s %12llu %12llu  %08X %s\n", rompack::section_name(s.type), (unsigned long long)s.size,
                (unsigned long long)s.stored, s.crc, (s.flags & 1) ? "zlib" : "-");
  rompack::Pack p;
  if (!rompack::read(path, &p, &err)) return std::fprintf(stderr, "verify: %s\n", err.c_str()), 1;
  std::printf("verify: every section decompresses and matches its CRC-32; bootable\n");
  const std::string i = p.info();
  if (!i.empty()) {
    std::printf("info:\n");
    size_t a = 0;
    while (a < i.size()) {
      const size_t b = i.find('\n', a);
      std::printf("  %s\n", i.substr(a, b == std::string::npos ? std::string::npos : b - a).c_str());
      if (b == std::string::npos) break;
      a = b + 1;
    }
  }
  return 0;
}

int unpack(const std::string& path, const std::string& dir) {
  rompack::Pack p;
  std::string err;
  if (!rompack::read(path, &p, &err)) return std::fprintf(stderr, "%s\n", err.c_str()), 1;
  for (const auto& s : p.sections) {
    std::string name;
    switch (rompack::Section(s.type)) {
      case rompack::Section::Info: name = "info.txt"; break;
      case rompack::Section::Nand: name = "NANDmainFLASH.BIN"; break;
      case rompack::Section::SpiDump: name = "spi.bin"; break;
      case rompack::Section::SpiImage: name = "GameCode.bin"; break;
      case rompack::Section::InternalRom: name = "gpl162004a_rom_008000-017FFF.bin"; break;
      default: name = "section_" + std::to_string(s.type) + ".bin"; break;
    }
    const std::string out = dir + "/" + name;
    std::ofstream f(out, std::ios::binary);
    f.write(reinterpret_cast<const char*>(s.data.data()), std::streamsize(s.data.size()));
    if (!f.good()) return std::fprintf(stderr, "cannot write %s\n", out.c_str()), 1;
    std::printf("%s (%zu bytes)\n", out.c_str(), s.data.size());
  }
  return 0;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc < 2) return usage();
  const std::string cmd = argv[1];
  if (cmd == "info" && argc == 3) return info(argv[2]);
  if (cmd == "unpack" && argc == 4) return unpack(argv[2], argv[3]);
  if (cmd == "build") {
    std::string out, nand, gamecode, spi, rom, name;
    bool no_rom = false;
    int level = 6;
    for (int i = 2; i < argc; ++i) {
      const std::string a = argv[i];
      auto next = [&]() -> std::string { return i + 1 < argc ? argv[++i] : ""; };
      if (a == "-o") out = next();
      else if (a == "--nand") nand = next();
      else if (a == "--gamecode") gamecode = next();
      else if (a == "--spi") spi = next();
      else if (a == "--rom") rom = next();
      else if (a == "--no-rom") no_rom = true;
      else if (a == "--name") name = next();
      else if (a == "--level") level = std::max(0, std::min(9, std::atoi(next().c_str())));
      else return usage();
    }
    if (out.empty() || nand.empty() || (!gamecode.empty() && !spi.empty())) return usage();
    return build(out, nand, gamecode, spi, rom, no_rom, name, level);
  }
  if (argc == 2 && cmd[0] != '-') {  // a NAND dump dropped on the program
    std::string out = cmd;
    const auto dot = out.find_last_of('.');
    const auto slash = out.find_last_of("/\\");
    if (dot != std::string::npos && (slash == std::string::npos || dot > slash)) out.resize(dot);
    out += ".fcrom";
    const int r = build(out, cmd, "", "", "", false, "", 6);
    maybe_pause(true);
    return r;
  }
  return usage();
}
