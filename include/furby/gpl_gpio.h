// GPIO ports A-E (Data / Buffer / Dir / Attrib at 0x7860 + 8*port).
//
// Source: GPL162002A/162003A Programming Guide ch. 5 (sibling chip; the Furby
// firmware uses the same addresses for port B).
//   Data   write: latch into the buffer; read: pad state
//   Buffer write: same as Data; read: latched value
//   Pad state per bit (5.3 "General Purpose I/Os Function Table"):
//     Dir Attr  ->  1 1: output = buffer      1 0: output = ~buffer
//                   0 0: input, pull-down (buffer 0) / pull-up (buffer 1)
//                   0 1: floating input
// Inputs read the externally driven level when one is set with drive_input();
// otherwise pulled pins read their pull level and floating pins read 0
// (a floating pad's level is not defined; 0 is this model's choice).
// Port E (0x7880-0x7883) is not in the sibling's register list; it is included by
// the A-D stride (inference: the firmware drives 0x7881 bit 15 as the SPI flash CS#).
// Not modelled: other 162004A-only port registers, P_IOx_Latch / key-change
// wake-up, special-function pin muxing.
#pragma once

#include <cstdint>
#include <functional>

#include "furby/gpl162004a.h"

namespace furby {

class GplGpio : public GplIoHandler {
 public:
  static constexpr uint16_t kBase = 0x7860;
  static constexpr unsigned kPorts = 5;  // A, B, C, D, E (E inferred)

  GplGpio() { reset(); }
  void reset();
  // Chip reset: registers back to their initial values; levels driven from outside (other
  // chips, buttons) stay, since they don't belong to the chip.
  void reset_registers();

  bool io_read(uint16_t addr, uint16_t* value) override;
  bool io_write(uint16_t addr, uint16_t value) override;

  // Current pad level of every pin of a port (outputs and inputs).
  uint16_t pins(unsigned port) const;
  // External signal levels: bits in `mask` are driven to `level`.
  // Drive the pins in `mask` to `level` from outside (other pins keep their state).
  void drive_input(unsigned port, uint16_t mask, uint16_t level);
  // Stop driving the pins in `mask`: they return to their pull level / 0.
  void release_input(unsigned port, uint16_t mask);

  // Called after any register write that changes a port's pad levels.
  // Called when a port's pin levels change, and also when its direction changes
  // (old_pins == new_pins then), so listeners can track which pins are driven.
  std::function<void(unsigned port, uint16_t old_pins, uint16_t new_pins)> on_change;
  uint16_t dir(unsigned port) const { return port < kPorts ? p_[port].dir : 0; }

 private:
  struct Port {
    uint16_t buf = 0, dir = 0, attr = 0, ext_mask = 0, ext_level = 0;
  };
  Port p_[kPorts];
};

}  // namespace furby
