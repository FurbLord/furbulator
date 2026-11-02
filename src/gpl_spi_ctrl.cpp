#include "furby/gpl_spi_ctrl.h"

namespace furby {

namespace {
constexpr uint16_t kSpiEn = 1 << 15, kLbm = 1 << 13, kRst = 1 << 11, kMod = 1 << 8;
constexpr uint16_t kIf = 1 << 15, kIen = 1 << 14, kRxFull = 1 << 9, kRxFov = 1 << 8;
constexpr uint16_t kOver = 1 << 9, kSmart = 1 << 8;
constexpr size_t kFifo = 8;
}  // namespace

GplSpiController::GplSpiController(GplGpio& gpio) : gpio_(gpio) {
  auto prev = gpio_.on_change;
  gpio_.on_change = [this, prev](unsigned port, uint16_t b, uint16_t a) {
    if (prev) prev(port, b, a);
    pins_changed(port, b, a);
  };
  reset();
}

void GplSpiController::reset() {
  ctrl_ = tx_status_ = rx_status_ = misc_ = 0;
  rx_.clear();
}

bool GplSpiController::wants(const Cs& c) const {
  const bool low = !((gpio_.pins(c.port) >> c.bit) & 1);
  return low && (!c.driven_only || ((gpio_.dir(c.port) >> c.bit) & 1));
}

void GplSpiController::attach(unsigned port, unsigned bit, SpiDevice* dev, std::string name, bool driven_only) {
  cs_.push_back({port, bit, dev, std::move(name), false, driven_only});
  Cs& c = cs_.back();
  c.selected = wants(c);
  if (c.selected) dev->select(true);
}

void GplSpiController::pins_changed(unsigned port, uint16_t, uint16_t) {
  for (auto& c : cs_) {
    if (c.port != port) continue;
    const bool sel = wants(c);
    if (sel != c.selected) {
      c.selected = sel;
      c.dev->select(sel);
    }
  }
}

void GplSpiController::update_rx_flag() {
  const size_t level = ((rx_status_ >> 4) & 0x7) + 1;
  const bool cond = rx_.size() >= level;
  if (misc_ & kSmart)
    rx_status_ = cond ? (rx_status_ | kIf) : (rx_status_ & ~kIf);
  else if (cond)
    rx_status_ |= kIf;
}

bool GplSpiController::io_read(uint16_t a, uint16_t* v) {
  switch (a) {
    case P_SPI_Ctrl:
      *v = uint16_t(ctrl_ & ~kRst);
      return true;
    case P_SPI_TXStatus:
      *v = uint16_t(tx_status_ & 0xC0F0);  // TXFFLAG = 0: transfers are instant
      return true;
    case P_SPI_TXData:
      *v = 0;
      return true;
    case P_SPI_RXStatus: {
      const size_t n = rx_.size();
      uint16_t s = uint16_t(rx_status_ & (kIf | kIen | kRxFov | 0x00F0));
      if (n >= kFifo) s |= kRxFull;
      s |= uint16_t(n & 7);
      *v = s;
      return true;
    }
    case P_SPI_RXData:
      if (rx_.empty()) {
        *v = 0;
      } else {
        *v = rx_.front();
        rx_.pop_front();
      }
      update_rx_flag();
      return true;
    case P_SPI_Misc: {
      uint16_t s = uint16_t(misc_ & (kOver | kSmart));
      if (rx_.size() >= kFifo) s |= 1 << 3;  // RFF
      if (!rx_.empty()) s |= 1 << 2;         // RNE
      s |= (1 << 1) | 1;                     // TNF, TFE
      *v = s;
      return true;
    }
    default:
      return false;
  }
}

bool GplSpiController::io_write(uint16_t a, uint16_t v) {
  switch (a) {
    case P_SPI_Ctrl:
      if (v & kRst) {
        rx_.clear();
        rx_status_ &= ~(kIf | kRxFov);
        tx_status_ &= ~kIf;
      }
      if (v & kMod) slave_mode_requested = true;
      ctrl_ = uint16_t(v & ~kRst);
      return true;
    case P_SPI_TXStatus:
      tx_status_ = uint16_t((tx_status_ & kIf & ~(v & kIf)) | (v & (kIen | 0x00F0)));
      if (misc_ & kSmart) tx_status_ |= kIf;  // TX FIFO is always below the level
      return true;
    case P_SPI_RXStatus:
      rx_status_ = uint16_t((rx_status_ & (kIf | kRxFov) & ~(v & (kIf | kRxFov))) | (v & (kIen | 0x00F0)));
      update_rx_flag();
      return true;
    case P_SPI_RXData:
      return true;  // read-only
    case P_SPI_Misc:
      misc_ = uint16_t(v & (kOver | kSmart));
      update_rx_flag();
      return true;
    case P_SPI_TXData: {
      if (!(ctrl_ & kSpiEn) || (ctrl_ & kMod)) {
        ++dropped_disabled;
        return true;
      }
      const uint8_t mosi = uint8_t(v);
      uint8_t miso = idle_miso;
      bool any = false;
      for (auto& c : cs_)
        if (c.selected) {
          miso = c.dev->transfer(mosi);
          any = true;
        }
      if (!any) ++bytes_no_device;
      if (ctrl_ & kLbm) miso = mosi;
      ++bytes;
      if (rx_.size() >= kFifo) {
        rx_status_ |= kRxFov;
        if (misc_ & kOver) rx_.back() = miso;  // overwrite the last entry; else skip
      } else {
        rx_.push_back(miso);
      }
      tx_status_ |= kIf;
      update_rx_flag();
      return true;
    }
    default:
      return false;
  }
}

}  // namespace furby
