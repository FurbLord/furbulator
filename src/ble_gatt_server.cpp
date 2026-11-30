#include "furby/ble_gatt_server.h"

#include <chrono>
#include <condition_variable>
#include <deque>
#include <mutex>
#include <thread>

#ifdef FURBULATOR_HAVE_BLUEZ
#include <gio/gio.h>
#endif

namespace furby::ble {

const char* char_name(GattServer::Char c) {
  switch (c) {
    case GattServer::Char::GeneralPlusListen: return "GeneralPlusListen";
    case GattServer::Char::GeneralPlusWrite: return "GeneralPlusWrite";
    case GattServer::Char::NordicListen: return "NordicListen";
    case GattServer::Char::NordicWrite: return "NordicWrite";
    case GattServer::Char::F2FListen: return "F2FListen";
    case GattServer::Char::F2FWrite: return "F2FWrite";
    case GattServer::Char::RSSIListen: return "RSSIListen";
    case GattServer::Char::FileWrite: return "FileWrite";
  }
  return "?";
}

#ifndef FURBULATOR_HAVE_BLUEZ

struct GattServer::Impl {};
GattServer::GattServer() = default;
GattServer::~GattServer() = default;
bool GattServer::available() { return false; }
bool GattServer::start(const std::string&, const std::string&, std::string* err) {
  *err = "this build has no Bluetooth server support (needs Linux with BlueZ and GIO)";
  return false;
}
void GattServer::stop() {}
bool GattServer::running() const { return false; }
std::string GattServer::status() const { return "not available in this build"; }
std::vector<GattServer::Event> GattServer::drain() { return {}; }
void GattServer::notify(Char, const std::vector<uint8_t>&) {}

#else

namespace {

constexpr const char* kAppPath = "/org/furbulator/gatt";
constexpr const char* kServicePath = "/org/furbulator/gatt/fluff";
constexpr const char* kAdvPath = "/org/furbulator/advertisement0";
constexpr const char* kFluffService = "dab91435-b5a1-e29c-b041-bcd562613bde";

struct CharDef {
  GattServer::Char id;
  const char* uuid;
  std::vector<const char*> flags;
};
const CharDef kChars[] = {
    {GattServer::Char::GeneralPlusListen, "dab91382-b5a1-e29c-b041-bcd562613bde", {"read", "notify"}},
    {GattServer::Char::GeneralPlusWrite, "dab91383-b5a1-e29c-b041-bcd562613bde", {"read", "write", "write-without-response"}},
    {GattServer::Char::NordicListen, "dab90756-b5a1-e29c-b041-bcd562613bde", {"read", "notify"}},
    {GattServer::Char::NordicWrite, "dab90757-b5a1-e29c-b041-bcd562613bde", {"read", "write", "write-without-response"}},
    {GattServer::Char::F2FListen, "dab91440-b5a1-e29c-b041-bcd562613bde", {"read", "notify"}},
    {GattServer::Char::F2FWrite, "dab91441-b5a1-e29c-b041-bcd562613bde", {"read", "write", "write-without-response"}},
    {GattServer::Char::RSSIListen, "dab90755-b5a1-e29c-b041-bcd562613bde", {"read", "notify"}},
    {GattServer::Char::FileWrite, "dab90758-b5a1-e29c-b041-bcd562613bde", {"read", "write", "write-without-response"}},
};
constexpr size_t kNumChars = sizeof(kChars) / sizeof(kChars[0]);

const char kXml[] =
    "<node>"
    " <interface name='org.freedesktop.DBus.ObjectManager'>"
    "  <method name='GetManagedObjects'><arg type='a{oa{sa{sv}}}' direction='out'/></method>"
    " </interface>"
    " <interface name='org.bluez.GattService1'>"
    "  <property name='UUID' type='s' access='read'/>"
    "  <property name='Primary' type='b' access='read'/>"
    " </interface>"
    " <interface name='org.bluez.GattCharacteristic1'>"
    "  <method name='ReadValue'><arg type='a{sv}' direction='in'/><arg type='ay' direction='out'/></method>"
    "  <method name='WriteValue'><arg type='ay' direction='in'/><arg type='a{sv}' direction='in'/></method>"
    "  <method name='StartNotify'/>"
    "  <method name='StopNotify'/>"
    "  <property name='UUID' type='s' access='read'/>"
    "  <property name='Service' type='o' access='read'/>"
    "  <property name='Flags' type='as' access='read'/>"
    "  <property name='Notifying' type='b' access='read'/>"
    " </interface>"
    " <interface name='org.bluez.LEAdvertisement1'>"
    "  <method name='Release'/>"
    "  <property name='Type' type='s' access='read'/>"
    "  <property name='ServiceUUIDs' type='as' access='read'/>"
    "  <property name='LocalName' type='s' access='read'/>"
    " </interface>"
    "</node>";

std::string char_path(size_t i) { return std::string(kServicePath) + "/char" + std::to_string(i); }

GVariant* bytes_variant(const std::vector<uint8_t>& v) {
  return g_variant_new_fixed_array(G_VARIANT_TYPE_BYTE, v.data(), v.size(), 1);
}

}  // namespace

struct GattServer::Impl {
  std::string adapter, name, address;
  std::thread thread;
  GMainContext* ctx = nullptr;
  GMainLoop* loop = nullptr;
  GDBusConnection* bus = nullptr;
  GDBusNodeInfo* node = nullptr;
  std::vector<guint> reg_ids;

