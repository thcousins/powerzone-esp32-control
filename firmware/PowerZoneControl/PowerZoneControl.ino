/*
  PowerZone Zone Control
  ----------------------
  Serves a simple staff control page for Blaze / Sonance PowerZone Connect
  amplifiers from an ESP32. The page in the browser talks directly to the
  amplifier's WebSocket API; the ESP32 hosts the page, stores shared settings,
  finds amplifiers on the network with mDNS, and handles its own Wi-Fi setup.

  Wi-Fi setup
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

  Board:     DFRobot FireBeetle 2 ESP32-E (any ESP32 works; "ESP32 Dev Module" is fine)
  Libraries: ESP Async WebServer + Async TCP (both by ESP32Async)

  The pages live in web/index.html and web/wifi.html; page.h is generated from
  them by tools/build_page.py - edit the HTML files, not page.h.
*/

#include <WiFi.h>
#include <DNSServer.h>
#include <ESPmDNS.h>
#include <Preferences.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <esp_mac.h>
#include <vector>
#include <algorithm>

#include "page.h"   // APP_VERSION, PAGE_ETAG, INDEX_HTML and WIFI_HTML (generated from VERSION and web/)

// ---------- options ----------
#define DEVICE_HOSTNAME "zonecontrol"   // default name: page at http://zonecontrol.local (changeable in Settings)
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

AsyncWebServer server(80);
DNSServer dns;
Preferences prefs, wifiPrefs;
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

// ---------- Wi-Fi state ----------
enum NetState { NET_IDLE, NET_CONNECTING, NET_ONLINE };
NetState net = NET_IDLE;
bool apOn = false;
String apName;
String savedSsid, savedPass;           // stored in NVS, only after a successful connection
String trySsid, tryPass;               // the current attempt
bool tryIsNew = false;                 // attempt came from the setup page (save on success)
unsigned long tryStart = 0, lastRetry = 0, onlineSince = 0, offlineSince = 0, apSince = 0;
volatile uint8_t lastReason = 0;
volatile int discCount = 0;

// set by web handlers, acted on in loop()
volatile bool pendingTry = false;
String pendingSsid, pendingPass;
volatile bool forgetRequested = false;
unsigned long forgetAt = 0;

// what the setup page shows
String portalState = "idle";           // idle | connecting | connected | failed
String portalSsid, portalMsg;

// Wi-Fi network list for the setup page
volatile bool wifiScanRequested = false;
bool wifiScanning = false;
unsigned long wifiScanStart = 0;
String wifiListJson = "[]";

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

// Every POST must carry this header. A browser won't add a custom header to a
// request from another site without asking first (a CORS preflight), and this
// server never says yes, so other web pages can't change the settings.
static bool rejectForeign(AsyncWebServerRequest* r) {
  if (r->hasHeader("X-PZC")) return false;
  r->send(403, "text/plain", "Forbidden");
  return true;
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
  unlock();
  Serial.printf("Amplifier search: found %d\n", n > 0 ? n : 0);
}

// ---------- Wi-Fi ----------
static void startMdns() {
  lock();
  String h = hostName;
  unlock();
  MDNS.end();
  if (MDNS.begin(h.c_str())) MDNS.addService("http", "tcp", 80);
  else Serial.println("mDNS failed to start");
}

