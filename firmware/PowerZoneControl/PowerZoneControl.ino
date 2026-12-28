/*
  PowerZone Zone Control
  ----------------------
  Serves a simple staff control page for Blaze / Sonance PowerZone Connect
  amplifiers from an ESP32. The page in the browser talks directly to the
  amplifier's WebSocket API; the ESP32 hosts the page, stores shared settings,
  and finds amplifiers on the network with mDNS.

  One sketch, two kinds of board. The board you select in Arduino IDE decides
  which network code is built:

  Wi-Fi boards (ESP32, e.g. DFRobot FireBeetle 2 ESP32-E or "ESP32 Dev Module")
    On first power-up (no network saved yet) the ESP32 opens an open hotspot
    called "ZoneControl-XXXX". Join it from a phone: a setup page pops up
    where you pick the network and enter its password. The password is stored
    only on the ESP32, and only once a connection has worked.
    Once a network is saved, the hotspot never reopens by itself: if the
    network goes away the ESP32 just keeps retrying it, so nobody nearby can
    use an outage to take the controller over.
    To choose a different network later: Settings -> "Change Wi-Fi network"
    on the control page, or hold the BOOT button for 5 seconds.
    Status LED: slow blink = setup hotspot open, fast blink = connecting or
                waiting for the saved network, off = connected.

  Ethernet boards (M5Stack Unit PoE-P4, ESP32-P4, no Wi-Fi)
    Plug in the network cable (PoE powers it too). It gets an address from the
    router (DHCP) and the page is at http://zonecontrol.local/. A fixed IP can
    be set in Settings -> Advanced options -> Controller network.
    Hold the board's button for 5 seconds to go back to DHCP (if a wrong fixed
    IP has locked you out).
    RGB LED: red blink = no cable, blue blink = cable in, waiting for an
             address, off = online, solid red = Ethernet hardware not found.

  Libraries: ESP Async WebServer + Async TCP (both by ESP32Async)

  The pages live in web/index.html and web/wifi.html; page.h is generated from
  them by tools/build_page.py - edit the HTML files, not page.h.
*/

// ESP32-P4 boards have no Wi-Fi of their own, so they use Ethernet. To force a
// choice, define USE_ETHERNET as 1 or 0 here.
#ifndef USE_ETHERNET
  #if defined(CONFIG_IDF_TARGET_ESP32P4)
    #define USE_ETHERNET 1
  #else
    #define USE_ETHERNET 0
  #endif
#endif

#if USE_ETHERNET
  #include <ETH.h>
#else
  #include <WiFi.h>
  #include <DNSServer.h>
#endif
#include <esp_arduino_version.h>
#if ESP_ARDUINO_VERSION_MAJOR < 3
  #error "PowerZone Zone Control needs the esp32 board package 3.0 or later (Tools > Board > Boards Manager)."
#endif
#include <ESPmDNS.h>
#include <Preferences.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <esp_mac.h>
#include <esp_ota_ops.h>
#include <Update.h>
#include <vector>
#include <algorithm>

#include "page.h"   // APP_VERSION, PAGE_ETAG, INDEX_HTML and WIFI_HTML (generated from VERSION and web/)

// ---------- options ----------
#define OTA_PASSWORD ""                 // "" = anyone who can open the page can update the firmware; or set a password
#define DEVICE_HOSTNAME "zonecontrol"   // default name: page at http://zonecontrol.local (changeable in Settings)

#if USE_ETHERNET
// M5Stack Unit PoE-P4: IP101GRI Ethernet chip, wired like Espressif's ESP32-P4 Function EV board.
// Arduino drives the IP101 with its TLK110 driver (the same chip family). A board package that
// already defines these for its board wins.
#ifndef ETH_PHY_MDC
  #define ETH_PHY_TYPE  ETH_PHY_TLK110
  #define ETH_PHY_ADDR  1
  #define ETH_PHY_MDC   31
  #define ETH_PHY_MDIO  52
  #define ETH_PHY_POWER 51            // the chip's reset pin
  #define ETH_CLK_MODE  EMAC_CLK_EXT_IN   // 50 MHz reference clock from the Ethernet chip, on GPIO 50
#endif
#define FW_BOARD "ethernet"
#define LED_R_PIN      17               // RGB LED (common anode: LOW = on); -1 to disable
#define LED_G_PIN      15
#define LED_B_PIN      16
#define RESET_PIN      45               // user button; hold 5 s to go back to DHCP
#else
#define FW_BOARD "wifi"
#define AP_PREFIX       "ZoneControl-"  // setup hotspot name, followed by 4 hex digits
#define AP_PASSWORD     ""              // "" = open hotspot; or 8+ characters
#define LED_PIN         2               // FireBeetle 2 ESP32-E onboard LED; -1 to disable
#define RESET_PIN       0               // BOOT button; hold 5 s to forget Wi-Fi

const unsigned long CONNECT_TIMEOUT_MS = 20000;   // give up on a connection attempt after this
const unsigned long RETRY_SAVED_MS     = 90000;   // retry the saved network this often while the hotspot is up
const unsigned long RETRY_QUIET_MS     = 10000;   // ...and this often when it isn't (nothing to disturb)
const unsigned long LOST_RETRY_MS      = 60000;   // after this long without Wi-Fi, restart the connection ourselves
const unsigned long AP_LINGER_MS       = 30000;   // keep the hotspot this long after connecting (if no one is on it)
const unsigned long AP_MAX_LINGER_MS   = 300000;  // ...and never longer than this
#endif

AsyncWebServer server(80);
Preferences prefs;
SemaphoreHandle_t stateLock;

// ---------- page settings (shared by every screen) ----------
String ampIp;                 // saved amplifier address ("" = use the first one found)
String uiJson = "{}";         // page settings (title, hidden zones/inputs, volume caps), stored as-is
String hostName = DEVICE_HOSTNAME;   // mDNS name: http://<hostName>.local
String pendingHost;                  // a new name from Settings, checked and applied by loop()
String takenHost;                    // the last new name refused because another device uses it
volatile bool mdnsRestart = false;
String devicesJson = "[]";    // last mDNS search result
volatile bool scanRequested = false;
volatile bool scanning = false;
volatile unsigned long lastScanEnd = 0;   // when the last amplifier search finished (0 = none yet)

