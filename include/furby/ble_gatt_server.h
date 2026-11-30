// Real Bluetooth LE for the emulated Furby: a GATT server on the host's Bluetooth adapter
// (Linux, BlueZ over D-Bus via GIO), so the official app, bluefluff or the furby-web-bluetooth page
// can connect to the emulator as if it were a Furby Connect.
//
// What it exposes (bluefluff doc/bluetooth.md): the "Fluff" service dab91435-... with
// GeneralPlusListen (read/notify), GeneralPlusWrite (read/write), NordicListen (read/notify),
// NordicWrite (read/write), F2FListen/F2FWrite, RSSIListen and FileWrite (write, also without
// response), advertised with the local name "Furby" and the Fluff service UUID (both clients in the
// dataset look for the name "Furby"). Generic Access / Device Information come from BlueZ itself; the
// Nordic DFU service is not exposed.
//
// Threading: the server runs its own GLib main loop on a background thread. Writes from the client
// are queued; the emulator thread collects them with drain() and passes them on (GeneralPlusWrite ->
// NordicSpiLink::queue_app_write, FileWrite -> queue_file_data, NordicWrite -> NordicBridge). The
// emulator thread sends notifications with notify(); they are delivered from the BLE thread.
//
// Requires BlueZ 5.4x+ with a controller that supports the LE peripheral role. Built only when GIO
// (gio-2.0) is available; elsewhere available() is false.
#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace furby::ble {

class GattServer {
 public:
  enum class Char { GeneralPlusListen, GeneralPlusWrite, NordicListen, NordicWrite, F2FListen, F2FWrite, RSSIListen, FileWrite };
  struct Event {
    enum Kind { Write, Subscribed, Unsubscribed } kind;
    Char ch;
    std::vector<uint8_t> data;
  };

  GattServer();
  ~GattServer();
  GattServer(const GattServer&) = delete;
  GattServer& operator=(const GattServer&) = delete;

  static bool available();  // built with BlueZ support
  // adapter: "hci0" or "" (the first adapter). Blocks until registered or failed (a few seconds).
  bool start(const std::string& adapter, const std::string& name, std::string* err);
  void stop();
  bool running() const;
  std::string status() const;  // e.g. "advertising as Furby on hci0 (00:AA:...), 1 subscription"

  std::vector<Event> drain();                                  // client writes since the last call
  void notify(Char ch, const std::vector<uint8_t>& value);     // GeneralPlusListen / NordicListen ...

  struct Impl;

 private:
  std::unique_ptr<Impl> impl_;
};

const char* char_name(GattServer::Char c);

}  // namespace furby::ble
