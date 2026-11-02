// SPI controller (0x7940-0x7945), master mode.
//
// Source: GPL162002A/162003A Programming Guide ch. 14 (sibling chip; the Furby
// firmware uses the same register addresses).
//   P_SPI_Ctrl     0x7940  [15] SPIEN, [13] LBM loopback, [11] SPIRST (W), [8] MOD,
//                          [5] SCKPHA, [4] SCKPOL, [2:0] SCKSEL (timing: latched only)
//   P_SPI_TXStatus 0x7941  [15] SPITXIF (W1C), [14] SPITXIEN, [7:4] TXFLEV, [3:0] TXFFLAG
//   P_SPI_TXData   0x7942  write: byte shifted out MSB first; the byte shifted in
//                          at the same time goes to the RX FIFO
//   P_SPI_RXStatus 0x7943  [15] SPIRXIF (W1C), [14] SPIRXIEN, [9] RXFULL, [8] RXFOV (W1C),
//                          [7:4] RXFLEV, [3:0] RXFFLAG (8 entries read as 0 with RXFULL)
//   P_SPI_RXData   0x7944  pop RX FIFO
//   P_SPI_Misc     0x7945  [9] OVER, [8] SMART, [4] BSY, [3] RFF, [2] RNE, [1] TNF, [0] TFE
// Transfers complete instantly, so the TX FIFO is always empty and BSY reads 0.
// Interrupt flags: SPIRXIF is set when the RX level reaches RXFLEV+1, SPITXIF after
// each transmit (TX FIFO is below any level). With SMART they track the condition.
// Not modelled: slave mode (MOD=1), clock timing, IRQ3/FIQ delivery, SPI DMA.
//
// Chip selects are ordinary GPIO pins (the firmware drives them by hand); each
// attached device is selected while its pin is low.
#pragma once

#include <cstdint>
#include <deque>
#include <string>
#include <vector>

#include "furby/gpl162004a.h"
#include "furby/gpl_gpio.h"
#include "furby/spi_device.h"

namespace furby {

class GplSpiController : public GplIoHandler {
 public:
  enum : uint16_t {
    P_SPI_Ctrl = 0x7940, P_SPI_TXStatus, P_SPI_TXData, P_SPI_RXStatus, P_SPI_RXData, P_SPI_Misc,
  };

  explicit GplSpiController(GplGpio& gpio);
  bool enabled() const { return ctrl_ & 0x8000; }   // SPIEN
  size_t rx_level() const { return rx_.size(); }     // bytes waiting in the RX FIFO (max 8)
  void reset();

  // Attach a device whose CS# is GPIO pin (port, bit), active low.
  // Device selected while the pin is low; with driven_only, only while the pin is also
  // configured as an output (an undriven input doesn't select anything).
  void attach(unsigned port, unsigned bit, SpiDevice* dev, std::string name, bool driven_only = false);
  // Level read on MISO when no device is selected (bus not driven; not documented).
  uint8_t idle_miso = 0xFF;

  bool io_read(uint16_t addr, uint16_t* value) override;
  bool io_write(uint16_t addr, uint16_t value) override;

  uint64_t bytes = 0, bytes_no_device = 0, dropped_disabled = 0;
  bool slave_mode_requested = false;

 private:
  void pins_changed(unsigned port, uint16_t before, uint16_t after);
  void update_rx_flag();
  struct Cs {
    unsigned port, bit;
    SpiDevice* dev;
    std::string name;
    bool selected;
    bool driven_only;
  };
  bool wants(const Cs& c) const;
  GplGpio& gpio_;
  std::vector<Cs> cs_;
  std::deque<uint8_t> rx_;
  uint16_t ctrl_ = 0, tx_status_ = 0, rx_status_ = 0, misc_ = 0;
};

}  // namespace furby
