// Bosch BMA222E 3-axis accelerometer, SPI (4-wire, mode 0).
//
// Identification: the Furby firmware's set-up (0x08299F) soft-resets the device on the
// IOB10 chip select (14 <- B6), sets range (0F <- 03), reads register 0x00 and continues
// only if it is 0xF8 - the BMA222E chip ID (Bosch Sensortec community; Linux
// drivers/iio/accel/bmc150-accel-core.c). It then polls 0x02-0x07 ~56 times a second.
//
// Sources for the model: Linux bmc150-accel-core.c (datasets/bosch-bma222e/), which
// defines the register addresses and the BMA222E data format:
//   0x00 CHIP_ID = 0xF8
//   0x02..0x07 ACCD_X/Y/Z LSB, MSB: 8-bit two's complement in the MSB register; the
//              driver reads the LE16 pair and shifts right by 8. LSB bit 0 = new_data
//              (BMA2x2 family convention, assumed here).
//   0x08 TEMP (two's complement; 0 = 23 C per the driver's offset) - reads 0 here
//   0x0F PMU_RANGE: 03 = +-2 g, 05 = 4 g, 08 = 8 g, 0C = 16 g; 15.6 mg/LSB at 2 g
//   0x14 BGW_SOFTRESET: writing 0xB6 resets the registers
//   0x10, 0x11, 0x16-0x1B, 0x20, 0x21, 0x22-0x2F: stored (bandwidth, power, interrupt
//              enables/maps/settings)
// SPI protocol: first byte = R/W (bit 7, 1 = read) + 7-bit address; following bytes
// read or write consecutive registers (burst). Reads return 0 until the address byte
// is complete.
// Not modelled: the interrupt engines (slope, high-g, low-g, tap, orientation, flat)
// and the INT1/INT2 pins - their algorithms are in the datasheet, which isn't in the
// dataset; FIFO; self-test; offset compensation; power modes (always "normal").
// The acceleration is an input: set_g(x, y, z). How the chip is mounted in the Furby
// (which axis points where) is not known.
#pragma once

#include <array>
#include <cstdint>

#include "furby/spi_device.h"

namespace furby {

class Bma222e : public SpiDevice {
 public:
  Bma222e() { reset(); }
  void reset();
  void select(bool cs_low) override;
  uint8_t transfer(uint8_t mosi) override;
  void set_g(double x, double y, double z) { g_ = {x, y, z}; }
  std::array<double, 3> g() const { return g_; }
  uint8_t reg(uint8_t a) const { return regs_[a & 0x7F]; }
  uint64_t reads = 0, writes = 0;

 private:
  uint8_t read_reg(uint8_t a);
  void write_reg(uint8_t a, uint8_t v);
  int8_t axis(unsigned i) const;
  std::array<uint8_t, 128> regs_{};
  std::array<double, 3> g_{0.0, 0.0, 1.0};
  bool selected_ = false, have_addr_ = false, read_ = false;
  uint8_t addr_ = 0;
};

}  // namespace furby
