#include "furby/boot_rom_hle.h"

#include <cstdio>

namespace furby {

namespace {
constexpr uint16_t kTagNand[5] = {0x4750, 0x6E61, 0x6E64, 0x6E61, 0x6E64};  // "GPnandnand"
constexpr uint16_t kTagNor[5] = {0x4750, 0x6E6F, 0x726E, 0x6F72, 0x6E6F};   // "GPnornorno"
constexpr uint16_t kTagSpi[5] = {0x4750, 0x7370, 0x6973, 0x7069, 0x7370};   // "GPspispisp"
constexpr uint16_t kTagSdc[5] = {0x4750, 0x7364, 0x6373, 0x6463, 0x7364};   // "GPsdcsdcsd"

std::string hex(uint32_t v, int digits = 4) {
  char b[16];
  std::snprintf(b, sizeof b, "%0*X", digits, v);
  return b;
}

// NAND function type by ID [CR Table 2/3]: 0 = NAND0, 1 = NAND1, 2 = NAND2/3, -1 = unsupported.
int nand_type(uint8_t maker, uint8_t dev) {
  const bool maker_ok = maker == 0xEC || maker == 0xAD || maker == 0x98 || maker == 0x20 || maker == 0x2C;
  if (!maker_ok) return -1;
  if (maker == 0x2C && (dev == 0x76 || dev == 0x79 || dev == 0xF1)) return -1;  // not listed for Micron
  switch (dev) {
    case 0x76: case 0x79: return 0;
    case 0xF1: return 1;
    case 0xDA: case 0xDC: case 0xD3: case 0xD5: return 2;
    default: return -1;
  }
}
}  // namespace

GplBootHeader GplBootHeader::from_bytes(const uint8_t* p) {
  GplBootHeader h;
  for (int i = 0; i < 32; ++i) h.w[i] = uint16_t(p[2 * i] | (p[2 * i + 1] << 8));
  return h;
}

GplBootHeader::Kind GplBootHeader::kind() const {
  auto match = [&](const uint16_t* t) {
    for (int i = 0; i < 5; ++i)
      if (w[i] != t[i]) return false;
    return true;
  };
  if (match(kTagNand)) return Kind::Nand;
  if (match(kTagNor)) return Kind::Nor;
  if (match(kTagSpi)) return Kind::Spi;
  if (match(kTagSdc)) return Kind::Sdc;
  return Kind::None;
}

std::string GplBootHeader::describe() const {
  std::string s = "MCS0-4 " + hex(w[5]) + " " + hex(w[6]) + " " + hex(w[7]) + " " + hex(w[8]) + " " + hex(w[9]);
  s += ", DesAddr " + hex(des_addr(), 6) + ", sectors " + std::to_string(sector_count());
  s += ", PSRAM " + hex(w[13]) + ", RAW_WAR " + hex(w[14]) + ", SDRAM en " + hex(w[15]) + " cbr " + hex(w[16]) +
       " tim " + hex(w[17]) + " c1 " + hex(w[18]) + " misc " + hex(w[19]) + " c0 " + hex(w[20]);
  return s;
}

// Header words 5..20 -> control registers [CR §2.2].
void BootRomHle::apply_header(Gpl162004a& soc, const GplBootHeader& h, Report* r) {
  static const uint16_t kRegFor[16] = {
      0x7820, 0x7821, 0x7822, 0x7823, 0x7824,  // CS0..CS4 setup
      0,      0,      0,                       // DesAddrL, DesAddrH, Sector count (not registers)
      0x7825, 0x782D, 0x782F, 0x783D, 0x783C, 0x783B, 0x783E, 0x783A,
  };
  for (int i = 0; i < 16; ++i)
    if (kRegFor[i]) soc.io().poke(kRegFor[i], h.w[5 + i]);
  r->log.push_back("applied header: " + h.describe());
}

void BootRomHle::jump(Gpl162004a& soc, const GplBootHeader& h, GplBootHeader::Kind k, Report* r) {
  r->outcome = Outcome::Booted;
  r->source = k;
  r->header = h;
  r->entry = (k == GplBootHeader::Kind::Nor) ? 0x020020 : h.entry();
  soc.cpu().set_pc22(r->entry);
  r->log.push_back("jump to " + hex(r->entry, 6));
}

bool BootRomHle::try_nand(Gpl162004a& soc, Report* r) {
  if (!nand) {
    r->log.push_back("NAND: not present");
    return false;
  }
  nand->command(0xFF);
  nand->command(0x90);
  nand->address(0x00);
  const uint8_t maker = nand->read_data(), dev = nand->read_data();
  const int type = nand_type(maker, dev);
  r->log.push_back("NAND: ID " + hex(maker, 2) + " " + hex(dev, 2) +
                   (type < 0 ? " not supported" : " -> NAND" + std::to_string(type) + " function"));
  if (type < 0) {
    if (soc.boot_pins.iod14) r->log.push_back("NAND ROM boot (IOD14 high): not modelled");
    return false;
  }
  if (type != 1) {
    // NAND0 uses 512+16 pages; NAND2/3 use 5 address cycles. Only the device
    // modelled here (2048+64, 4 cycles = NAND1) is implemented.
    r->log.push_back("NAND: function type not modelled for this device geometry");
    return false;
  }
  const unsigned tries = 10;  // NAND1: "If 10 successive blocks are all check failed"
  for (unsigned blk = 0; blk < tries; ++blk) {
    const unsigned page0 = blk * NandTc58bvg0s3::kPagesPerBlock;
    const auto pg = nand->read_page(page0, 0, NandTc58bvg0s3::kMain);
    const GplBootHeader h = GplBootHeader::from_bytes(pg.data());
    if (h.kind() != GplBootHeader::Kind::Nand) {
      r->log.push_back("NAND: block " + std::to_string(blk) + " page 0: no GPnandnand tag");
      continue;
    }
    r->log.push_back("NAND: tag found in block " + std::to_string(blk) + " (ECC check not modelled)");
    apply_header(soc, h, r);
    // Copy Sector count * 512 bytes starting at page 0 of this block.
    const uint32_t bytes = uint32_t(h.sector_count()) * 512;
    uint32_t dst = h.des_addr();
    for (uint32_t done = 0, page = page0; done < bytes; ++page) {
      const auto d = nand->read_page(page, 0, NandTc58bvg0s3::kMain);
      for (unsigned i = 0; i + 1 < d.size() && done < bytes; i += 2, done += 2)
        soc.bus().write(dst++, uint16_t(d[i] | (d[i + 1] << 8)));
    }
    jump(soc, h, GplBootHeader::Kind::Nand, r);
    return true;
  }
  return false;
}

bool BootRomHle::try_nor(Gpl162004a& soc, Report* r) {
  uint8_t bytes[64];
  for (int i = 0; i < 32; ++i) {
    const uint16_t v = soc.bus().read(0x020000 + uint32_t(i));
    bytes[2 * i] = uint8_t(v);
    bytes[2 * i + 1] = uint8_t(v >> 8);
  }
  const GplBootHeader h = GplBootHeader::from_bytes(bytes);
  if (h.kind() != GplBootHeader::Kind::Nor) {
    r->log.push_back("NOR: no GPnornorno tag at 0x020000");
    return false;
  }
  r->log.push_back("NOR: tag found at 0x020000");
  jump(soc, h, GplBootHeader::Kind::Nor, r);
  return true;
}

bool BootRomHle::try_spi(Gpl162004a& soc, Report* r) {
  if (!spi) {
    r->log.push_back("SPI: not present");
    return false;
  }
  spi->select(true);
  spi->transfer(0x9F);
  const uint8_t id0 = spi->transfer(0), id1 = spi->transfer(0), id2 = spi->transfer(0);
  spi->select(false);
  r->log.push_back("SPI: RDID " + hex(id0, 2) + " " + hex(id1, 2) + " " + hex(id2, 2));
  if (id0 == 0xD2) {
    r->log.push_back("SPI: MCU boot (ID 0xD2) not modelled");
    return false;
  }
  if (id0 != 0xC2) {
    r->log.push_back("SPI: not a GeneralPlus SPI NOR, skipped");
    return false;
  }
  auto read = [&](uint32_t addr, size_t n) {
    std::vector<uint8_t> out(n);
    spi->select(true);
    spi->transfer(0x03);
    spi->transfer(uint8_t(addr >> 16));
    spi->transfer(uint8_t(addr >> 8));
    spi->transfer(uint8_t(addr));
    for (auto& b : out) b = spi->transfer(0);
    spi->select(false);
    return out;
  };
  // 256 bytes to internal RAM 0x3000, then tag check [CR §4.3.1].
  const auto first = read(0, 256);
  for (unsigned i = 0; i < 128; ++i) soc.sram().write(0x3000 + i, uint16_t(first[2 * i] | (first[2 * i + 1] << 8)));
  const GplBootHeader h = GplBootHeader::from_bytes(first.data());
  if (h.kind() != GplBootHeader::Kind::Spi) {
    r->log.push_back("SPI: no GPspispisp tag");
    return false;
  }
  r->log.push_back("SPI: GPspispisp tag found");
  apply_header(soc, h, r);
  const uint32_t bytes = uint32_t(h.sector_count()) * 512;
  if (bytes > SpiGpr25l081b::kSize)
    r->log.push_back("SPI: sector count (" + std::to_string(bytes) + " B) exceeds the 1 MiB device; READ wraps");
  const auto img = read(0, bytes);
  uint32_t dst = h.des_addr();
  for (uint32_t i = 0; i + 1 < bytes; i += 2) soc.bus().write(dst++, uint16_t(img[i] | (img[i + 1] << 8)));
  r->log.push_back("SPI: copied " + std::to_string(bytes / 2) + " words to " + hex(h.des_addr(), 6));
  jump(soc, h, GplBootHeader::Kind::Spi, r);
  return true;
}

BootRomHle::Report BootRomHle::run(Gpl162004a& soc) {
  Report r;
  soc.install_hle_vectors();
  soc.reset();
  r.log.push_back("vectors 0xFFF5-0xFFFF -> RAM goto slots 0x6FEA-0x6FFE");
  if (!soc.boot_pins.bm1) {
    r.log.push_back("BM1=0: CS0 memory boot (no internal ROM) - not modelled");
    return r;
  }
  if (soc.boot_pins.ioe15) {
    r.outcome = Outcome::UsbServiceLoop;
    r.log.push_back("IOE15 high: USB service loop (not modelled)");
    return r;
  }
  if (try_nand(soc, &r) || try_nor(soc, &r) || try_spi(soc, &r)) return r;
  r.log.push_back("SDC boot: not modelled, treated as failed");
  if (soc.boot_pins.iob8) {
    r.outcome = Outcome::UsbServiceLoop;
    r.log.push_back("IOB8 high: USB service loop (not modelled)");
    return r;
  }
  static const uint16_t kHaltSig[5] = {0x3337, 0x4774, 0x5A59, 0x6824, 0x1793};
  for (unsigned i = 0; i < 5; ++i) soc.sram().write(i, kHaltSig[i]);
  for (unsigned i = 0; i < 5; ++i) soc.sram().write(5 + i, soc.io().peek(uint16_t(0x7820 + i)));
  r.outcome = Outcome::Halted;
  r.log.push_back("no boot source: wrote halt signature to RAM 0x0000-0x0009, halt");
  return r;
}

}  // namespace furby