// set by web handlers, acted on in loop()
volatile bool forgetRequested = false;   // Wi-Fi: forget the network; Ethernet: apply new network settings
volatile unsigned long forgetAt = 0;

// ---------- helpers ----------
static String jsonEscape(const String& s) {
  String o;
  o.reserve(s.length() + 8);
  for (size_t i = 0; i < s.length(); i++) {
    char c = s[i];
    if (c == '"' || c == '\\') { o += '\\'; o += c; }
    else if ((uint8_t)c < 0x20) { char b[8]; snprintf(b, sizeof b, "\\u%04x", (unsigned)c); o += b; }
    else o += c;
  }
  return o;
}

static bool validHost(const String& s) {
  if (s.length() > 64) return false;
  for (size_t i = 0; i < s.length(); i++) {
    char c = s[i];
    if (!(isalnum((unsigned char)c) || c == '.' || c == '-' || c == ':')) return false;
  }
  return true;
}

// One DNS label: 1-63 of a-z, 0-9 and '-', not starting or ending with '-'.
static bool validLabel(const String& s) {
  if (!s.length() || s.length() > 63 || s[0] == '-' || s[s.length() - 1] == '-') return false;
  for (size_t i = 0; i < s.length(); i++) {
    char c = s[i];
    if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-')) return false;
  }
  return true;
}

static void lock()   { xSemaphoreTake(stateLock, portMAX_DELAY); }
static void unlock() { xSemaphoreGive(stateLock); }

// Every POST must carry this header. A browser won't add a custom header to a
// request from another site without asking first (a CORS preflight), and this
// server never says yes, so other web pages can't change the settings.
static bool rejectForeign(AsyncWebServerRequest* r) {
  if (r->hasHeader("X-PZC")) return false;
  r->send(403, "text/plain", "Forbidden");
  return true;
}

// True if the value is now in flash. An empty value removes the key, because
// putString() returns 0 for "" whether or not the write worked.
static bool storeString(Preferences& p, const char* key, const String& v) {
  if (v.length()) return p.putString(key, v) == v.length();
  return !p.isKey(key) || p.remove(key);
}

// ---------- amplifier discovery (runs in loop, never in a web handler) ----------
static void doAmpScan() {
  int n = MDNS.queryService("pasconnect", "tcp");
  String out = "[";
  for (int i = 0; i < n; i++) {
    if (i) out += ",";
    out += "{\"ip\":\"";
    out += MDNS.address(i).toString();
    out += "\",\"host\":\"";
    out += jsonEscape(MDNS.hostname(i));
    out += "\",\"model\":\"";
    out += jsonEscape(MDNS.txt(i, "model"));
    out += "\"}";
  }
  out += "]";
  lock();
  devicesJson = out;
  scanning = false;
  lastScanEnd = millis() | 1;   // never 0, which means "none yet"
  unlock();
  Serial.printf("Amplifier search: found %d\n", n > 0 ? n : 0);
}

static void startMdns() {
  lock();
  String h = hostName;
  unlock();
  MDNS.end();
  if (MDNS.begin(h.c_str())) MDNS.addService("http", "tcp", 80);
  else Serial.println("mDNS failed to start");
}

static void checkResetButton(void (*onHold)()) {
  static unsigned long pressedAt = 0;
  if (digitalRead(RESET_PIN) == LOW) {
    if (!pressedAt) pressedAt = millis();
    else if (millis() - pressedAt > 5000) onHold();
  } else {
    pressedAt = 0;
  }
}

#if USE_ETHERNET
// =====================================================================
//  Ethernet (ESP32-P4 boards such as the M5Stack Unit PoE-P4)
// =====================================================================
Preferences netPrefs;
bool ethOk = false;                 // the Ethernet hardware started
bool ethOnline = false;             // cable in and an address assigned
char ethHost[64] = DEVICE_HOSTNAME; // read by the network event task
// Saved settings: mode "dhcp" or "static"; the rest only for "static".
String netMode = "dhcp", netIp, netMask, netGw, netDns;

static bool netUp() { return ethOnline; }
static bool netDown() { return !ethOnline; }
static IPAddress netIP() { return ETH.localIP(); }
static bool onHotspot(AsyncWebServerRequest*) { return false; }

static void netSetHostname(const String& h) {
  lock();
  strlcpy(ethHost, h.c_str(), sizeof ethHost);
  unlock();
  ETH.setHostname(h.c_str());   // the router sees the new name at the next DHCP request
}

static void onNetEvent(arduino_event_id_t event) {
  switch (event) {
    case ARDUINO_EVENT_ETH_START: {
      // The hostname must be set after the interface starts, but before DHCP.
      char h[64];
      lock(); strlcpy(h, ethHost, sizeof h); unlock();
      ETH.setHostname(h);
      break;
    }
    case ARDUINO_EVENT_ETH_CONNECTED:    Serial.println("Ethernet cable connected"); break;
    case ARDUINO_EVENT_ETH_DISCONNECTED: Serial.println("Ethernet cable disconnected"); break;
    default: break;
  }
}

static uint32_t ipNum(const IPAddress& a) {
  return ((uint32_t)a[0] << 24) | ((uint32_t)a[1] << 16) | ((uint32_t)a[2] << 8) | a[3];
}

// A subnet mask must be ones followed by zeros (255.255.255.0, not 255.0.255.0).
static bool validMask(const IPAddress& m) {
  uint32_t v = ipNum(m);
  return v != 0 && ((~v + 1) & ~v) == 0;
}

