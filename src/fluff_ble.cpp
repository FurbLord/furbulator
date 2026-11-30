#include "furby/fluff_ble.h"

#include "furby/dlc_edit.h"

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
    case 0xDC:  // [DC][slot][status]: built by F_05DA1A; status from the 60/61/62 handlers (F_05A4A9 ...)
      if (p.size() >= 3) {
        static const char* const kSt[] = {"?", "loaded", "activated", "deactivated",
                                          "failed (Load: slot empty; Activate: nothing loaded)"};
        return "ReportDLC slot " + std::to_string(p[1]) + ": " + (p[2] <= 4 ? kSt[p[2]] : "?");
      }
      return "ReportDLC";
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

// ------------------------------------------------------------------ DlcInjector

namespace {
std::string hexb(uint8_t v) {
  char b[4];
  std::snprintf(b, sizeof b, "%02X", v);
  return b;
}
}  // namespace

void DlcInjector::say(const std::string& s) {
  log.push_back(s);
  if (on_log) on_log(s);
}

void DlcInjector::fail(const std::string& s) {
  say("failed: " + s);
  phase_ = Phase::Failed;
  wait_ = Wait::None;
}

void DlcInjector::cancel(const std::string& why) {
  if (busy()) fail(why);
}

bool DlcInjector::start(NordicSpiLink& link, std::vector<uint8_t> dlc, const std::string& name12, const Options& opt,
                        double now) {
  if (busy()) return false;
  log.clear();
  if (dlc.size() < 0x288 || dlc.size() > 0xFFFFFF) {
    phase_ = Phase::Failed;
    say("failed: not a DLC (or larger than the 24-bit size field)");
    return false;
  }
  dlc_ = std::move(dlc);
  name12_ = name12;
  opt_ = opt;
  firmware_ = (dlc_[0x20] | dlc_[0x21] << 8 | dlc_[0x22] << 16 | uint32_t(dlc_[0x23]) << 24) == 0xD0A6D55C;
  payload_ = 0;
  if (firmware_) {  // refuse before touching the Furby: a bad image would be staged and booted
    dlcedit::File f;
    std::string e;
    if (!dlcedit::read(dlc_, &f, &e) || !dlcedit::check_firmware_payload(f, &payload_, &e)) {
      phase_ = Phase::Failed;
      say("failed: firmware DLC refused before upload: " + e);
      return false;
    }
  }
  for (auto& sl : slots_) sl = Slot{};
  slot_ = -1;
  deletes_.clear();
  up_ = DlcUploader();
  say(std::string(firmware_ ? "firmware" : "content") + " DLC, " + std::to_string(dlc_.size()) + " bytes, as " + name12_);
  phase_ = Phase::Survey;
  send(link, {kGpSlotsInfo}, Wait::Slots, now);
  return true;
}

void DlcInjector::send(NordicSpiLink& link, Packet p, Wait w, double now) {
  got_ = false;
  reply_.clear();
  wait_ = w;
  deadline_ = now + opt_.step_timeout;
  link.queue_app_write(p);
}

bool DlcInjector::parse_slots(const Packet& p) {
  if (p.size() < 9) return false;
  const uint16_t filled = uint16_t(p[3] << 8 | p[4]), active = uint16_t(p[7] << 8 | p[8]);
  for (int i = 0; i < kSlots; ++i) {
    slots_[i].filled = (filled >> i) & 1;
    slots_[i].active = (active >> i) & 1;
    if (!slots_[i].filled) slots_[i] = Slot{};
  }
  return true;
}

void DlcInjector::on_listen(const Packet& p, double now) {
  if (phase_ == Phase::Uploading) up_.on_listen(p, now);
  if (p.empty() || got_) return;
  switch (wait_) {
    case Wait::Slots: got_ = p[0] == kGpSlotsInfo && p.size() >= 9; break;
    case Wait::SlotInfo: got_ = p[0] == kGpSlotInfo && p.size() >= 2 && p[1] == info_next_; break;
    case Wait::Dc: got_ = p[0] == 0xDC && p.size() >= 3 && (dc_slot_ < 0 || p[1] == dc_slot_); break;
    case Wait::Delete: got_ = p[0] == kGpDeleteSlot && p.size() >= 2; break;
    default: break;
  }
  if (got_) reply_ = p;
}

