// nRF51822 <-> GPL162004A packet link, as seen from the GeneralPlus side.
//
// Inferred from the firmware disassembly (extracted/firmware/listing.asm), not from any
// document (no nRF firmware or link description is available):
//   * IOB11 = the nRF's chip select, active low (F_08E10A clears / F_08E0EC sets 0x7869 bit 11).
//     IOC11 = "data ready" input from the nRF (F_07F3C2 tests 0x7870 & 0x0800).
//   * Every chip-select session is full duplex (F_07F6CA): the GP shifts out its own packet
//     while it stores what comes back, then keeps clocking 0x00 until the incoming packet is
//     complete (F_07F4EB). A session where the GP only reads (F_07F3C2, after IOC11 went high)
//     sends a first byte of 0x00.
//   * Both directions start with L = packet length including L. Incoming L <= 1 means
//     "nothing for you"; L = 0 means "no answer": the GP resends the same packet, up to 40
//     times (F_07F73D). So an idle nRF must answer something non-zero; this model answers
//     0x01 (an empty packet) - inferred, the real value is unknown.
//   * nRF -> GP: [L] { [len][cmd][...] }...   len counts itself, <= 32 (F_059882); cmd 0..29
//     is dispatched through the far-pointer table at 0x09A3C7. cmd 0 carries a write to the
//     GeneralPlusWrite characteristic: [len][00][sub][app bytes...]; sub 0 is the normal path
//     (sets the debug menu's "connected" flag; dropped while 0x4FD7 != 0), sub 1 first resets
//     the link state (F_06A5CB), sub 2 copies the data elsewhere (F_07C1C4). The app byte
//     minus 0x10 indexes the table at 0x09A403 (0x10..0xFE), whose 47 handled entries match
//     bluefluff's GeneralPlusWrite command list (doc/generalplus.md).
//     cmd 5 carries 6 bytes (stored at 0x535D-0x5362, sets 0x534C); the GP includes them in
//     its ImHereSignal (F_05D5D3) and, while 0x534C is 0, sends request 03 instead of that
//     signal (F_05CF61). So request 03 = "give me your 6-byte ID", most likely the BLE device
//     address. This model answers it with record 5 + device_id (a placeholder; inferred).
//     Other cmds (1..29) update link state variables; their meaning is not known.
//   * GP -> nRF: [L][channel][data...]. Channel 0x00 = a GeneralPlusListen notification, data
//     = the app-visible bytes (e.g. 04 00 FE 04 answers FE with version 4, F_05E5FB; bluefluff
//     reports "FE 04"). Other channels (0x17 once after boot, 0x19 01 periodically...) are
//     requests to the nRF itself. Request 0D = power off: the firmware's shutdown
//     (F_0919C5, used by mode 1 = sleep, and test A21) stops sound, flushes storage, sends
//     request 13 with two bytes, then 0D, and retries 0D every second while it still runs;
//     so the nRF (always powered) is what cuts the GP's supply. This model calls
//     on_power_off for it (inferred). Other requests get no reaction.
#pragma once

#include <cstdint>
#include <deque>
#include <functional>
#include <vector>

#include "furby/spi_device.h"

namespace furby {

class NordicSpiLink : public SpiDevice {
 public:
  // Queue an nRF -> GP packet made of these records (each [len][cmd][...]); framed as [L][...].
  void queue_records(const std::vector<uint8_t>& records);
  // Queue a GeneralPlusWrite from the app (bluefluff format, e.g. {0x14, r, g, b}), wrapped
  // as record cmd 0 with the given sub-command. At most 29 bytes fit in one record.
  bool queue_app_write(const std::vector<uint8_t>& app_bytes, uint8_t sub = 0);
  // Queue a FileWrite packet from the app (DLC data, up to 29 bytes): record cmd 0, sub 2. The GP
  // packs the bytes into its file buffer at SDRAM word 0x140000 + count/2 and counts them in
  // 0x5399 (F_07C1C4); the 0x50 announce (fluff_ble.h) starts the transfer.
  bool queue_file_data(const uint8_t* data, size_t n);
  size_t queued() const { return tx_.size(); }
  bool data_ready() const { return !tx_.empty(); }

  void select(bool cs_low) override;
  uint8_t transfer(uint8_t mosi) override;

  // Called whenever data_ready() may have changed (drive IOC11 from it).
  std::function<void(bool)> on_ready_change;
  // Each complete GP -> nRF packet ([L][channel][data...], exactly L bytes).
  std::function<void(const std::vector<uint8_t>&)> on_gp_packet;
  std::function<void()> on_power_off;  // GP request 0D
  std::vector<std::vector<uint8_t>> gp_packets;  // kept for inspection
  uint8_t idle_reply = 0x01;  // first byte answered when the nRF has nothing queued (inferred)
  bool answer_requests = true;  // answer GP request 03 with record 5 (inferred, see above)
  uint8_t device_id[6] = {0xC0, 0xFB, 0x00, 0x00, 0x00, 0x01};  // placeholder, not a real Furby's
  uint64_t packets_delivered = 0, gp_truncated = 0;

 private:
  std::deque<std::vector<uint8_t>> tx_;
  size_t pos_ = 0;
  bool selected_ = false, delivering_ = false;
  std::vector<uint8_t> session_;
};

}  // namespace furby