  mutable std::mutex mu;
  std::condition_variable cv;
  int pending = 0;          // registrations not answered yet
  std::string error;        // first registration error
  bool started = false, is_running = false;
  bool notifying[kNumChars] = {};
  std::vector<uint8_t> value[kNumChars];
  std::deque<Event> events;
  std::deque<std::pair<size_t, std::vector<uint8_t>>> out;  // notifications to send

  size_t index(Char c) const {
    for (size_t i = 0; i < kNumChars; ++i)
      if (kChars[i].id == c) return i;
    return 0;
  }
  int char_index(const char* path) const {
    for (size_t i = 0; i < kNumChars; ++i)
      if (char_path(i) == path) return int(i);
    return -1;
  }

  GVariant* char_props(size_t i) {
    GVariantBuilder b, fl;
    g_variant_builder_init(&b, G_VARIANT_TYPE("a{sv}"));
    g_variant_builder_init(&fl, G_VARIANT_TYPE("as"));
    for (const char* f : kChars[i].flags) g_variant_builder_add(&fl, "s", f);
    g_variant_builder_add(&b, "{sv}", "UUID", g_variant_new_string(kChars[i].uuid));
    g_variant_builder_add(&b, "{sv}", "Service", g_variant_new_object_path(kServicePath));
    g_variant_builder_add(&b, "{sv}", "Flags", g_variant_builder_end(&fl));
    g_variant_builder_add(&b, "{sv}", "Notifying", g_variant_new_boolean(notifying[i]));
    return g_variant_builder_end(&b);
  }

  GVariant* managed_objects() {
    GVariantBuilder objs;
    g_variant_builder_init(&objs, G_VARIANT_TYPE("a{oa{sa{sv}}}"));
    {
      GVariantBuilder ifaces, props;
      g_variant_builder_init(&ifaces, G_VARIANT_TYPE("a{sa{sv}}"));
      g_variant_builder_init(&props, G_VARIANT_TYPE("a{sv}"));
      g_variant_builder_add(&props, "{sv}", "UUID", g_variant_new_string(kFluffService));
      g_variant_builder_add(&props, "{sv}", "Primary", g_variant_new_boolean(TRUE));
      g_variant_builder_add(&ifaces, "{s@a{sv}}", "org.bluez.GattService1", g_variant_builder_end(&props));
      g_variant_builder_add(&objs, "{o@a{sa{sv}}}", kServicePath, g_variant_builder_end(&ifaces));
    }
    for (size_t i = 0; i < kNumChars; ++i) {
      GVariantBuilder ifaces;
      g_variant_builder_init(&ifaces, G_VARIANT_TYPE("a{sa{sv}}"));
      g_variant_builder_add(&ifaces, "{s@a{sv}}", "org.bluez.GattCharacteristic1", char_props(i));
      g_variant_builder_add(&objs, "{o@a{sa{sv}}}", char_path(i).c_str(), g_variant_builder_end(&ifaces));
    }
    return g_variant_builder_end(&objs);
  }

  void push_event(Event e) {
    std::lock_guard<std::mutex> lk(mu);
    events.push_back(std::move(e));
  }