void DlcInjector::on_chip_reset(double now) {
  if (!busy()) return;
  if (phase_ == Phase::Activating && firmware_) {
    say("the Furby reset itself after activation (watchdog): the firmware DLC is staged as "
        "A:\\Downloads\\DLCCode.bin + Flags.bin");
    phase_ = Phase::Done;
    wait_ = Wait::None;
    return;
  }
  // e.g. deactivating an active firmware DLC resets the chip too (F_066292): let it boot, then go on
  say("the Furby reset (watchdog); waiting for it to boot again");
  if (wait_ == Wait::Dc) got_ = true, reply_ = {0xDC, uint8_t(dc_slot_ < 0 ? 0 : dc_slot_), 0x00};
  settle_until_ = now + 6.0;
}

std::string DlcInjector::status() const {
  switch (phase_) {
    case Phase::Idle: return "idle";
    case Phase::Survey: return "reading the slot table";
    case Phase::Clearing: return "making room";
    case Phase::Uploading: return "upload: " + up_.status();
    case Phase::Locating: return "checking the stored copy";
    case Phase::Loading: return "loading slot " + std::to_string(slot_);
    case Phase::Activating: return "activating slot " + std::to_string(slot_);
    case Phase::Done: return log.empty() ? "done" : "done: " + log.back();
    case Phase::Failed: return log.empty() ? "failed" : log.back();
  }
  return "";
}

void DlcInjector::pump(NordicSpiLink& link, double now) {
  if (!busy()) return;
  if (settle_until_ > now) return;
  if (phase_ == Phase::Uploading && wait_ == Wait::Upload) {
    up_.pump(link, now);
    if (up_.state() == DlcUploader::State::Done) {
      say("uploaded (" + up_.status() + ")");
      phase_ = Phase::Locating;
      send(link, {kGpSlotsInfo}, Wait::Slots, now);
    } else if (up_.state() == DlcUploader::State::Failed) {
      fail("upload " + up_.status() + (up_.status().find("24 01") != std::string::npos ? " (already exists)" : ""));
    } else if (now > deadline_) {
      fail("upload timed out: " + up_.status());
    }
    return;
  }
  if (wait_ == Wait::None) return next_step(link, now);
  if (wait_ == Wait::Settle) {
    if (now > deadline_) next_step(link, now);
    return;
  }
  if (!got_) {
    if (now > deadline_) fail("no reply from the Furby within " + std::to_string(int(opt_.step_timeout)) + " s (" + status() + ")");
    return;
  }
  next_step(link, now);
}