static bool beginEthernet() {
  if (ETH.begin(ETH_PHY_TYPE, ETH_PHY_ADDR, ETH_PHY_MDC, ETH_PHY_MDIO, ETH_PHY_POWER, ETH_CLK_MODE)) return true;
#ifdef ETH_PHY_ADDR_AUTO
  // Some boards strap the Ethernet chip to a different address: let the driver look for it.
  Serial.println("Ethernet chip not found at its usual address; searching...");
  ETH.end();
  delay(100);
  if (ETH.begin(ETH_PHY_TYPE, ETH_PHY_ADDR_AUTO, ETH_PHY_MDC, ETH_PHY_MDIO, ETH_PHY_POWER, ETH_CLK_MODE)) return true;
#endif
  return false;
}

static void netSetup() {
  netPrefs.begin("eth", false);
  netMode = netPrefs.getString("mode", "dhcp");
  netIp   = netPrefs.getString("ip", "");
  netMask = netPrefs.getString("mask", "");
  netGw   = netPrefs.getString("gw", "");
  netDns  = netPrefs.getString("dns", "");
  strlcpy(ethHost, hostName.c_str(), sizeof ethHost);

  Network.onEvent(onNetEvent);
  ethOk = beginEthernet();
  if (!ethOk) {
    Serial.println("Ethernet hardware not found. Check the board selection and the ETH_PHY_* settings.");
    return;
  }
  if (netMode == "static") {
    IPAddress ip, mask, gw, dns;
    if (ip.fromString(netIp) && mask.fromString(netMask) && gw.fromString(netGw)) {
      if (!dns.fromString(netDns)) dns = gw;
      ETH.config(ip, gw, mask, dns);
      Serial.printf("Fixed IP %s\n", netIp.c_str());
    } else {
      Serial.println("Saved fixed IP settings are incomplete; using DHCP");
    }
  }
  Serial.println("Waiting for the network cable and an address...");
}

static void netLoop() {
  if (!ethOk) return;
  bool up = ETH.linkUp() && ETH.hasIP() && ETH.localIP() != IPAddress();
  if (up && !ethOnline) {
    ethOnline = true;
    scanning = true;
    scanRequested = true;
    startMdns();
    lock();
    String h = hostName;
    unlock();
    Serial.printf("Online (%u Mbit/s). Open http://%s/ or http://%s.local/\n",
                  ETH.linkSpeed(), ETH.localIP().toString().c_str(), h.c_str());
  } else if (!up && ethOnline) {
    ethOnline = false;
    Serial.println("Network lost; waiting for it to come back...");
  }
}

static String netJson() {
  String j = "\"eth\":{\"ok\":";
  j += ethOk ? "true" : "false";
  j += ",\"link\":";
  j += (ethOk && ETH.linkUp()) ? "true" : "false";
  j += ",\"speed\":";
  j += String(ethOk && ETH.linkUp() ? ETH.linkSpeed() : 0);
  j += ",\"full\":";
  j += (ethOk && ETH.linkUp() && ETH.fullDuplex()) ? "true" : "false";
  j += ",\"ip\":\"" + (ethOnline ? ETH.localIP().toString() : String("")) + "\"";
  j += ",\"curMask\":\"" + (ethOnline ? ETH.subnetMask().toString() : String("")) + "\"";
  j += ",\"curGw\":\"" + (ethOnline ? ETH.gatewayIP().toString() : String("")) + "\"";
  lock();
  j += ",\"mode\":\"" + netMode + "\",\"sip\":\"" + netIp + "\",\"mask\":\"" + netMask +
       "\",\"gw\":\"" + netGw + "\",\"dns\":\"" + netDns + "\"}";
  unlock();
  return j;
}

// Settings -> Controller network. Saved, then applied by a restart (after the reply has gone out).
static void handleNetSave(AsyncWebServerRequest* req) {
  if (rejectForeign(req)) return;
  auto p = [req](const char* k) { return req->hasParam(k, true) ? req->getParam(k, true)->value() : String(""); };
  String mode = p("mode"), ip = p("ip"), mask = p("mask"), gw = p("gw"), dns = p("dns");
  ip.trim(); mask.trim(); gw.trim(); dns.trim();
  if (mode != "dhcp" && mode != "static") { req->send(400, "text/plain", "Invalid mode"); return; }
  if (mode == "static") {
    if ((ip + mask + gw + dns).indexOf(':') >= 0) { req->send(400, "text/plain", "Use IPv4 addresses (like 192.168.1.20)."); return; }
    IPAddress a, m, g, d;
    if (!a.fromString(ip) || a == IPAddress()) { req->send(400, "text/plain", "Check the IP address."); return; }
    if (!m.fromString(mask) || !validMask(m)) { req->send(400, "text/plain", "Check the subnet mask (for example 255.255.255.0)."); return; }
    if (!g.fromString(gw)) { req->send(400, "text/plain", "Check the gateway (usually the router's address)."); return; }
    if (dns.length() && !d.fromString(dns)) { req->send(400, "text/plain", "Check the DNS server address, or leave it blank."); return; }
    uint32_t mn = ipNum(m), an = ipNum(a);
    if ((an & mn) != (ipNum(g) & mn)) { req->send(400, "text/plain", "The gateway must be on the same subnet as the IP address."); return; }
    if ((an & ~mn) == 0 || (an & ~mn) == ~mn) { req->send(400, "text/plain", "That IP address can't be used by a device on this subnet."); return; }
    if (a == g) { req->send(400, "text/plain", "The IP address can't be the same as the gateway."); return; }
  } else {
    ip = mask = gw = dns = "";
  }
  lock();
  netMode = mode; netIp = ip; netMask = mask; netGw = gw; netDns = dns;
  netPrefs.putString("mode", mode);
  netPrefs.putString("ip", ip);
  netPrefs.putString("mask", mask);
  netPrefs.putString("gw", gw);
  netPrefs.putString("dns", dns);
  unlock();
  Serial.printf("Network settings saved (%s); restarting\n", mode.c_str());
  forgetAt = millis() + 800;   // let the reply get out first
  forgetRequested = true;      // last: loop() acts on it at once
  req->send(200, "application/json", "{\"ok\":true}");
}

static void resetNetwork() {
  Serial.println("Back to DHCP; restarting");
  netPrefs.clear();
  delay(300);
  ESP.restart();
}

static void netRoutes() {
  server.on("/api/net", HTTP_POST, handleNetSave);
}