static void startAP() {
  if (apOn) return;
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(apName.c_str(), strlen(AP_PASSWORD) ? AP_PASSWORD : nullptr);
  delay(100);
  dns.start(53, "*", WiFi.softAPIP());
  apOn = true;
  apSince = millis();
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
  lock();   // savedSsid is read by the /wifi/status handler on the web server's task
  if (tryIsNew || trySsid != savedSsid || tryPass != savedPass) {
    savedSsid = trySsid;
    savedPass = tryPass;
    wifiPrefs.putString("ssid", savedSsid);
    wifiPrefs.putString("pass", savedPass);
  }
  if (tryIsNew || portalState == "connecting") {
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

static void updateLed() {
  if (LED_PIN < 0) return;
  bool on;
  if (net == NET_ONLINE && WiFi.status() == WL_CONNECTED) on = false;
  else if (net == NET_CONNECTING || !apOn) on = (millis() / 150) % 2;
  else on = (millis() / 1000) % 2;
  digitalWrite(LED_PIN, on ? HIGH : LOW);
}

static void checkResetButton() {
  static unsigned long pressedAt = 0;
  if (digitalRead(RESET_PIN) == LOW) {
    if (!pressedAt) pressedAt = millis();
    else if (millis() - pressedAt > 5000) forgetWifi();
  } else {
    pressedAt = 0;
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
  String wifi = "{\"ssid\":\"" + jsonEscape(WiFi.SSID()) + "\",\"rssi\":" + String(WiFi.RSSI()) +
                ",\"ip\":\"" + WiFi.localIP().toString() + "\",\"ap\":\"" + jsonEscape(apName) + "\"}";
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
  j += ",\"wifi\":";
  j += wifi;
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

  lock();
  ampIp = ip;
  uiJson = ui;
  prefs.putString("ip", ampIp);
  prefs.putString("ui", uiJson);
  if (host != curHost) {
    pendingHost = host;
    takenHost = "";
    mdnsRestart = true;   // checked and applied from loop(): an mDNS query blocks, which the web server's task mustn't
  }
  unlock();
  Serial.printf("Settings saved. Amplifier: %s\n", ampIp.length() ? ampIp.c_str() : "(automatic)");
  req->send(200, "application/json", "{\"ok\":true}");
}

static void handleAmpScan(AsyncWebServerRequest* req) {
  if (rejectForeign(req)) return;
  scanning = true;
  scanRequested = true;
  req->send(202, "application/json", "{\"ok\":true}");
}

static void handleForget(AsyncWebServerRequest* req) {
  if (rejectForeign(req)) return;
  forgetRequested = true;
  forgetAt = millis() + 800;   // let the reply get out first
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
             jsonEscape(apName) + "\",\"saved\":\"" + jsonEscape(savedSsid) + "\"}";
  unlock();
  AsyncWebServerResponse* res = req->beginResponse(200, "application/json", j);
  res->addHeader("Cache-Control", "no-store");
  req->send(res);
}

// ---------- setup / loop ----------
void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.printf("\nPowerZone Zone Control v%s\n", APP_VERSION);

  if (LED_PIN >= 0) pinMode(LED_PIN, OUTPUT);
  pinMode(RESET_PIN, INPUT_PULLUP);

  stateLock = xSemaphoreCreateMutex();
  prefs.begin("pzc", false);
  ampIp = prefs.getString("ip", "");
  uiJson = prefs.getString("ui", "{}");
  if (!uiJson.startsWith("{")) uiJson = "{}";
  hostName = prefs.getString("host", DEVICE_HOSTNAME);
  if (!validLabel(hostName)) hostName = DEVICE_HOSTNAME;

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

  server.on("/", HTTP_GET, handleRoot);
  server.on("/api/config", HTTP_GET, handleGetConfig);
  server.on("/api/config", HTTP_POST, handlePostConfig);
  server.on("/api/scan", HTTP_POST, handleAmpScan);
  server.on("/api/wifi/forget", HTTP_POST, handleForget);
  server.on("/wifi/scan", HTTP_GET, handleWifiScan);
  server.on("/wifi/save", HTTP_POST, handleWifiSave);
  server.on("/wifi/status", HTTP_GET, handleWifiStatus);
  // Lets "Add to Home Screen" open the page full-screen in landscape
  server.on("/manifest.json", HTTP_GET, [](AsyncWebServerRequest* r) {
    r->send(200, "application/manifest+json",
            "{\"name\":\"Zone Control\",\"short_name\":\"Zones\",\"start_url\":\"/\","
            "\"display\":\"fullscreen\",\"orientation\":\"landscape\","
            "\"background_color\":\"#111315\",\"theme_color\":\"#111315\"}");
  });
  server.on("/favicon.ico", HTTP_GET, [](AsyncWebServerRequest* r) { r->send(204); });
  // Phones probe addresses like /generate_204 or /hotspot-detect.html to detect a
  // captive portal; redirecting them to the setup page makes it pop up by itself.
  server.onNotFound([](AsyncWebServerRequest* r) {
    if (onHotspot(r)) {
      String url = "http://" + WiFi.softAPIP().toString() + "/";
      r->redirect(url.c_str());
    } else {
      r->redirect("/");
    }
  });
  server.begin();

  if (savedSsid.length()) beginAttempt(savedSsid, savedPass, false);
  else { Serial.println("No Wi-Fi network saved yet"); startAP(); }
}

void loop() {
  if (apOn) dns.processNextRequest();

  if (pendingTry) {
    pendingTry = false;
    lock();
    String s = pendingSsid, p = pendingPass;
    unlock();
    beginAttempt(s, p, true);
  }

  if (mdnsRestart) {
    mdnsRestart = false;
    lock();
    String h = pendingHost;
    unlock();
    // Refuse a name another device already answers to (the page shows why).
    IPAddress other = net == NET_ONLINE ? MDNS.queryHost(h.c_str(), 2000) : IPAddress();
    bool taken = !(other == IPAddress()) && !(other == WiFi.localIP());
    lock();
    if (taken) takenHost = h;
    else { hostName = h; prefs.putString("host", h); }
    unlock();
    if (taken) Serial.printf("%s.local is already used by %s\n", h.c_str(), other.toString().c_str());
    else {
      WiFi.setHostname(h.c_str());   // the router sees the new name at the next DHCP request
      if (net == NET_ONLINE) startMdns();
      Serial.printf("Web address is now http://%s.local/\n", h.c_str());
    }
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

  if (net == NET_ONLINE && scanRequested && WiFi.status() == WL_CONNECTED) {
    scanRequested = false;
    doAmpScan();
  } else if (net != NET_ONLINE && scanRequested) {
    scanRequested = false;
    lock(); scanning = false; unlock();
  }

  runWifiScan();
  updateLed();
  checkResetButton();
  if (forgetRequested && (long)(millis() - forgetAt) > 0) forgetWifi();
  delay(10);
}