void DlcInjector::next_step(NordicSpiLink& link, double now) {
  const Packet r = reply_;
  const Wait w = wait_;
  wait_ = Wait::None;
  got_ = false;
  auto ask_next_info = [&]() {  // 73 for the next filled slot from info_next_, false when all done
    while (info_next_ < kSlots && !slots_[info_next_].filled) ++info_next_;
    if (info_next_ >= kSlots) return false;
    send(link, {kGpSlotInfo, uint8_t(info_next_)}, Wait::SlotInfo, now);
    return true;
  };
  auto parse_info = [&](const Packet& p) {
    Slot& sl = slots_[p[1]];
    sl.info = true;
    if (p.size() >= 13) {
      sl.name.assign(p.begin() + 2, p.begin() + 10);
      sl.length = uint32_t(p[10] << 16 | p[11] << 8 | p[12]);
    }
    if (p.size() >= 17) sl.adler = uint32_t(p[13]) << 24 | uint32_t(p[14]) << 16 | uint32_t(p[15]) << 8 | p[16];
  };
  const std::string name8 = name12_.substr(0, 8);  // what 73 reports: the announced name's first 8 bytes

  switch (phase_) {
    case Phase::Survey:
      if (w == Wait::Slots) {
        parse_slots(r);
        info_next_ = 0;
        if (ask_next_info()) return;
      } else if (w == Wait::SlotInfo) {
        parse_info(r);
        ++info_next_;
        if (ask_next_info()) return;
      }
      {
        std::string t = "slots:";
        bool any = false;
        for (int i = 0; i < kSlots; ++i)
          if (slots_[i].filled) {
            any = true;
            t += " " + std::to_string(i) + "=" + (slots_[i].name.empty() ? "?" : slots_[i].name) + (slots_[i].active ? "(active)" : "");
          }
        say(any ? t : "slots: all empty");
      }
      // plan the clean-up
      deletes_.clear();
      if (opt_.make_room) {
        for (int i = 0; i < kSlots; ++i)
          if (slots_[i].filled && slots_[i].name == name8) deletes_.push_back(i);
        bool room = false;
        for (int i = 0; i < kSlots; ++i)
          room |= !slots_[i].filled && slot_capacity(i) >= dlc_.size();
        for (int i : deletes_) room |= slot_capacity(i) >= dlc_.size();
        if (!room) {
          int best = -1;
          for (int i = kSlots - 1; i >= 0; --i)  // smallest slots are the highest numbers
            if (slots_[i].filled && slot_capacity(i) >= dlc_.size() &&
                std::find(deletes_.begin(), deletes_.end(), i) == deletes_.end() &&
                (best < 0 || slot_capacity(i) < slot_capacity(best) || (slots_[best].active && !slots_[i].active)))
              best = i;
          if (best < 0) return fail("no slot can hold " + std::to_string(dlc_.size()) + " bytes (2 MB at most)");
          say("no empty slot is big enough: deleting slot " + std::to_string(best) + " (" + slots_[best].name + ")");
          deletes_.push_back(best);
        }
      }
      phase_ = Phase::Clearing;
      info_next_ = -1;  // next: deactivations
      [[fallthrough]];
    case Phase::Clearing: {
      if (w == Wait::Dc) {
        say("deactivated slot " + std::to_string(r[1]) + (r.size() > 2 && r[2] == 4 ? " (Furby said failed)" : ""));
        slots_[r[1]].active = false;
      } else if (w == Wait::Delete) {
        say("deleted slot " + std::to_string(r[1]));
        slots_[r[1]] = Slot{};
      }
      if (opt_.make_room)
        for (int i = 0; i < kSlots; ++i)
          if (slots_[i].filled && slots_[i].active) {
            say("deactivating slot " + std::to_string(i) + " (" + slots_[i].name + ") so its files leave A:\\Downloads");
            dc_slot_ = i;
            return send(link, {kGpDeactivateDlc, uint8_t(i)}, Wait::Dc, now);
          }
      for (size_t k = 0; k < deletes_.size(); ++k)
        if (slots_[deletes_[k]].filled) {
          const int i = deletes_[k];
          say("deleting slot " + std::to_string(i) + " (" + slots_[i].name + ")");
          return send(link, {kGpDeleteSlot, uint8_t(i)}, Wait::Delete, now);
        }
      phase_ = Phase::Uploading;
      filled_before_ = 0;
      for (int i = 0; i < kSlots; ++i) filled_before_ |= uint16_t(slots_[i].filled) << i;
      if (!up_.start(link, dlc_, name12_, 0x02, opt_.fast, now)) return fail("cannot start the upload");
      say("uploading");
      wait_ = Wait::Upload;
      deadline_ = now + opt_.step_timeout + (opt_.fast ? double(dlc_.size()) / 20000.0 : double(dlc_.size()) / 3000.0);
      return;
    }
    case Phase::Locating:
      if (w == Wait::Slots) {
        const uint16_t filled = uint16_t(r[3] << 8 | r[4]);
        parse_slots(r);
        const uint16_t added = filled & ~filled_before_;
        slot_ = -1;
        for (int i = 0; i < kSlots; ++i)
          if (added >> i & 1) slot_ = i;
        if (slot_ < 0) return fail("the upload finished but no slot became filled");
        info_next_ = slot_;
        send(link, {kGpSlotInfo, uint8_t(slot_)}, Wait::SlotInfo, now);
        // The Furby checksums the whole stored file before it answers (Adler-32): ~22 s for a 1.9 MB DLC
        // on the emulated firmware, so allow time in proportion to the size.
        deadline_ = now + opt_.step_timeout + double(dlc_.size()) / 40000.0;
        return;
      }
      if (w == Wait::SlotInfo) {
        parse_info(r);
        const Slot& sl = slots_[slot_];
        if (sl.length != dlc_.size())
          return fail("slot " + std::to_string(slot_) + " holds " + std::to_string(sl.length) + " bytes, sent " + std::to_string(dlc_.size()));
        const uint32_t want = dlcedit::adler32(dlc_);
        char b[160];
        if (sl.adler == 0) std::snprintf(b, sizeof b, "stored in slot %d (%s, %u bytes; the Furby reported no checksum)", slot_, sl.name.c_str(), sl.length);
        else if (sl.adler == want) std::snprintf(b, sizeof b, "stored in slot %d (%s, %u bytes, Adler-32 %08X matches)", slot_, sl.name.c_str(), sl.length, sl.adler);
        else return fail("slot checksum " + hexb(uint8_t(sl.adler >> 24)) + "... doesn't match the file");
        say(b);
        if (!opt_.activate) {
          phase_ = Phase::Done;
          say("not loading (activation off)");
          return;
        }
        phase_ = Phase::Loading;
        dc_slot_ = slot_;
        say("loading (60 " + hexb(uint8_t(slot_)) + ")");
        return send(link, {kGpLoadDlc, uint8_t(slot_)}, Wait::Dc, now);
      }
      return;
    case Phase::Loading:
      if (r.size() < 3 || r[2] != 0x01)
        return fail("load: DC " + hexb(r[1]) + " " + hexb(r.size() > 2 ? r[2] : 0) +
                    " (a load copies the DLC to A:\\Downloads: the file system may be full)");
      say("loaded");
      if (firmware_) {
        std::string why;
        if (opt_.check_staged) {
          if (!opt_.check_staged(payload_, &why))
            return fail("the Furby said loaded, but A:\\Downloads\\DLCCode.bin is incomplete (" + why +
                        "): not activating. Free space on the Furby (deactivate or delete other DLCs) and retry");
          say("staged copy checked: A:\\Downloads\\DLCCode.bin has all " + std::to_string(payload_) + " bytes");
        } else {
          say("note: the Furby's load reply doesn't say whether the copy fitted; it can't be checked over Bluetooth");
        }
      }
      phase_ = Phase::Activating;
      dc_slot_ = slot_;
      say("activating (61)");
      return send(link, {kGpActivateDlc}, Wait::Dc, now);
    case Phase::Activating:
      if (w == Wait::Dc) {
        if (r.size() < 3 || r[2] != 0x02) return fail("activate: DC " + hexb(r[1]) + " " + hexb(r.size() > 2 ? r[2] : 0));
        if (firmware_) {
          say("activated: a firmware DLC makes the Furby reset now");
          wait_ = Wait::Settle;  // finished by on_chip_reset(), or by the timeout below
          deadline_ = now + 5.0;
          got_ = false;
          return;
        }
        return send(link, {kGpSlotsInfo}, Wait::Slots, now);
      }
      if (w == Wait::Settle) {
        phase_ = Phase::Done;
        say("activated (no reset seen within 5 s)");
        return;
      }
      if (w == Wait::Slots) {
        parse_slots(r);
        if (!slots_[slot_].active) return fail("slot " + std::to_string(slot_) + " isn't active after 61");
        phase_ = Phase::Done;
        say("active in slot " + std::to_string(slot_) + ": its actions play through input 75");
      }
      return;
    default: return;
  }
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
