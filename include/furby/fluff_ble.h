// Furby Connect Bluetooth LE interface (nRF51822 side).
// Source: Jeija/bluefluff doc/bluetooth.md, doc/nordic.md, doc/generalplus.md
// (datasets/bluefluff/doc), UUIDs cross-checked with furby-web-bluetooth.
//
// Provided:
//   * GATT table (services / characteristics / UUIDs)
//   * NordicBridge: high-level model of the documented NordicWrite commands
//     (0x01 firmware version, 0x03 power report, 0x04 comm test, 0x09 packet
//     ACK enable). Undocumented commands get no response.
//   * GeneralPlusWrite / FileWrite traffic is forwarded unchanged to callbacks.
//     The GP side is the real firmware; the nRF51822 <-> GPL162004A link that carries
//     these bytes is inferred from it (nordic_spi_link.h).
//   * describe_gp_write / describe_gp_listen: bluefluff's names for the bytes.
#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

#include "furby/nordic_spi_link.h"

namespace furby::ble {

using Packet = std::vector<uint8_t>;

struct Characteristic {
  const char* name;
  const char* uuid;
  const char* props;
};

inline constexpr const char* kFluffService = "dab91435-b5a1-e29c-b041-bcd562613bde";
inline constexpr const char* kDfuService = "00001530-1212-efde-1523-785feabcd123";
inline constexpr Characteristic kFluffChars[] = {
    {"GeneralPlusListen", "dab91382-b5a1-e29c-b041-bcd562613bde", "R/notify"},
    {"GeneralPlusWrite", "dab91383-b5a1-e29c-b041-bcd562613bde", "R/W"},
    {"NordicListen", "dab90756-b5a1-e29c-b041-bcd562613bde", "R/notify"},
    {"NordicWrite", "dab90757-b5a1-e29c-b041-bcd562613bde", "R/W"},
    {"F2FListen", "dab91440-b5a1-e29c-b041-bcd562613bde", "R/notify"},
    {"F2FWrite", "dab91441-b5a1-e29c-b041-bcd562613bde", "R/W"},
    {"RSSIListen", "dab90755-b5a1-e29c-b041-bcd562613bde", "R/notify"},
    {"FileWrite", "dab90758-b5a1-e29c-b041-bcd562613bde", "R/W"},
};
inline constexpr Characteristic kDfuChars[] = {
    {"DFUPacket", "00001532-1212-efde-1523-785feabcd123", "W"},
    {"DFUControl", "00001531-1212-efde-1523-785feabcd123", "W/notify"},
    {"DFU?", "00001534-1212-efde-1523-785feabcd123", "R"},
};

// GeneralPlusWrite command IDs with documented meaning (doc/generalplus.md).
enum GpCommand : uint8_t {
  kGpTriggerInput = 0x10, kGpTriggerIndex = 0x11, kGpTriggerSubindex = 0x12, kGpTriggerSpecific = 0x13,
  kGpAntennaColor = 0x14, kGpFurbyMessage = 0x20, kGpMoodMeter = 0x24, kGpAnnounceDlc = 0x50,
  kGpLoadDlc = 0x60, kGpActivateDlc = 0x61, kGpDeactivateDlc = 0x62, kGpSlotsInfo = 0x72,
  kGpSlotInfo = 0x73, kGpDeleteSlot = 0x74, kGpDebugMenu = 0xDB, kGpFirmwareVersion = 0xFE,
};

// GeneralPlusListen FileTransferMode values (0x24 xx).
enum FileTransferMode : uint8_t {
  kFtAlreadyExists = 0x01, kFtReadyToReceive = 0x02, kFtTimeout = 0x03,
  kFtReadyToAppend = 0x04, kFtReceivedOk = 0x05, kFtReceivedErr = 0x06,
};

class NordicBridge {
 public:
  // Value reported by command 0x01 (bluefluff observed 0x19 00 00 00).
  uint8_t firmware_version[4] = {0x19, 0x00, 0x00, 0x00};

  // NordicWrite -> optional NordicListen notification.
  Packet nordic_write(const Packet& p);
  bool packet_acks_enabled() const { return acks_; }

  // Characteristic writes destined for the GeneralPlus SoC.
  std::function<void(const Packet&)> on_generalplus_write;
  std::function<void(const Packet&)> on_file_write;
  void generalplus_write(const Packet& p) { if (on_generalplus_write) on_generalplus_write(p); }
  void file_write(const Packet& p) { if (on_file_write) on_file_write(p); }

 private:
  bool acks_ = false;
};

// bluefluff's name for a GeneralPlusWrite command / GeneralPlusListen notification
// (doc/generalplus.md), or "" if it has none.
std::string describe_gp_write(const Packet& p);
std::string describe_gp_listen(const Packet& p);
// One GP -> nRF link packet ([L][channel][data...]) as a log line, e.g.
// "GeneralPlusListen: FE 04 (GPLFirmwareVersion)" or "nRF request 19: 01".
std::string format_gp_link_packet(const Packet& pkt);
// True for a GeneralPlusWrite that triggers the "static glitch": 13 00 21 <index> <subindex>
// <specific> with specific > 128. Input 33 (0x21, speaking names) skips the firmware's range-checked
// action lookup and adds the specific to the name clip base unchecked (handler 0x059ED0, 0x06FDF1),
// so a specific past the 129 names plays a wrong clip and leaves the sequence player walking a junk
// pointer (no SequenceEnded; bluefluff: "DO NOT GO ABOVE 128, furby will loop glitch, 131 is a hard
// crash"). Other trigger commands (10-12, 40-43) go through the range check.
bool is_static_glitch_command(const Packet& p);
// Parses "14 FF 00 00", "14FF0000" or "14:ff:00:00" (false on bad input).
bool parse_hex_bytes(const std::string& s, Packet* out);

// A scripted app uploading a DLC file the way fluffd does (bluefluff doc/flashdlc.md):
// GeneralPlusWrite 50 00 size[3] slot name[12] 00 00, wait for GeneralPlusListen 24 02
// (ReadyToReceive), send the file in 20-byte FileWrite packets, wait for 24 05 (FileReceivedOk) or
// 24 06/01/03 (error, already exists, timeout). Feed it every GeneralPlusListen notification and
// call pump() regularly with the emulated time.
class DlcUploader {
 public:
  enum class State { Idle, Announced, Sending, WaitingResult, Done, Failed };
  // fast = keep the link queue topped up (as fast as the firmware takes packets) instead of one
  // 20-byte packet every 5 ms like fluffd (~4 kB/s, about what a real BLE link manages).
  bool start(NordicSpiLink& link, std::vector<uint8_t> file, const std::string& name12, uint8_t slot, bool fast,
             double now);
  void on_listen(const Packet& p, double now);
  void pump(NordicSpiLink& link, double now);
  State state() const { return state_; }
  size_t sent() const { return pos_; }
  size_t size() const { return file_.size(); }
  std::string status() const;

 private:
  State state_ = State::Idle;
  std::vector<uint8_t> file_;
  size_t pos_ = 0;
  bool fast_ = false;
  double next_ = 0, started_ = 0, finished_ = 0;
  uint8_t result_ = 0;
};

// Helpers that build documented GeneralPlusWrite packets.
Packet gp_antenna_color(uint8_t r, uint8_t g, uint8_t b);
Packet gp_trigger_specific(uint8_t input, uint8_t index, uint8_t subindex, uint8_t specific);
Packet gp_announce_dlc(uint32_t size, uint8_t slot, const std::string& filename12);

}  // namespace furby::ble
