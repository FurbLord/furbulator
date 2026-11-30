// The daughterboard behind the bit-banged link on port C (inferred from the firmware).
//
// The furbhax slides list the daughterboard's parts: 'tickle sensors', accelerometer, antenna LEDs,
// 'whee decoder' and the motor driver. The accelerometer has its own SPI chip select (bma222e.h);
// the rest is reached through a 3-wire link the firmware drives by hand (F_0709C9 sets it up):
//   IOC10 = chip select (active low), IOC6 = clock, IOC7 = data to the board, IOC8 = data from it.
// Byte out (F_070873, F_0708E0): MSB first, the data bit is set before each rising clock edge.
// Byte in (F_07095A): clock high, sample IOC8, clock low; MSB first.
// A transaction is one command byte, then N bytes written or read. Which commands read is not encoded
// in the byte; it comes from the firmware's routines F_070000-F_0707D9 (one per command):
//   reads  60 61 70 80 81 88 90 A2 B1 C0 C1 D0 E2 13      writes 40 11 20 21 31 51 71 72 73 92 A4 D2 F0
// Known meanings (firmware "TEST MODE - IO", F_086224, and the sensor mask builder F_073ED4):
//   C0 (1 byte read): capacitive touch pads, bit 0 HeadCap, 1 TummyCap, 2 LeftCap, 3 RightCap
//      (F_083DD4; polled when 0x4374 is set, accepted after two equal reads, sensor-mask bits 0-3).
//   70 (1 byte read): motor status. 73 (1 byte write): motor control (02 after a stall; 20 at start-up).
//   20 (1 byte write): cam motor move to position P (low nibble, 0-11 on a loop); high nibble 1 = normal,
//      2 = clockwise, 3 = counter-clockwise (factory "Manual Motor" test, docs/hardware-review.md §8).
//   D2 50: find home (status bit 4 while homing; home = position 0). 90: wheel counter. D0: optical channels.
// Everything else reads 0, which is what the firmware saw before this model existed (IOC8 low).
//
// Cam motor (one motor moves the eyelids, ears and beak through a cam; the factory test names it
// "Cam Motor" with "GOTO HOME POS", "Home Not Found", "Motor Stall", "Position %d").
// Found in the firmware's motor-script player (F_088F0F / F_088FDB / F_089081, scripts in the
// personalities' .MTR files, one 16-bit word per step):
//   step word: bits 0-9 = time to the next step in 10-tick units, bits 10-13 = cam position,
//              bits 14-15 = 0/1/2 -> sends 20 1P / 20 2P / 20 3P, 3 = end of script.
//   status 70: bit 0 = still moving (at the end of a script the player waits for it to clear),
//              bit 1 = stall (the player sends 73 02 and retries; after 10 stalls F_0919C5(1)).
// Seen in a boot-to-sleep run: awake scripts come to rest at position 3; falling asleep goes to 6, then
// alternates 8 / 7 (snoring) and stops at 10 before the power-off; wake-up starts at 8 / 10 and ends at 3.
// Modelled: a move runs from the current position to the target at a fixed rate per position step
// (kStepSeconds by the high nibble: an assumption from before the review, which shows the nibble is a
// direction, not a speed; the positions are also taken as a line, not the 12-position loop), status bit 0
// is set until it arrives,
// and it never stalls. Bit 7 (read by 0x07BA7A) stays 0. Power-on position: 10, where sleep left it.
#pragma once

#include <cstdint>
#include <functional>
#include <map>
#include <string>
#include <vector>

#include "furby/gpl_gpio.h"

namespace furby {

class Daughterboard {
 public:
  enum Cap : uint8_t { Head = 1, Tummy = 2, Left = 4, Right = 8 };
  static constexpr unsigned kPort = 2, kCs = 10, kClk = 6, kMosi = 7, kMiso = 8;

  explicit Daughterboard(GplGpio& gpio);
  void reset();

  uint8_t caps = 0;  // touched pads (Cap bits)

  // Cam motor. clock gives the emulated time in seconds (FurbyMachine sets it); without it moves are instant.
  static constexpr double kStepSeconds[4] = {0.100, 0.100, 0.060, 0.040};  // per position, by speed (assumed)
  static constexpr double kPowerOnPosition = 10;
  std::function<double()> clock;
  double motor_position() const;  // 0-15, fractional while moving
  bool motor_moving() const;
  int motor_target() const { return int(target_); }
  int motor_speed() const { return speed_; }
  uint64_t motor_moves = 0;

  // Last bytes written per command (e.g. 73 = motor command), and transaction counts, for debugging.
  std::map<uint8_t, std::vector<uint8_t>> written;
  std::map<uint8_t, uint64_t> transactions;
  static bool is_read(uint8_t cmd);
  static const char* cap_name(unsigned bit);

 private:
  void pins_changed(unsigned port, uint16_t before, uint16_t after);
  void end_transaction();
  void start_move(uint8_t b);
  double now() const { return clock ? clock() : 0.0; }
  std::vector<uint8_t> reply(uint8_t cmd) const;

  GplGpio& gpio_;
  bool selected_ = false, have_cmd_ = false, reading_ = false;
  uint8_t cmd_ = 0, shift_ = 0;
  unsigned bits_ = 0;
  std::vector<uint8_t> data_, out_;
  size_t out_bit_ = 0;
  double from_ = kPowerOnPosition, target_ = kPowerOnPosition, t0_ = 0, t1_ = 0;  // current move
  int speed_ = 0;
};

}  // namespace furby
