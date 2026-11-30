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

// Automatic DLC injection: everything between "here is a .dlc" and "it is active", as the app does
// it (furby-web-bluetooth fetchAndUploadDLC, bluefluff doc/flashdlc.md), with the slot housekeeping
// done for you:
//   1. survey: 72 (slot bitmaps: [3..4] filled, [7..8] active, big-endian) and 73 NN for each filled
//      slot (name[8] at 2, length[3] at 10, Adler-32 at 13);
//   2. make room: deactivate the active DLC (62 NN; that deletes its files from A:\Downloads, which a
//      load needs room for), delete slots holding a DLC of the same name (74 NN) and, if no empty slot
//      is big enough, the smallest other filled slot that is (slots 0-1 hold 2 MB, 2-7 1 MB, 8-13 512 KB:
//      the T2000k / A1000k / A500k files of A:\Slots);
//   3. upload (DlcUploader);
//   4. find the slot that became filled (72) and check it (73: length, and Adler-32 when the Furby
//      reports one);
//   5. load (60 NN, wait DC NN 01) and activate (61, wait DC NN 02).
// A firmware DLC resets the chip after activation (watchdog, gpl_watchdog.h): call on_chip_reset();
// that ends the injection. Feed every GeneralPlusListen notification to on_listen() and call pump()
// regularly with the emulated time.
class DlcInjector {
 public:
  enum class Phase { Idle, Survey, Clearing, Uploading, Locating, Loading, Activating, Done, Failed };
  struct Options {
    bool fast = true;            // DlcUploader fast mode
    bool activate = true;        // load + activate after the upload
    bool make_room = true;       // deactivate / delete as described above
    double step_timeout = 20.0;  // seconds to wait for each reply
    // Firmware DLCs: the stock load handler (60 NN) replies DC NN 01 whether or not the copy to
    // A:\Downloads\DLCCode.bin worked (a full file system leaves a short or empty file), and
    // activating then stages that broken image. Where the NAND can be read (the emulator), set this:
    // called after "loaded" with the payload size, it says whether DLCCode.bin really has it; false
    // stops before 61. Over a real Bluetooth link there is no way to check, and the log says so.
    std::function<bool(uint32_t payload_size, std::string* why)> check_staged;
  };
  struct Slot {
    bool filled = false, active = false, info = false;
    std::string name;  // 8 characters (the announced name without ".DLC")
    uint32_t length = 0, adler = 0;
  };
  static constexpr int kSlots = 14;
  static uint32_t slot_capacity(int slot) { return slot < 2 ? 2u << 20 : slot < 8 ? 1u << 20 : 1u << 19; }

  bool start(NordicSpiLink& link, std::vector<uint8_t> dlc, const std::string& name12, const Options& opt, double now);
  void on_listen(const Packet& p, double now);
  void on_chip_reset(double now);
  void pump(NordicSpiLink& link, double now);
  void cancel(const std::string& why);

  Phase phase() const { return phase_; }
  bool busy() const { return phase_ != Phase::Idle && phase_ != Phase::Done && phase_ != Phase::Failed; }
  int slot() const { return slot_; }
  bool firmware() const { return firmware_; }
  const Slot& slot_info(int i) const { return slots_[i]; }
  const DlcUploader& uploader() const { return up_; }
  std::string status() const;
  std::vector<std::string> log;  // one line per step, newest last
  std::function<void(const std::string&)> on_log;

 private:
  enum class Wait { None, Slots, SlotInfo, Dc, Delete, Upload, Settle };
  void say(const std::string& s);
  void fail(const std::string& s);
  void send(NordicSpiLink& link, Packet p, Wait w, double now);
  void next_step(NordicSpiLink& link, double now);
  bool parse_slots(const Packet& p);

  Phase phase_ = Phase::Idle;
  Options opt_;
  std::vector<uint8_t> dlc_;
  std::string name12_;
  bool firmware_ = false;
  uint32_t payload_ = 0;  // firmware DLC: size of its DLCCode.bin section
  Slot slots_[kSlots];
  uint16_t filled_before_ = 0;
  int info_next_ = 0, slot_ = -1;
  int dc_slot_ = -1;
  uint8_t dc_want_ = 0;
  std::vector<int> deletes_;
  Wait wait_ = Wait::None;
  double deadline_ = 0, settle_until_ = 0;
  bool got_ = false;  // the awaited reply arrived
  Packet reply_;
  DlcUploader up_;
};

// Helpers that build documented GeneralPlusWrite packets.
Packet gp_antenna_color(uint8_t r, uint8_t g, uint8_t b);
Packet gp_trigger_specific(uint8_t input, uint8_t index, uint8_t subindex, uint8_t specific);
Packet gp_announce_dlc(uint32_t size, uint8_t slot, const std::string& filename12);

}  // namespace furby::ble