static void ledInit() {
  const int pins[] = {LED_R_PIN, LED_G_PIN, LED_B_PIN};
  for (int p : pins) if (p >= 0) { pinMode(p, OUTPUT); digitalWrite(p, HIGH); }
}

static void setLed(bool r, bool g, bool b) {
  if (LED_R_PIN >= 0) digitalWrite(LED_R_PIN, r ? LOW : HIGH);
  if (LED_G_PIN >= 0) digitalWrite(LED_G_PIN, g ? LOW : HIGH);
  if (LED_B_PIN >= 0) digitalWrite(LED_B_PIN, b ? LOW : HIGH);
}

static void updateLed() {
  if (!ethOk) { setLed(true, false, false); return; }        // solid red: no Ethernet hardware
  if (ethOnline) { setLed(false, false, false); return; }    // off: online
  if (!ETH.linkUp()) setLed((millis() / 1000) % 2, false, false);   // slow red: no cable
  else setLed(false, false, (millis() / 150) % 2);                  // fast blue: waiting for an address
}

static void netAfterLoop() {
  checkResetButton(resetNetwork);
  if (forgetRequested && (long)(millis() - forgetAt) > 0) { delay(100); ESP.restart(); }
}

#else
// =====================================================================
//  Wi-Fi (ESP32 boards)
// =====================================================================
DNSServer dns;
Preferences wifiPrefs;

enum NetState { NET_IDLE, NET_CONNECTING, NET_ONLINE };
NetState net = NET_IDLE;
bool apOn = false;
String apName;
String savedSsid, savedPass;           // stored in NVS, only after a successful connection
String trySsid, tryPass;               // the current attempt
bool tryIsNew = false;                 // attempt came from the setup page (save on success)
unsigned long tryStart = 0, lastRetry = 0, onlineSince = 0, offlineSince = 0;
volatile uint8_t lastReason = 0;
volatile int discCount = 0;

volatile bool pendingTry = false;
String pendingSsid, pendingPass;

// what the setup page shows
String portalState = "idle";           // idle | connecting | connected | failed
String portalSsid, portalMsg;

// Wi-Fi network list for the setup page
volatile bool wifiScanRequested = false;
bool wifiScanning = false;
unsigned long wifiScanStart = 0;
String wifiListJson = "[]";

static bool netUp() { return net == NET_ONLINE && WiFi.status() == WL_CONNECTED; }
static bool netDown() { return net != NET_ONLINE; }   // a brief drop while online keeps a search waiting
static IPAddress netIP() { return WiFi.localIP(); }
static void netSetHostname(const String& h) { WiFi.setHostname(h.c_str()); }   // the router sees it at the next DHCP request

static const char* reasonText(uint8_t r) {
  switch (r) {
    case 2: case 15: case 202: case 204: return "Wrong password, or the network refused the connection.";
    case 201: case 210: case 211: return "Network not found. Is it in range, and is it a 2.4 GHz network?";
    case 212: return "Signal too weak.";
    default: return "Couldn't connect.";
  }
}

// Requests that arrive on the setup hotspot get the setup page; everything else gets the control page.
static bool onHotspot(AsyncWebServerRequest* r) {
  return apOn && r->client() && r->client()->localIP() == WiFi.softAPIP();
}

static void startAP() {
  if (apOn) return;
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(apName.c_str(), strlen(AP_PASSWORD) ? AP_PASSWORD : nullptr);
  delay(100);
  dns.start(53, "*", WiFi.softAPIP());
  apOn = true;
  wifiScanRequested = true;
  Serial.printf("Setup hotspot \"%s\" open. Join it and go to http://%s/\n",
                apName.c_str(), WiFi.softAPIP().toString().c_str());
}

static void stopAP() {
  if (!apOn) return;
  dns.stop();
  WiFi.softAPdisconnect(true);
  WiFi.mode(WIFI_STA);
  apOn = false;
  Serial.println("Setup hotspot closed");
}

static void beginAttempt(const String& ssid, const String& pass, bool isNew) {
  WiFi.disconnect();
  delay(50);
  trySsid = ssid;
  tryPass = pass;
  tryIsNew = isNew;
  lastReason = 0;
  discCount = 0;
  tryStart = millis();
  net = NET_CONNECTING;
  WiFi.begin(ssid.c_str(), pass.c_str());
  if (isNew) {
    lock();
    portalState = "connecting";
    portalSsid = ssid;
    portalMsg = "";
    unlock();
  }
  Serial.printf("Connecting to \"%s\"...\n", ssid.c_str());
}

static void onConnected() {
  net = NET_ONLINE;
  onlineSince = millis();
  offlineSince = 0;
  String ip = WiFi.localIP().toString();
  lock();
  if (tryIsNew) {
    savedSsid = trySsid;
    savedPass = tryPass;
    wifiPrefs.putString("ssid", savedSsid);
    wifiPrefs.putString("pass", savedPass);
    portalState = "connected";
    portalSsid = trySsid;
    portalMsg = ip;
  }
  scanning = true;
  unlock();
  scanRequested = true;
  startMdns();
  lock();
  String h = hostName;
  unlock();
  Serial.printf("Connected to \"%s\". Open http://%s/ or http://%s.local/\n",
                trySsid.c_str(), ip.c_str(), h.c_str());
}

static void onConnectFailed() {
  uint8_t r = lastReason;
  WiFi.disconnect();
  net = NET_IDLE;
  lastRetry = millis();
  if (tryIsNew) {
    lock();
    portalState = "failed";
    portalSsid = trySsid;
    portalMsg = reasonText(r);
    unlock();
  }
  Serial.printf("Couldn't connect to \"%s\" (reason %u)\n", trySsid.c_str(), r);
  // Only open the hotspot when there's no saved network to fall back on. With one
  // saved, keep retrying it quietly; BOOT-hold or "Change Wi-Fi network" reopen setup.
  if (!savedSsid.length()) startAP();
}

static void forgetWifi() {
  Serial.println("Forgetting Wi-Fi network and restarting");
  wifiPrefs.clear();
  delay(300);
  ESP.restart();
}

