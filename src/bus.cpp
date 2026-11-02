#include "furby/bus.h"

#include <algorithm>
#include <stdexcept>

namespace furby {

void Bus::map(uint32_t start, uint32_t length, BusDevice* dev, std::string name) {
  if (length == 0 || start + length - 1 > kPhysAddrMask)
    throw std::invalid_argument("bus region out of range: " + name);
  const uint32_t end = start + length - 1;
  for (const auto& r : regions_)
    if (start <= r.end && end >= r.start)
      throw std::invalid_argument("bus region overlaps " + r.name + ": " + name);
  regions_.push_back({start, end, dev, std::move(name)});
  last_ = nullptr;  // vector may have reallocated
  invalidate_fast();
}

const Bus::Region* Bus::find(uint32_t addr) const {
  if (last_ && addr >= last_->start && addr <= last_->end) return last_;
  for (const auto& r : regions_)
    if (addr >= r.start && addr <= r.end) return last_ = &r;
  return nullptr;
}

void Bus::invalidate_fast() {
  std::fill(fast_.begin(), fast_.end(), nullptr);
  std::fill(tried_.begin(), tried_.end(), 0);
}

void Bus::watch(uint32_t addr) {
  watched_.push_back(addr & kPhysAddrMask);
  invalidate_fast();
}

bool Bus::is_watched(uint32_t addr) const {
  for (uint32_t w : watched_)
    if (w == addr) return true;
  return false;
}

void Bus::try_fill(uint32_t page) {
  tried_[page] = 1;
  for (uint32_t w : watched_)
    if ((w >> kPageBits) == page) return;  // keep watched pages on the slow path
  const uint32_t start = page << kPageBits, end = start + kPageMask;
  const Region* r = find(start);
  if (r && r->start <= start && r->end >= end) fast_[page] = r->dev->direct(start - r->start, kPageMask + 1);
}

uint16_t Bus::read_slow(uint32_t addr) {
  if (!watched_.empty() && is_watched(addr)) {
    const Region* r = find(addr);
    const uint16_t v = r ? r->dev->read(addr - r->start) : 0;
    if (on_watch) on_watch(addr, false, v);
    return v;
  }
  const uint32_t page = addr >> kPageBits;
  if (!tried_[page]) {
    try_fill(page);
    if (fast_[page]) return fast_[page][addr & kPageMask];
  }
  if (const Region* r = find(addr)) return r->dev->read(addr - r->start);
  ++unmapped_;
  if (on_unmapped) on_unmapped({addr, false, 0});
  return 0;
}

void Bus::write_slow(uint32_t addr, uint16_t data) {
  if (!watched_.empty() && is_watched(addr)) {
    if (on_watch) on_watch(addr, true, data);
    if (const Region* r = find(addr)) r->dev->write(addr - r->start, data);
    return;
  }
  const uint32_t page = addr >> kPageBits;
  if (!tried_[page]) {
    try_fill(page);
    if (fast_[page]) {
      fast_[page][addr & kPageMask] = data;
      return;
    }
  }
  if (const Region* r = find(addr)) {
    r->dev->write(addr - r->start, data);
    return;
  }
  ++unmapped_;
  if (on_unmapped) on_unmapped({addr, true, data});
}

}  // namespace furby