  static void on_method(GDBusConnection*, const gchar*, const gchar* path, const gchar* iface, const gchar* method,
                        GVariant* params, GDBusMethodInvocation* inv, gpointer user) {
    auto* self = static_cast<Impl*>(user);
    if (!g_strcmp0(iface, "org.freedesktop.DBus.ObjectManager") && !g_strcmp0(method, "GetManagedObjects")) {
      g_dbus_method_invocation_return_value(inv, g_variant_new("(@a{oa{sa{sv}}})", self->managed_objects()));
      return;
    }
    if (!g_strcmp0(iface, "org.bluez.LEAdvertisement1")) {  // Release
      g_dbus_method_invocation_return_value(inv, nullptr);
      return;
    }
    const int i = self->char_index(path);
    if (i < 0) {
      g_dbus_method_invocation_return_dbus_error(inv, "org.bluez.Error.NotSupported", "unknown object");
      return;
    }
    if (!g_strcmp0(method, "ReadValue")) {
      std::vector<uint8_t> v;
      {
        std::lock_guard<std::mutex> lk(self->mu);
        v = self->value[i];
      }
      g_dbus_method_invocation_return_value(inv, g_variant_new("(@ay)", bytes_variant(v)));
    } else if (!g_strcmp0(method, "WriteValue")) {
      GVariant* arr = nullptr;
      GVariant* opts = nullptr;
      g_variant_get(params, "(@ay@a{sv})", &arr, &opts);
      gsize n = 0;
      const auto* p = static_cast<const uint8_t*>(g_variant_get_fixed_array(arr, &n, 1));
      self->push_event({Event::Write, kChars[i].id, std::vector<uint8_t>(p, p + n)});
      g_variant_unref(arr);
      g_variant_unref(opts);
      g_dbus_method_invocation_return_value(inv, nullptr);
    } else if (!g_strcmp0(method, "StartNotify") || !g_strcmp0(method, "StopNotify")) {
      const bool on = !g_strcmp0(method, "StartNotify");
      {
        std::lock_guard<std::mutex> lk(self->mu);
        self->notifying[i] = on;
      }
      self->push_event({on ? Event::Subscribed : Event::Unsubscribed, kChars[i].id, {}});
      g_dbus_method_invocation_return_value(inv, nullptr);
    } else {
      g_dbus_method_invocation_return_dbus_error(inv, "org.bluez.Error.NotSupported", method);
    }
  }

  static GVariant* on_get(GDBusConnection*, const gchar*, const gchar* path, const gchar* iface, const gchar* prop,
                          GError**, gpointer user) {
    auto* self = static_cast<Impl*>(user);
    if (!g_strcmp0(iface, "org.bluez.GattService1")) {
      if (!g_strcmp0(prop, "UUID")) return g_variant_new_string(kFluffService);
      if (!g_strcmp0(prop, "Primary")) return g_variant_new_boolean(TRUE);
    } else if (!g_strcmp0(iface, "org.bluez.LEAdvertisement1")) {
      if (!g_strcmp0(prop, "Type")) return g_variant_new_string("peripheral");
      if (!g_strcmp0(prop, "LocalName")) return g_variant_new_string(self->name.c_str());
      if (!g_strcmp0(prop, "ServiceUUIDs")) {
        const gchar* u[] = {kFluffService, nullptr};
        return g_variant_new_strv(u, 1);
      }
    } else {
      const int i = self->char_index(path);
      if (i >= 0) {
        GVariant* all = self->char_props(size_t(i));
        GVariant* v = g_variant_lookup_value(all, prop, nullptr);
        g_variant_unref(g_variant_ref_sink(all));
        return v;
      }
    }
    return nullptr;
  }

  void finish_registration(const char* what, GError* e) {
    std::lock_guard<std::mutex> lk(mu);
    if (e && error.empty()) error = std::string(what) + ": " + e->message;
    if (--pending == 0) {
      started = true;
      is_running = error.empty();
    }
    cv.notify_all();
  }

  static void on_registered(GObject* src, GAsyncResult* res, gpointer user) {
    auto* self = static_cast<Impl*>(user);
    GError* e = nullptr;
    GVariant* r = g_dbus_connection_call_finish(G_DBUS_CONNECTION(src), res, &e);
    if (r) g_variant_unref(r);
    self->finish_registration("BlueZ registration", e);
    if (e) g_error_free(e);
  }