static void runWifiScan() {
  if (wifiScanRequested && !wifiScanning && net != NET_CONNECTING) {
    wifiScanRequested = false;
    if (WiFi.scanNetworks(true) == WIFI_SCAN_FAILED) return;
    wifiScanning = true;
    wifiScanStart = millis();
  }
  if (!wifiScanning) return;
  int n = WiFi.scanComplete();
  if (n == WIFI_SCAN_RUNNING && millis() - wifiScanStart < 15000) return;
  wifiScanning = false;
  if (n < 0) { WiFi.scanDelete(); return; }

  struct Net { String ssid; int rssi; bool open; };
  std::vector<Net> list;
  for (int i = 0; i < n; i++) {
    String s = WiFi.SSID(i);
    if (!s.length()) continue;   // hidden network
    int rssi = WiFi.RSSI(i);
    bool open = WiFi.encryptionType(i) == WIFI_AUTH_OPEN;
    bool dup = false;
    for (auto& e : list) if (e.ssid == s) { dup = true; if (rssi > e.rssi) e.rssi = rssi; }
    if (!dup) list.push_back({s, rssi, open});
  }
  WiFi.scanDelete();
  std::sort(list.begin(), list.end(), [](const Net& a, const Net& b) { return a.rssi > b.rssi; });
  String out = "[";
  for (size_t i = 0; i < list.size() && i < 30; i++) {
    if (i) out += ",";
    out += "{\"ssid\":\"" + jsonEscape(list[i].ssid) + "\",\"rssi\":" + String(list[i].rssi) +
           ",\"open\":" + (list[i].open ? "true" : "false") + "}";
  }
  out += "]";
  lock();
  wifiListJson = out;
  unlock();
}

static void ledInit() {
  if (LED_PIN >= 0) pinMode(LED_PIN, OUTPUT);
}

static void updateLed() {
  if (LED_PIN < 0) return;
  bool on;
  if (netUp()) on = false;
  else if (net == NET_CONNECTING || !apOn) on = (millis() / 150) % 2;
  else on = (millis() / 1000) % 2;
  digitalWrite(LED_PIN, on ? HIGH : LOW);
}

static String netJson() {
  return "\"wifi\":{\"ssid\":\"" + jsonEscape(WiFi.SSID()) + "\",\"rssi\":" + String(WiFi.RSSI()) +
         ",\"ip\":\"" + WiFi.localIP().toString() + "\",\"ap\":\"" + jsonEscape(apName) + "\"}";
}

static void handleForget(AsyncWebServerRequest* req) {
  if (rejectForeign(req)) return;
  forgetAt = millis() + 800;   // let the reply get out first
  forgetRequested = true;      // last: loop() acts on it at once
  req->send(200, "application/json", "{\"ok\":true,\"ap\":\"" + jsonEscape(apName) + "\"}");
}

// ---------- web handlers: setup hotspot ----------
static void handleWifiScan(AsyncWebServerRequest* req) {
  if (req->hasParam("refresh")) wifiScanRequested = true;
  lock();
  String j = "{\"scanning\":";
  j += (wifiScanning || wifiScanRequested) ? "true" : "false";
  j += ",\"networks\":";
  j += wifiListJson;
  j += "}";
  unlock();
  AsyncWebServerResponse* res = req->beginResponse(200, "application/json", j);
  res->addHeader("Cache-Control", "no-store");
  req->send(res);
}

static void handleWifiSave(AsyncWebServerRequest* req) {
  if (!onHotspot(req)) { req->send(403, "text/plain", "Only available on the setup hotspot"); return; }
  if (rejectForeign(req)) return;
  String ssid = req->hasParam("ssid", true) ? req->getParam("ssid", true)->value() : "";
  String pass = req->hasParam("pass", true) ? req->getParam("pass", true)->value() : "";
  if (!ssid.length() || ssid.length() > 32 || pass.length() > 64 || (pass.length() && pass.length() < 8)) {
    req->send(400, "text/plain", "Check the network name, and that the password is 8 to 64 characters.");
    return;
  }
  lock();
  pendingSsid = ssid;
  pendingPass = pass;
  portalState = "connecting";
  portalSsid = ssid;
  portalMsg = "";
  unlock();
  pendingTry = true;
  req->send(202, "application/json", "{\"ok\":true}");
}

static void handleWifiStatus(AsyncWebServerRequest* req) {
  lock();
  String j = "{\"state\":\"" + portalState + "\",\"ssid\":\"" + jsonEscape(portalSsid) +
             "\",\"message\":\"" + jsonEscape(portalMsg) + "\",\"host\":\"" + hostName + "\",\"ap\":\"" +
             jsonEscape(apName) + "\"}";
  unlock();
  AsyncWebServerResponse* res = req->beginResponse(200, "application/json", j);
  res->addHeader("Cache-Control", "no-store");
  req->send(res);
}

static void netRoutes() {
  server.on("/api/wifi/forget", HTTP_POST, handleForget);
  server.on("/wifi/scan", HTTP_GET, handleWifiScan);
  server.on("/wifi/save", HTTP_POST, handleWifiSave);
  server.on("/wifi/status", HTTP_GET, handleWifiStatus);
}

static void netSetup() {
  wifiPrefs.begin("wifi", false);
  savedSsid = wifiPrefs.getString("ssid", "");
  savedPass = wifiPrefs.getString("pass", "");

  uint8_t mac[6];
  esp_read_mac(mac, ESP_MAC_WIFI_STA);
  char buf[32];
  snprintf(buf, sizeof buf, "%s%02X%02X", AP_PREFIX, mac[4], mac[5]);
  apName = buf;

  WiFi.persistent(false);         // credentials live only in our own NVS namespace
  WiFi.setHostname(hostName.c_str());
  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);           // faster replies
  WiFi.setAutoReconnect(true);
  WiFi.onEvent([](WiFiEvent_t event, WiFiEventInfo_t info) {
    if (event == ARDUINO_EVENT_WIFI_STA_DISCONNECTED) {
      lastReason = info.wifi_sta_disconnected.reason;
      discCount = discCount + 1;
    }
  });
}

