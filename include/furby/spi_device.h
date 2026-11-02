// Minimal SPI slave interface (mode 0, MSB first, one byte per transfer).
#pragma once

#include <cstdint>

namespace furby {

class SpiDevice {
 public:
  virtual ~SpiDevice() = default;
  virtual void select(bool cs_low) = 0;
  virtual uint8_t transfer(uint8_t mosi) = 0;
};

}  // namespace furby