  static gboolean flush_out(gpointer user) {  // runs on the BLE thread
    auto* self = static_cast<Impl*>(user);
    std::deque<std::pair<size_t, std::vector<uint8_t>>> q;
    {
      std::lock_guard<std::mutex> lk(self->mu);
      q.swap(self->out);
    }
    for (auto& [i, v] : q) {
      GVariantBuilder ch;
      g_variant_builder_init(&ch, G_VARIANT_TYPE("a{sv}"));
      g_variant_builder_add(&ch, "{sv}", "Value", bytes_variant(v));
      g_dbus_connection_emit_signal(self->bus, nullptr, char_path(i).c_str(), "org.freedesktop.DBus.Properties",
                                    "PropertiesChanged",
                                    g_variant_new("(sa{sv}as)", "org.bluez.GattCharacteristic1", &ch, nullptr), nullptr);
    }
    return G_SOURCE_REMOVE;
  }

  void run() {
    g_main_context_push_thread_default(ctx);
    GError* e = nullptr;
    bus = g_bus_get_sync(G_BUS_TYPE_SYSTEM, nullptr, &e);
    auto fail = [&](const std::string& msg) {
      std::lock_guard<std::mutex> lk(mu);
      error = msg;
      started = true;
      cv.notify_all();
    };
    if (!bus) {
      fail(std::string("cannot open the system D-Bus: ") + (e ? e->message : "?"));
      if (e) g_error_free(e);
      g_main_context_pop_thread_default(ctx);
      return;
    }
    const std::string adapter_path = "/org/bluez/" + adapter;
    GVariant* addr = g_dbus_connection_call_sync(bus, "org.bluez", adapter_path.c_str(), "org.freedesktop.DBus.Properties",
                                                 "Get", g_variant_new("(ss)", "org.bluez.Adapter1", "Address"), nullptr,
                                                 G_DBUS_CALL_FLAGS_NONE, 3000, nullptr, &e);
    if (!addr) {
      fail("no Bluetooth adapter " + adapter + " (" + (e ? e->message : "?") + ")");
      if (e) g_error_free(e);
      g_main_context_pop_thread_default(ctx);
      return;
    }
    GVariant* inner = nullptr;
    g_variant_get(addr, "(v)", &inner);
    address = g_variant_get_string(inner, nullptr);
    g_variant_unref(inner);
    g_variant_unref(addr);
    // Make sure the adapter is powered (it is on most systems; a no-op then).
    GVariant* pw = g_dbus_connection_call_sync(bus, "org.bluez", adapter_path.c_str(), "org.freedesktop.DBus.Properties",
                                               "Set",
                                               g_variant_new("(ssv)", "org.bluez.Adapter1", "Powered", g_variant_new_boolean(TRUE)),
                                               nullptr, G_DBUS_CALL_FLAGS_NONE, 3000, nullptr, nullptr);
    if (pw) g_variant_unref(pw);

    node = g_dbus_node_info_new_for_xml(kXml, nullptr);
    static const GDBusInterfaceVTable vt = {&Impl::on_method, &Impl::on_get, nullptr, {nullptr}};
    auto reg = [&](const char* path, const char* iface) {
      GDBusInterfaceInfo* ii = g_dbus_node_info_lookup_interface(node, iface);
      const guint id = g_dbus_connection_register_object(bus, path, ii, &vt, this, nullptr, &e);
      if (id) reg_ids.push_back(id);
      return id != 0;
    };
    bool ok = reg(kAppPath, "org.freedesktop.DBus.ObjectManager") && reg(kServicePath, "org.bluez.GattService1") &&
              reg(kAdvPath, "org.bluez.LEAdvertisement1");
    for (size_t i = 0; ok && i < kNumChars; ++i) ok = reg(char_path(i).c_str(), "org.bluez.GattCharacteristic1");
    if (!ok) {
      fail(std::string("cannot export D-Bus objects: ") + (e ? e->message : "?"));
      if (e) g_error_free(e);
      g_main_context_pop_thread_default(ctx);
      return;
    }
    {
      std::lock_guard<std::mutex> lk(mu);
      pending = 2;
    }
    GVariantBuilder none;
    g_variant_builder_init(&none, G_VARIANT_TYPE("a{sv}"));
    g_dbus_connection_call(bus, "org.bluez", adapter_path.c_str(), "org.bluez.GattManager1", "RegisterApplication",
                           g_variant_new("(oa{sv})", kAppPath, &none), nullptr, G_DBUS_CALL_FLAGS_NONE, 10000, nullptr,
                           &Impl::on_registered, this);
    g_variant_builder_init(&none, G_VARIANT_TYPE("a{sv}"));
    g_dbus_connection_call(bus, "org.bluez", adapter_path.c_str(), "org.bluez.LEAdvertisingManager1",
                           "RegisterAdvertisement", g_variant_new("(oa{sv})", kAdvPath, &none), nullptr,
                           G_DBUS_CALL_FLAGS_NONE, 10000, nullptr, &Impl::on_registered, this);
    g_main_loop_run(loop);
    // Shutting down: unregister (best effort), unexport.
    GVariant* r = g_dbus_connection_call_sync(bus, "org.bluez", adapter_path.c_str(), "org.bluez.LEAdvertisingManager1",
                                              "UnregisterAdvertisement", g_variant_new("(o)", kAdvPath), nullptr,
                                              G_DBUS_CALL_FLAGS_NONE, 2000, nullptr, nullptr);
    if (r) g_variant_unref(r);
    r = g_dbus_connection_call_sync(bus, "org.bluez", adapter_path.c_str(), "org.bluez.GattManager1", "UnregisterApplication",
                                    g_variant_new("(o)", kAppPath), nullptr, G_DBUS_CALL_FLAGS_NONE, 2000, nullptr, nullptr);
    if (r) g_variant_unref(r);
    for (guint id : reg_ids) g_dbus_connection_unregister_object(bus, id);
    reg_ids.clear();
    g_dbus_connection_flush_sync(bus, nullptr, nullptr);
    g_object_unref(bus);
    bus = nullptr;
    g_dbus_node_info_unref(node);
    node = nullptr;
    g_main_context_pop_thread_default(ctx);
  }
};

GattServer::GattServer() : impl_(new Impl) {}
GattServer::~GattServer() { stop(); }
bool GattServer::available() { return true; }

bool GattServer::start(const std::string& adapter, const std::string& name, std::string* err) {
  stop();
  impl_.reset(new Impl);
  Impl& s = *impl_;
  s.adapter = adapter.empty() ? "hci0" : adapter;
  s.name = name.empty() ? "Furby" : name;
  s.ctx = g_main_context_new();
  s.loop = g_main_loop_new(s.ctx, FALSE);
  s.thread = std::thread([&s] { s.run(); });
  std::unique_lock<std::mutex> lk(s.mu);
  s.cv.wait_for(lk, std::chrono::seconds(15), [&] { return s.started; });
  if (!s.started || !s.error.empty()) {
    *err = s.started ? s.error : "BlueZ did not answer the registration";
    lk.unlock();
    stop();
    return false;
  }
  return true;
}

void GattServer::stop() {
  if (!impl_ || !impl_->loop) return;
  Impl& s = *impl_;
  g_main_context_invoke(s.ctx, [](gpointer l) -> gboolean {
    g_main_loop_quit(static_cast<GMainLoop*>(l));
    return G_SOURCE_REMOVE;
  }, s.loop);
  if (s.thread.joinable()) s.thread.join();
  g_main_loop_unref(s.loop);
  g_main_context_unref(s.ctx);
  s.loop = nullptr;
  s.ctx = nullptr;
  std::lock_guard<std::mutex> lk(s.mu);
  s.is_running = false;
}

bool GattServer::running() const {
  if (!impl_) return false;
  std::lock_guard<std::mutex> lk(impl_->mu);
  return impl_->is_running;
}

std::string GattServer::status() const {
  if (!impl_) return "stopped";
  std::lock_guard<std::mutex> lk(impl_->mu);
  if (!impl_->is_running) return impl_->error.empty() ? "stopped" : "failed: " + impl_->error;
  int subs = 0;
  for (bool n : impl_->notifying) subs += n;
  return "advertising as \"" + impl_->name + "\" on " + impl_->adapter + " (" + impl_->address + "), " +
         std::to_string(subs) + (subs == 1 ? " subscription" : " subscriptions");
}

std::vector<GattServer::Event> GattServer::drain() {
  std::vector<Event> v;
  if (!impl_) return v;
  std::lock_guard<std::mutex> lk(impl_->mu);
  v.assign(impl_->events.begin(), impl_->events.end());
  impl_->events.clear();
  return v;
}

void GattServer::notify(Char ch, const std::vector<uint8_t>& value) {
  if (!impl_ || !impl_->ctx) return;
  Impl& s = *impl_;
  const size_t i = s.index(ch);
  {
    std::lock_guard<std::mutex> lk(s.mu);
    s.value[i] = value;
    if (!s.is_running || !s.notifying[i]) return;
    s.out.emplace_back(i, value);
  }
  g_main_context_invoke(s.ctx, &Impl::flush_out, &s);
}

#endif

}  // namespace furby::ble
