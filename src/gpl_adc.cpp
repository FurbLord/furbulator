#include "furby/gpl_adc.h"

namespace furby {

void GplAdc::update_flag() {
  const unsigned level = (as_ctrl_ >> 5) & 0x1F;
  if (count_ >= level && count_ > 0) as_ctrl_ |= 0x8000;
  if (as_ctrl_ & 0x0800) {  // DMA mode: ASIF clears by itself below the level
    if (count_ < level) as_ctrl_ &= 0x7FFF;
  }
}

bool GplAdc::io_read(uint16_t a, uint16_t* v) {
  switch (a) {
    case 0x7960: *v = setup_; return true;
    case 0x7961: *v = madc_ctrl_; return true;
    case 0x7962: *v = madc_data_; return true;
    case 0x7963:
      *v = uint16_t((as_ctrl_ & 0xDFE0) | (count_ >= 16 ? 0x2000 : 0) | (count_ & 0x1F));  // ASFF computed, ASFOV stored
      return true;
    case 0x7964:
      if (count_) {
        last_ = fifo_[head_];
        head_ = (head_ + 1) & 15;
        --count_;
        as_ctrl_ &= uint16_t(~0x1000);  // ASFOV clears once data is taken
      }
      *v = last_;
      update_flag();
      return true;
    default: return false;
  }
}

bool GplAdc::io_write(uint16_t a, uint16_t v) {
  switch (a) {
    case 0x7960:
      setup_ = v;
      if (!(v & 0x0004)) head_ = count_ = 0;  // ASMEN = 0 stops auto sampling
      return true;
    case 0x7961: {
      uint16_t n = uint16_t((madc_ctrl_ & 0x8080) | (v & 0x4007));
      if (v & 0x8000) n &= 0x7FFF;  // ADCRIF write-1-clear
      madc_ctrl_ = n;
      if (v & 0x0040) {  // STRCNV: conversion completes at once
        madc_data_ = uint16_t((linein ? linein(v & 7) : 0x8000) & 0xFFF0);
        madc_ctrl_ |= 0x8080;
      }
      return true;
    }
    case 0x7963: {
      uint16_t n = uint16_t((as_ctrl_ & 0x9000) | (v & 0x4FE0));
      if (v & 0x8000) n &= 0x7FFF;  // ASIF write-1-clear
      as_ctrl_ = n;
      update_flag();
      return true;
    }
    case 0x7964: return true;
    default: return false;
  }
}

void GplAdc::auto_sample() {
  if (!running()) return;
  ++samples;
  const uint16_t s = mic ? mic() : 0x8000;
  if (count_ < 16) {
    fifo_[(head_ + count_++) & 15] = s;
  } else {
    ++overflows;
    as_ctrl_ |= 0x1000;                    // ASFOV
    if (as_ctrl_ & 0x0400) fifo_[(head_ + 15) & 15] = s;  // OVER: replace the last entry
  }
  update_flag();
}

}  // namespace furby
