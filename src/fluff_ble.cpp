#include "furby/fluff_ble.h"

#include <algorithm>
#include <cstdio>

namespace furby::ble {

Packet NordicBridge::nordic_write(const Packet& p) {
  if (p.empty()) return {};
  switch (p[0]) {
    case 0x01:  // get firmware version
      return {0x01, firmware_version[0], firmware_version[1], firmware_version[2], firmware_version[3]};
    case 0x03:  // power report ("always answers 0x00")
      return {0x03, 0x00};
    case 0x04:  // comm test: echo the inverse of the two parameter bytes
      if (p.size() < 3) return {};
      return {0x04, uint8_t(~p[1]), uint8_t(~p[2])};
    case 0x09:  // 01:00 enable / 00:00 disable FileWrite packet ACKs
      if (p.size() >= 2) acks_ = p[1] == 0x01;
      return {};
    default:
      return {};  // 0x06, 0x07, 0x08, 0x0e: behaviour not documented
  }
}

std::string describe_gp_write(const Packet& p) {
  if (p.empty()) return "";
  switch (p[0]) {
    case 0x10: return "trigger action by input";
    case 0x11: return "trigger action by index";
    case 0x12: return "trigger action by subindex";
    case 0x13: return "trigger specific action";
    case 0x14: return "set antenna colour";
    case 0x20: return "FurbyMessage";
    case 0x24: return "set moodmeter";
    case 0x31: return "set notifications";
    case 0x46: return "cancel sequence?";
    case 0x50: return "announce DLC upload";
    case 0x60: return "load DLC";
    case 0x61: return "activate loaded DLC";
    case 0x62: return "deactivate DLC";
    case 0x72: return "get slots info";
    case 0x73: return "get slot info";
    case 0x74: return "delete slot";
    case 0xBC: return "BodyCam";
    case 0xCD: return "LCD eyes on/off";
    case 0xDB: return "cycle LCD debug menu";
    case 0xFE: return "get GP firmware version";
    default: return "";
  }
}

std::string describe_gp_listen(const Packet& p) {
  if (p.empty()) return "";
  static const char* const kMsg[] = {
      "", "EnteredNamingMode", "ExitedNamingMode", "FurbyNamed", "EnteredAppMode", "ExitedAppMode",
      "ResponsePlayed", "SpeechPlaying", "SlaveAck", "", "MaskAdded", "MaskRemoved", "SequencePlaying",
      "SequenceCancelled", "SequenceEnded", "SequenceInputOutOfRange", "SequenceIndexOutOfRange",
      "SequenceSubIndexOutOfRange", "SequenceSpecificOutOfRange", "SleepMaskAdded", "SleepMaskRemoved",
      "BodyCamOn", "BodyCamOff", "LcdEyesOn", "LcdEyesOff", "GroupNotActive", "TimedGroupSet",
      "CustomNotificationSet"};
  static const char* const kFt[] = {"", "FileAlreadyExists", "ReadyToReceive", "FileTransferTimeout",
                                    "ReadyToAppend", "FileReceivedOk", "FileReceivedErr"};
  switch (p[0]) {
    case 0x20:
      if (p.size() >= 2 && p[1] < sizeof(kMsg) / sizeof(kMsg[0]) && kMsg[p[1]][0])
        return std::string("FurbyMessage ") + kMsg[p[1]];
      return "FurbyMessage";
    case 0x21: return "antenna/sensor/movement status";
    case 0x22: return "ImHereSignal";
    case 0x23: return "CurrentMode";
    case 0x24:
      if (p.size() >= 2 && p[1] >= 1 && p[1] <= 6) return std::string("FileTransferMode ") + kFt[p[1]];
      return "FileTransferMode";
    case 0x25: return "Language";
    case 0x26: return "FurbiesMet";
    case 0x54: return "GotFileSize";
    case 0x55: return "GotFileChecksum";
    case 0x72: return "SlotsInfo";
    case 0x73: return "GotSlotInfoByIndex";
    case 0x74: return "GotDeleteSlotByIndex";
    case 0xDC: return "ReportDLC";
    case 0xFE: return "GPLFirmwareVersion";
    default: return "";
  }
}

std::string format_gp_link_packet(const Packet& pkt) {
  auto hex = [](const uint8_t* b, const uint8_t* e) {
    std::string s;
    char t[4];
    for (; b < e; ++b) {
      std::snprintf(t, sizeof t, "%s%02X", s.empty() ? "" : " ", *b);
      s += t;
    }
    return s;
  };
  if (pkt.size() < 2) return "GP->nRF (empty)";
  const Packet data(pkt.begin() + 2, pkt.end());
  if (pkt[1] == 0x00) {
    const std::string name = describe_gp_listen(data);
    return "GeneralPlusListen: " + hex(data.data(), data.data() + data.size()) +
           (name.empty() ? "" : " (" + name + ")");
  }
  char h[32];
  std::snprintf(h, sizeof h, "nRF request %02X:", pkt[1]);
  return h + (data.empty() ? std::string(" -") : " " + hex(data.data(), data.data() + data.size()));
}

bool is_static_glitch_command(const Packet& p) {
  return p.size() >= 6 && p[0] == kGpTriggerSpecific && p[2] == 0x21 && p[5] > 128;
}

bool parse_hex_bytes(const std::string& s, Packet* out) {
  out->clear();
  int hi = -1;
  for (char c : s) {
    int v;
    if (c >= '0' && c <= '9') v = c - '0';
    else if (c >= 'a' && c <= 'f') v = c - 'a' + 10;
    else if (c >= 'A' && c <= 'F') v = c - 'A' + 10;
    else if (c == ' ' || c == ':' || c == ',' || c == '\t') {
      if (hi >= 0) return false;  // odd number of digits in a group
      continue;
    } else {
      return false;
    }
    if (hi < 0) hi = v;
    else { out->push_back(uint8_t(hi << 4 | v)); hi = -1; }
  }
  return hi < 0 && !out->empty();
}

bool DlcUploader::start(NordicSpiLink& link, std::vector<uint8_t> file, const std::string& name12, uint8_t slot,
                        bool fast, double now) {
  if (file.empty() || file.size() > 0xFFFFFF) return false;
  file_ = std::move(file);
  pos_ = 0;
  fast_ = fast;
  started_ = now;
  result_ = 0;
  state_ = State::Announced;
  return link.queue_app_write(gp_announce_dlc(uint32_t(file_.size()), slot, name12));
}

void DlcUploader::on_listen(const Packet& p, double now) {
  if (p.size() < 2 || p[0] != 0x24) return;  // FileTransferMode
  if (p[1] == kFtReadyToReceive && state_ == State::Announced) {
    state_ = State::Sending;
    next_ = now;
  } else if (p[1] == kFtReceivedOk && (state_ == State::Sending || state_ == State::WaitingResult)) {
    state_ = State::Done;
    finished_ = now;
    result_ = p[1];
  } else if ((p[1] == kFtReceivedErr || p[1] == kFtAlreadyExists || p[1] == kFtTimeout) && state_ != State::Idle &&
             state_ != State::Done) {
    state_ = State::Failed;
    finished_ = now;
    result_ = p[1];
  }
}

void DlcUploader::pump(NordicSpiLink& link, double now) {
  if (state_ != State::Sending) return;
  while (pos_ < file_.size()) {
    if (fast_ ? link.queued() >= 4 : now < next_) return;
    const size_t n = std::min<size_t>(20, file_.size() - pos_);
    link.queue_file_data(file_.data() + pos_, n);
    pos_ += n;
    next_ += 0.005;
  }
  state_ = State::WaitingResult;
}

std::string DlcUploader::status() const {
  char b[160];
  const double pct = file_.empty() ? 0 : 100.0 * double(pos_) / double(file_.size());
  switch (state_) {
    case State::Idle: return "idle";
    case State::Announced: return "announced (50), waiting for 24 02 ReadyToReceive";
    case State::Sending: std::snprintf(b, sizeof b, "sending %zu / %zu bytes (%.0f%%)", pos_, file_.size(), pct); return b;
    case State::WaitingResult: return "all data sent, waiting for 24 05 FileReceivedOk";
    case State::Done: std::snprintf(b, sizeof b, "done: 24 05 FileReceivedOk after %.1f s", finished_ - started_); return b;
    case State::Failed: std::snprintf(b, sizeof b, "failed: 24 %02X after %zu bytes", result_, pos_); return b;
  }
  return "";
}

Packet gp_antenna_color(uint8_t r, uint8_t g, uint8_t b) { return {kGpAntennaColor, r, g, b}; }

Packet gp_trigger_specific(uint8_t input, uint8_t index, uint8_t subindex, uint8_t specific) {
  return {kGpTriggerSpecific, 0x00, input, index, subindex, specific};
}

// 0x50 as sent by fluffd (fluffd/fluffaction.js, which flashes DLCs successfully):
// 50 00 size[3, big-endian] slot filename[12] 00 00. (doc/generalplus.md lists
// the 00 after the size; the working implementation puts it before.)
Packet gp_announce_dlc(uint32_t size, uint8_t slot, const std::string& name) {
  Packet p = {kGpAnnounceDlc, 0x00, uint8_t(size >> 16), uint8_t(size >> 8), uint8_t(size), slot};
  for (size_t i = 0; i < 12; ++i) p.push_back(i < name.size() ? uint8_t(name[i]) : 0);
  p.push_back(0);
  p.push_back(0);
  return p;
}

}  // namespace furby::ble