static void netStart() {   // after the web server is up
  if (savedSsid.length()) beginAttempt(savedSsid, savedPass, false);
  else { Serial.println("No Wi-Fi network saved yet"); startAP(); }
}

static void netLoop() {
  if (pendingTry) {
    pendingTry = false;
    lock();
    String s = pendingSsid, p = pendingPass;
    unlock();
    beginAttempt(s, p, true);
  }

  switch (net) {
    case NET_CONNECTING: {
      if (WiFi.status() == WL_CONNECTED) { onConnected(); break; }
      uint8_t r = lastReason;
      bool definite = discCount >= 2 && (r == 2 || r == 15 || r == 201 || r == 202 || r == 204 || r == 210 || r == 211);
      if (definite || millis() - tryStart > CONNECT_TIMEOUT_MS) onConnectFailed();
      break;
    }
    case NET_ONLINE:
      if (WiFi.status() != WL_CONNECTED) {
        // Auto-reconnect tries first; if that hasn't worked after a minute, fall back to our
        // own retry loop (NET_IDLE). The hotspot is not reopened (see onConnectFailed).
        if (!offlineSince) { offlineSince = millis(); Serial.println("Wi-Fi lost, reconnecting..."); }
        else if (millis() - offlineSince > LOST_RETRY_MS) { WiFi.disconnect(); net = NET_IDLE; lastRetry = millis(); }
      } else {
        if (offlineSince) { offlineSince = 0; onlineSince = millis(); startMdns(); Serial.println("Wi-Fi back"); }
        if (apOn && millis() - onlineSince > AP_LINGER_MS &&
            (WiFi.softAPgetStationNum() == 0 || millis() - onlineSince > AP_MAX_LINGER_MS)) stopAP();
      }
      break;
    case NET_IDLE:   // keep trying the saved network (with the hotspot up, only when no one is using it)
      if (savedSsid.length() && (apOn ? millis() - lastRetry > RETRY_SAVED_MS && WiFi.softAPgetStationNum() == 0
                                      : millis() - lastRetry > RETRY_QUIET_MS))
        beginAttempt(savedSsid, savedPass, false);
      break;
  }
}

static void netAfterLoop() {
  runWifiScan();
  checkResetButton(forgetWifi);
  if (forgetRequested && (long)(millis() - forgetAt) > 0) forgetWifi();
}
#endif

// ---------- firmware update over the network (Settings -> Advanced options -> Firmware update) ----------
// The page POSTs the .bin as the raw request body. It is written to the spare app partition while
// the current firmware keeps running, so a failed or interrupted upload changes nothing.
// Everything here except otaLoop() runs on the web server's task.
// The page looks for this tag inside a .bin to check it's ours, and for which board, before sending it.
static const char FW_TAG[] = "PZC-FW[" APP_VERSION "|" FW_BOARD "]";
const size_t OTA_HEAD = 36;                        // image header + segment header + app descriptor magic
const unsigned long OTA_STALL_MS   = 15000;        // an upload this quiet may be replaced by a new one
const unsigned long OTA_CONFIRM_MS = 15000;        // new firmware is kept once it has been online this long
const unsigned long OTA_REVERT_MS  = 300000;       // ...or undone if it hasn't got online by now
uint32_t bootId = 0;                               // changes at every start: tells the page the restart happened
AsyncWebServerRequest* otaReq = nullptr;           // the upload in progress
String otaError;
uint8_t otaHead[OTA_HEAD];
size_t otaHeadLen = 0;
unsigned long otaLastData = 0;
bool otaPending = false;                           // running new firmware that hasn't been confirmed yet
volatile bool otaRestart = false;
volatile unsigned long otaRestartAt = 0;

// Stops the Arduino core from accepting new firmware the moment it starts: otaLoop() does it once
// the controller is back online. If it crashes or restarts before that, the old firmware comes back.
extern "C" bool verifyRollbackLater() { return true; }

static bool otaKeyOk(AsyncWebServerRequest* req) {
  if (!strlen(OTA_PASSWORD)) return true;
  auto h = req->getHeader("X-PZC-Key");
  return h && h->value() == OTA_PASSWORD;
}

static size_t otaMaxSize() {
  const esp_partition_t* part = esp_ota_get_next_update_partition(nullptr);
  // With a single app partition ("Huge APP") there is no spare one: IDF may hand back the running one.
  return part && part != esp_ota_get_running_partition() ? part->size : 0;
}

// An app image for this chip? (bootloader.bin and merged.bin, exported next to it, are not.)
static bool otaHeadOk() {
  uint16_t chip = otaHead[12] | (otaHead[13] << 8);
  uint32_t magic = otaHead[32] | (otaHead[33] << 8) | (otaHead[34] << 16) | ((uint32_t)otaHead[35] << 24);
  if (otaHead[0] != 0xE9 || magic != 0xABCD5432) { otaError = "That isn't a firmware file for this controller."; return false; }
  if (chip != CONFIG_IDF_FIRMWARE_CHIP_ID) { otaError = "That firmware was built for a different board."; return false; }
  return true;
}

static void otaWrite(uint8_t* data, size_t len) {
  if (len && Update.write(data, len) != len) {
    otaError = String("Couldn't write the firmware: ") + Update.errorString();
    Update.abort();
  }
}

