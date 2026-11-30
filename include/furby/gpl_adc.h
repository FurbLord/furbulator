// ADC: setup, manual conversion and auto-sample FIFO (0x7960-0x7964) - the microphone input.
//
// Source: GPL162002A/162003A Programming Guide ch. 16 (sibling chip; the Furby firmware
// programs the same registers and its IRQ1 handler tests P_INT_Status1 bit 7 = ASIF).
//   P_ADC_Setup  0x7960  [15] ADBEN [14] ADCEN [10:8] CLKSEL [7] ASEN [2] ASMEN (start/stop)
//   P_MADC_Ctrl  0x7961  [15] ADCRIF (W1C) [14] ADCRIEN [7] CNVRDY (R) [6] STRCNV (W) [2:0] CHSEL
//   P_MADC_Data  0x7962  [15:4] conversion result
//   P_ASADC_Ctrl 0x7963  [15] ASIF (W1C) [14] ASIEN [13] ASFF (R) [12] ASFOV (R) [11] DMA
//                        [10] OVER (1: overwrite the last entry when full, 0: skip)
//                        [9:5] ASFIL: ASIF when the FIFO holds >= ASFIL samples
//   P_ASADC_Data 0x7964  pop the 16 x 16-bit auto-sample FIFO
//   ASIF + ASIEN -> IRQ1 (or FIQ, P_INT_Priority1 bit 7).
// Inferred from the firmware, not documented:
//   * Sample clock: one auto sample per Timer C overflow. The sibling's auto-sample mode runs
//     on its HQADC (48 kHz / DIV_REC, needs 0x7970 bit 0), which the firmware never enables;
//     instead it sets Timer C to 20 kHz right before enabling auto-sample (F_08E60D).
//   * Format: unsigned 16-bit with 0x8000 = silence (the IRQ1 handler 0x08F25B takes
//     |sample - 0x8000| as the sound level), mono.
//   * Reading an empty FIFO returns the last sample. Manual conversions finish at once.
// The input is a function returning the next sample (default: silence).
#pragma once

#include <array>
#include <cstdint>
#include <functional>

#include "furby/gpl162004a.h"

namespace furby {

class GplAdc : public GplIoHandler {
 public:
  bool io_read(uint16_t a, uint16_t* v) override;
  bool io_write(uint16_t a, uint16_t v) override;

  // One auto-sample conversion (call on the trigger: Timer C overflow).
  void auto_sample();
  bool running() const { return (setup_ & 0x0084) == 0x0084; }  // ASEN + ASMEN
  uint16_t status1_bits() const { return (as_ctrl_ & 0x8000) ? 0x0080 : 0; }  // ASIF -> bit 7
  uint16_t irq_bits() const { return (as_ctrl_ & 0xC000) == 0xC000 ? 0x0080 : 0; }

  std::function<uint16_t()> mic;            // next microphone sample (offset binary)
  std::function<uint16_t(unsigned)> linein;  // manual conversion of channel CHSEL
  uint64_t samples = 0, overflows = 0;
  // System reset: FIFO and registers back to their initial values (statistics kept).
  void reset() {
    fifo_.fill(0);
    head_ = count_ = 0;
    setup_ = 0;
    madc_ctrl_ = 0x0080;
    madc_data_ = 0;
    as_ctrl_ = 0;
    last_ = 0x8000;
  }

 private:
  void update_flag();
  std::array<uint16_t, 16> fifo_{};
  unsigned head_ = 0, count_ = 0;
  uint16_t setup_ = 0, madc_ctrl_ = 0x0080, madc_data_ = 0, as_ctrl_ = 0, last_ = 0x8000;
};

}  // namespace furby
