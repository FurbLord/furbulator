#include "furby/nordic_spi_link.h"

namespace furby {

void NordicSpiLink::queue_records(const std::vector<uint8_t>& records) {
  std::vector<uint8_t> pkt;
  pkt.push_back(uint8_t(records.size() + 1));
  pkt.insert(pkt.end(), records.begin(), records.end());
  const bool was = data_ready();
  tx_.push_back(pkt);
  if (!was && on_ready_change) on_ready_change(true);
}

bool NordicSpiLink::queue_app_write(const std::vector<uint8_t>& app_bytes, uint8_t sub) {
  if (app_bytes.empty() || app_bytes.size() > 29) return false;  // record length <= 32
  std::vector<uint8_t> rec = {uint8_t(app_bytes.size() + 3), 0x00, sub};
  rec.insert(rec.end(), app_bytes.begin(), app_bytes.end());
  queue_records(rec);
  return true;
}

bool NordicSpiLink::queue_file_data(const uint8_t* data, size_t n) {
  if (!n || n > 29) return false;
  std::vector<uint8_t> rec = {uint8_t(n + 3), 0x00, 0x02};
  rec.insert(rec.end(), data, data + n);
  queue_records(rec);
  return true;
}

void NordicSpiLink::select(bool cs_low) {
  if (cs_low && !selected_) {
    selected_ = true;
    pos_ = 0;
    delivering_ = !tx_.empty();
    session_.clear();
  } else if (!cs_low && selected_) {
    selected_ = false;
    if (delivering_ && pos_ >= tx_.front().size()) {
      tx_.pop_front();
      ++packets_delivered;
      if (tx_.empty() && on_ready_change) on_ready_change(false);
    }
    if (!session_.empty() && session_[0] != 0) {  // the GP sent a packet of its own
      if (session_.size() >= session_[0]) {
        std::vector<uint8_t> pkt(session_.begin(), session_.begin() + session_[0]);
        gp_packets.push_back(pkt);
        if (on_gp_packet) on_gp_packet(pkt);
        if (pkt.size() == 2 && pkt[1] == 0x0D && on_power_off) on_power_off();  // power off (inferred)
        if (answer_requests && pkt.size() == 2 && pkt[1] == 0x03)  // "send your ID" -> record 5
          queue_records({0x08, 0x05, device_id[0], device_id[1], device_id[2], device_id[3], device_id[4],
                         device_id[5]});
      } else {
        ++gp_truncated;
      }
    }
  }
}

uint8_t NordicSpiLink::transfer(uint8_t mosi) {
  if (!selected_) return 0;
  session_.push_back(mosi);
  const size_t i = pos_++;
  if (delivering_) {
    const auto& pkt = tx_.front();
    return i < pkt.size() ? pkt[i] : 0x00;
  }
  return i == 0 ? idle_reply : 0x00;
}

}  // namespace furby