static void handleUpdateBody(AsyncWebServerRequest* req, uint8_t* data, size_t len, size_t index, size_t total) {
  if (index == 0) {
    if (!req->hasHeader("X-PZC") || !otaKeyOk(req)) return;                       // handleUpdate() answers
    if (otaRestart || (otaReq && millis() - otaLastData < OTA_STALL_MS)) return;  // busy: likewise
    if (otaReq) Update.abort();
    otaReq = req;
    otaError = "";
    otaHeadLen = 0;
    otaLastData = millis();
    req->onDisconnect([req]() {
      if (otaReq != req) return;
      otaReq = nullptr;
      Update.abort();
      Serial.println("Firmware upload interrupted; nothing changed");
    });
    Serial.printf("Firmware upload: %u bytes\n", (unsigned)total);
    if (otaPending) otaError = "The last update is still being checked. Try again in half a minute.";
    else if (!otaMaxSize()) otaError = "This board has no room for updates: choose a partition scheme with OTA in Arduino IDE and upload once by USB.";
    else if (total > otaMaxSize()) otaError = "The firmware is too big for this board's partition scheme.";
    else if (total < 100000) otaError = "That isn't a firmware file for this controller.";
    else if (!Update.begin(total)) otaError = String("Couldn't start the update: ") + Update.errorString();
  }
  if (req != otaReq) return;
  otaLastData = millis();
  if (otaError.length()) return;   // keep reading to the end, so the browser gets the reply rather than a dropped connection
  if (otaHeadLen < OTA_HEAD) {     // hold the first bytes back until they've been checked
    size_t n = std::min(len, OTA_HEAD - otaHeadLen);
    memcpy(otaHead + otaHeadLen, data, n);
    otaHeadLen += n;
    data += n;
    len -= n;
    if (otaHeadLen < OTA_HEAD) return;
    if (!otaHeadOk()) { Update.abort(); return; }
    otaWrite(otaHead, OTA_HEAD);
    if (otaError.length()) return;
  }
  otaWrite(data, len);
}

static void handleUpdate(AsyncWebServerRequest* req) {   // called once the whole body has arrived
  if (rejectForeign(req)) return;
  if (!otaKeyOk(req)) { req->send(401, "text/plain", "Wrong update password."); return; }
  if (req != otaReq) {
    bool busy = otaReq || otaRestart;
    req->send(busy ? 409 : 400, "text/plain", busy ? "Another update is already in progress." : "No firmware received.");
    return;
  }
  otaReq = nullptr;
  if (!otaError.length() && !Update.end()) otaError = String("The firmware didn't pass its check: ") + Update.errorString();
  if (otaError.length()) {
    Serial.printf("Firmware update refused: %s\n", otaError.c_str());
    req->send(400, "text/plain", otaError);
    return;
  }
  Serial.println("Firmware update received; restarting into it");
  otaRestartAt = millis() + 800;   // let the reply get out first
  otaRestart = true;
  req->send(200, "application/json", "{\"ok\":true}");
}

static String otaJson() {
  return String("\"boot\":") + String(bootId) + ",\"ota\":{\"max\":" + String((unsigned)otaMaxSize()) +
         ",\"chip\":" + String((int)CONFIG_IDF_FIRMWARE_CHIP_ID) + ",\"board\":\"" FW_BOARD "\",\"key\":" +
         (strlen(OTA_PASSWORD) ? "true" : "false") + "}";
}

static void otaSetup() {
  bootId = esp_random();
  esp_ota_img_states_t st;
  otaPending = esp_ota_get_state_partition(esp_ota_get_running_partition(), &st) == ESP_OK && st == ESP_OTA_IMG_PENDING_VERIFY;
  if (otaPending) Serial.println("New firmware: keeping it once it has been online for a few seconds");
}

static void otaLoop() {
  if (otaRestart && (long)(millis() - otaRestartAt) > 0) { delay(100); ESP.restart(); }
  if (!otaPending) return;
  static unsigned long upSince = 0;
  if (!netUp()) upSince = 0;
  else if (!upSince) upSince = millis();
  if (upSince && millis() - upSince > OTA_CONFIRM_MS) {
    esp_ota_mark_app_valid_cancel_rollback();
    otaPending = false;
    Serial.println("New firmware confirmed");
  } else if (!upSince && millis() > OTA_REVERT_MS) {
    Serial.println("New firmware couldn't get online; going back to the previous one");
    esp_ota_mark_app_invalid_rollback_and_reboot();
    otaPending = false;   // only reached if there is nothing to go back to
  }
}

// ---------- web handlers: control page ----------
static void sendPage(AsyncWebServerRequest* req, const char* html) {
  // The ETag changes whenever the page does, so a browser that already has it
  // gets a tiny "304 Not Modified" instead of the whole page again.
  const String etag = String("\"") + PAGE_ETAG + (html == WIFI_HTML ? "-w\"" : "-i\"");
  auto inm = req->getHeader("If-None-Match");
  if (inm && inm->value() == etag) {
    AsyncWebServerResponse* res = req->beginResponse(304);
    res->addHeader("ETag", etag);
    res->addHeader("Cache-Control", "no-cache");
    req->send(res);
    return;
  }
  // Sent in pieces with a "filler" callback: this works with both the current
  // ESP32Async library and older ESPAsyncWebServer versions.
  const size_t total = strlen(html);
  AsyncWebServerResponse* res = req->beginResponse(String("text/html"), total,
      [html, total](uint8_t* buf, size_t maxLen, size_t index) -> size_t {
        if (index >= total) return 0;
        size_t n = total - index;
        if (n > maxLen) n = maxLen;
        memcpy(buf, html + index, n);
        return n;
      });
  res->addHeader("Cache-Control", "no-cache");
  res->addHeader("ETag", etag);
  req->send(res);
}

static void handleRoot(AsyncWebServerRequest* req) {
  sendPage(req, onHotspot(req) ? WIFI_HTML : INDEX_HTML);
}

static void handleGetConfig(AsyncWebServerRequest* req) {
  String netPart = netJson();
  lock();
  String j = "{\"ampIp\":\"";
  j += jsonEscape(ampIp);
  j += "\",\"scanning\":";
  j += scanning ? "true" : "false";
  j += ",\"devices\":";
  j += devicesJson;
  // Sent as a string the page parses itself, so a damaged value can't break the whole reply.
  j += ",\"ui\":\"";
  j += jsonEscape(uiJson);
  j += "\"";
  j += ",\"host\":\"";
  j += hostName;   // validLabel: nothing to escape
  j += "\",\"hostTaken\":\"";
  j += takenHost;
  j += "\"";
  j += ",\"fw\":\"" APP_VERSION "\"";
  j += ",";
  j += otaJson();
  j += ",";
  j += netPart;
  j += "}";
  unlock();
  AsyncWebServerResponse* res = req->beginResponse(200, "application/json", j);
  res->addHeader("Cache-Control", "no-store");
  req->send(res);
}

