#include "furby/daughterboard.h"

#include <algorithm>
#include <cmath>

namespace furby {

Daughterboard::Daughterboard(GplGpio& gpio) : gpio_(gpio) {
  auto prev = gpio_.on_change;
  gpio_.on_change = [this, prev](unsigned port, uint16_t b, uint16_t a) {
    if (prev) prev(port, b, a);
    if (port == kPort) pins_changed(port, b, a);
  };
  reset();
}

void Daughterboard::reset() {
  selected_ = have_cmd_ = reading_ = false;
  bits_ = 0;
  data_.clear();
  out_.clear();
  gpio_.drive_input(kPort, 1u << kMiso, 0);  // idle low, as the firmware read it before
}

bool Daughterboard::is_read(uint8_t cmd) {
  switch (cmd) {
    case 0x60: case 0x61: case 0x70: case 0x80: case 0x81: case 0x88: case 0x90:
    case 0xA2: case 0xB1: case 0xC0: case 0xC1: case 0xD0: case 0xE2: case 0x13:
      return true;
    default:
      return false;
  }
}

const char* Daughterboard::cap_name(unsigned bit) {
  static const char* const k[] = {"head", "tummy", "left side", "right side"};
  return bit < 4 ? k[bit] : "?";
}

double Daughterboard::motor_position() const {
  const double t = now();
  if (t >= t1_ || t1_ <= t0_) return target_;
  if (t <= t0_) return from_;
  return from_ + (target_ - from_) * (t - t0_) / (t1_ - t0_);
}

bool Daughterboard::motor_moving() const { return now() < t1_; }

void Daughterboard::start_move(uint8_t b) {
  const double here = motor_position(), t = now();
  speed_ = b >> 4 & 3;
  from_ = here;
  target_ = b & 15;
  t0_ = t;
  t1_ = clock ? t + std::abs(target_ - from_) * kStepSeconds[speed_] : t;
  ++motor_moves;
}

std::vector<uint8_t> Daughterboard::reply(uint8_t cmd) const {
  switch (cmd) {
    case 0xC0: return {caps};
    case 0x70: return {uint8_t(motor_moving() ? 0x01 : 0x00)};
    default: return {};  // unknown registers read 0 (IOC8 low)
  }
}

void Daughterboard::pins_changed(unsigned, uint16_t before, uint16_t after) {
  const bool cs_low = !((after >> kCs) & 1);
  const bool was_low = !((before >> kCs) & 1);
  if (cs_low && !was_low) {  // start
    selected_ = true;
    have_cmd_ = reading_ = false;
    bits_ = 0;
    shift_ = 0;
    data_.clear();
    out_.clear();
    out_bit_ = 0;
    gpio_.drive_input(kPort, 1u << kMiso, 0);
  } else if (!cs_low && was_low && selected_) {
    end_transaction();
    return;
  }
  if (!selected_) return;
  const bool clk_rise = !((before >> kClk) & 1) && ((after >> kClk) & 1);
  if (!clk_rise) return;
  if (reading_) {  // present the next reply bit; the firmware samples it while the clock is high
    const size_t byte = out_bit_ / 8, bit = 7 - out_bit_ % 8;
    const bool level = byte < out_.size() && ((out_[byte] >> bit) & 1);
    gpio_.drive_input(kPort, 1u << kMiso, level ? (1u << kMiso) : 0);
    ++out_bit_;
    return;
  }
  shift_ = uint8_t((shift_ << 1) | ((after >> kMosi) & 1));
  if (++bits_ < 8) return;
  bits_ = 0;
  if (!have_cmd_) {
    have_cmd_ = true;
    cmd_ = shift_;
    if (is_read(cmd_)) {
      reading_ = true;
      out_ = reply(cmd_);
    }
  } else {
    data_.push_back(shift_);
  }
  shift_ = 0;
}

void Daughterboard::end_transaction() {
  selected_ = false;
  if (have_cmd_) {
    ++transactions[cmd_];
    if (!reading_) written[cmd_] = data_;
    if (cmd_ == 0x20 && !data_.empty()) start_move(data_[0]);
  }
  gpio_.drive_input(kPort, 1u << kMiso, 0);
}

}  // namespace furby