static void handlePostConfig(AsyncWebServerRequest* req) {
  if (rejectForeign(req)) return;
  String ip = req->hasParam("ampIp", true) ? req->getParam("ampIp", true)->value() : ampIp;
  String ui = req->hasParam("ui", true) ? req->getParam("ui", true)->value() : uiJson;
  lock();
  String curHost = hostName;   // loop() writes it
  unlock();
  String host = req->hasParam("host", true) ? req->getParam("host", true)->value() : curHost;
  ip.trim();
  ui.trim();
  host.trim();
  host.toLowerCase();
  if (!validLabel(host)) { req->send(400, "text/plain", "Invalid web address: use letters, digits and hyphens"); return; }
  if (ip.length() && !validHost(ip)) { req->send(400, "text/plain", "Invalid amplifier address"); return; }
  if (!ui.startsWith("{") || !ui.endsWith("}") || ui.length() > 3500) { req->send(400, "text/plain", "Invalid settings"); return; }

  // Only values that changed are written, and nothing takes effect unless every write worked:
  // if the settings can't be stored, a new amplifier address written just before is put back.
  lock();
  bool ok = ip == ampIp || storeString(prefs, "ip", ip);
  if (ok && ui != uiJson && !storeString(prefs, "ui", ui)) {
    ok = false;
    if (ip != ampIp) storeString(prefs, "ip", ampIp);
  }
  if (ok) {
    ampIp = ip;
    uiJson = ui;
    if (host != curHost) {
      pendingHost = host;
      takenHost = "";
      mdnsRestart = true;   // checked and applied from loop(): an mDNS query blocks, which the web server's task mustn't
    }
  }
  unlock();
  if (!ok) {
    Serial.println("Settings NOT saved: flash write failed");
    req->send(500, "text/plain", "The controller couldn't store the settings, so nothing was changed. Try again, or restart the controller.");
    return;
  }
  Serial.printf("Settings saved. Amplifier: %s\n", ampIp.length() ? ampIp.c_str() : "(automatic)");
  req->send(200, "application/json", "{\"ok\":true}");
}

static void handleAmpScan(AsyncWebServerRequest* req) {
  if (rejectForeign(req)) return;
  // Every open screen can ask: a search that's running, or one under 20 s old, answers them all.
  // The Search button in Settings sends force=1 for a fresh one.
  bool force = req->hasParam("force", true);
  if (!scanning && (force || !lastScanEnd || millis() - lastScanEnd > 20000)) {
    scanning = true;
    scanRequested = true;
  }
  req->send(202, "application/json", "{\"ok\":true}");
}

// ---------- setup / loop ----------
void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.printf("\nPowerZone Zone Control v%s (%s) %s\n", APP_VERSION, USE_ETHERNET ? "Ethernet" : "Wi-Fi", FW_TAG);
  otaSetup();

  ledInit();
  pinMode(RESET_PIN, INPUT_PULLUP);

  stateLock = xSemaphoreCreateMutex();
  prefs.begin("pzc", false);
  ampIp = prefs.getString("ip", "");
  uiJson = prefs.getString("ui", "{}");
  if (!uiJson.startsWith("{")) uiJson = "{}";
  hostName = prefs.getString("host", DEVICE_HOSTNAME);
  if (!validLabel(hostName)) hostName = DEVICE_HOSTNAME;

  netSetup();

  server.on("/", HTTP_GET, handleRoot);
  server.on("/api/config", HTTP_GET, handleGetConfig);
  server.on("/api/config", HTTP_POST, handlePostConfig);
  server.on("/api/scan", HTTP_POST, handleAmpScan);
  server.on("/api/update", HTTP_POST, handleUpdate, nullptr, handleUpdateBody);
  netRoutes();
  // Lets "Add to Home Screen" open the page full-screen in landscape
  server.on("/manifest.json", HTTP_GET, [](AsyncWebServerRequest* r) {
    r->send(200, "application/manifest+json",
            "{\"name\":\"Zone Control\",\"short_name\":\"Zones\",\"start_url\":\"/\","
            "\"display\":\"fullscreen\",\"orientation\":\"landscape\","
            "\"background_color\":\"#111315\",\"theme_color\":\"#111315\"}");
  });
  server.on("/favicon.ico", HTTP_GET, [](AsyncWebServerRequest* r) { r->send(204); });
  server.onNotFound([](AsyncWebServerRequest* r) {
#if !USE_ETHERNET
    // Phones probe addresses like /generate_204 or /hotspot-detect.html to detect a
    // captive portal; redirecting them to the setup page makes it pop up by itself.
    if (onHotspot(r)) {
      String url = "http://" + WiFi.softAPIP().toString() + "/";
      r->redirect(url.c_str());
      return;
    }
#endif
    r->redirect("/");
  });
  server.begin();

#if !USE_ETHERNET
  netStart();
#endif
}

void loop() {
  netLoop();
  otaLoop();

  if (mdnsRestart) {
    mdnsRestart = false;
    lock();
    String h = pendingHost;
    unlock();
    // Refuse a name another device already answers to (the page shows why).
    IPAddress other = netUp() ? MDNS.queryHost(h.c_str(), 2000) : IPAddress();
    bool taken = !(other == IPAddress()) && !(other == netIP());
    lock();
    if (taken) takenHost = h;
    else { hostName = h; prefs.putString("host", h); }
    unlock();
    if (taken) Serial.printf("%s.local is already used by %s\n", h.c_str(), other.toString().c_str());
    else {
      netSetHostname(h);
      if (netUp()) startMdns();
      Serial.printf("Web address is now http://%s.local/\n", h.c_str());
    }
  }

  if (scanRequested && netUp()) {
    scanRequested = false;
    doAmpScan();
  } else if (scanRequested && netDown()) {
    scanRequested = false;
    scanning = false;
  }

  updateLed();
  netAfterLoop();
  delay(10);
}
