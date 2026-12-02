/*
  PowerZone Zone Control
  ----------------------
  Serves a simple staff control page for Blaze / Sonance PowerZone Connect
  amplifiers from an ESP32. The page in the browser talks directly to the
  amplifier's WebSocket API; the ESP32 only hosts the page, stores shared
  settings and finds amplifiers on the network with mDNS.

  Board:     DFRobot FireBeetle ESP32 (any ESP32 works; "ESP32 Dev Module" is fine)
  Libraries: ESP Async WebServer + Async TCP (both by ESP32Async)

  Before uploading, copy secrets.example.h to secrets.h and fill in your Wi-Fi.
  The page itself lives in web/index.html; page.h is generated from it by
  tools/build_page.py - edit index.html, not page.h.
*/

#include <WiFi.h>
#include <ESPmDNS.h>
#include <Preferences.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>

#include "secrets.h"   // WIFI_SSID, WIFI_PASS (not committed to git)
#include "page.h"      // INDEX_HTML (generated from web/index.html)

#ifndef DEVICE_HOSTNAME
#define DEVICE_HOSTNAME "zonecontrol"   // page at http://zonecontrol.local
#endif

AsyncWebServer server(80);
Preferences prefs;
SemaphoreHandle_t stateLock;

String ampIp;                 // saved amplifier address ("" = use the first one found)
String uiJson = "{}";         // page settings (title, hidden zones, volume caps), stored as-is
String devicesJson = "[]";    // last mDNS search result
volatile bool scanRequested = true;   // search once at boot
volatile bool scanning = true;
unsigned long lastWifiCheck = 0;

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

// Look for amplifiers advertising _pasconnect._tcp. Runs in loop(), never in a web handler.
static void doScan() {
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
  xSemaphoreTake(stateLock, portMAX_DELAY);
  devicesJson = out;
  scanning = false;
  xSemaphoreGive(stateLock);
  Serial.printf("Amplifier search: found %d\n", n > 0 ? n : 0);
}

// ---------- web handlers ----------
static void handleIndex(AsyncWebServerRequest* req) {
  AsyncWebServerResponse* res =
      req->beginResponse(200, "text/html", (const uint8_t*)INDEX_HTML, strlen(INDEX_HTML));
  res->addHeader("Cache-Control", "no-cache");
  req->send(res);
}

static void handleGetConfig(AsyncWebServerRequest* req) {
  xSemaphoreTake(stateLock, portMAX_DELAY);
  String j = "{\"ampIp\":\"";
  j += jsonEscape(ampIp);
  j += "\",\"scanning\":";
  j += scanning ? "true" : "false";
  j += ",\"devices\":";
  j += devicesJson;
  j += ",\"ui\":";
  j += uiJson;
  j += "}";
  xSemaphoreGive(stateLock);
  AsyncWebServerResponse* res = req->beginResponse(200, "application/json", j);
  res->addHeader("Cache-Control", "no-store");
  req->send(res);
}

static void handlePostConfig(AsyncWebServerRequest* req) {
  String ip = req->hasParam("ampIp", true) ? req->getParam("ampIp", true)->value() : ampIp;
  String ui = req->hasParam("ui", true) ? req->getParam("ui", true)->value() : uiJson;
  ip.trim();
  ui.trim();
  if (ip.length() && !validHost(ip)) { req->send(400, "text/plain", "Invalid amplifier address"); return; }
  if (!ui.startsWith("{") || !ui.endsWith("}") || ui.length() > 3500) { req->send(400, "text/plain", "Invalid settings"); return; }

  xSemaphoreTake(stateLock, portMAX_DELAY);
  ampIp = ip;
  uiJson = ui;
  prefs.putString("ip", ampIp);
  prefs.putString("ui", uiJson);
  xSemaphoreGive(stateLock);
  Serial.printf("Settings saved. Amplifier: %s\n", ampIp.length() ? ampIp.c_str() : "(automatic)");
  req->send(200, "application/json", "{\"ok\":true}");
}

static void handleScan(AsyncWebServerRequest* req) {
  scanning = true;
  scanRequested = true;
  req->send(202, "application/json", "{\"ok\":true}");
}

// ---------- setup / loop ----------
void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println("\nPowerZone Zone Control");

  stateLock = xSemaphoreCreateMutex();
  prefs.begin("pzc", false);
  ampIp = prefs.getString("ip", "");
  uiJson = prefs.getString("ui", "{}");
  if (!uiJson.startsWith("{")) uiJson = "{}";

  WiFi.mode(WIFI_STA);
  WiFi.setHostname(DEVICE_HOSTNAME);
  WiFi.setSleep(false);          // faster replies
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.printf("Connecting to %s", WIFI_SSID);
  for (int i = 0; i < 60 && WiFi.status() != WL_CONNECTED; i++) { delay(500); Serial.print("."); }
  Serial.println();
  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("Connected. Open http://%s/ or http://%s.local/\n",
                  WiFi.localIP().toString().c_str(), DEVICE_HOSTNAME);
  } else {
    Serial.println("Wi-Fi not connected yet; will keep trying.");
  }

  if (MDNS.begin(DEVICE_HOSTNAME)) MDNS.addService("http", "tcp", 80);
  else Serial.println("mDNS failed to start");

  server.on("/", HTTP_GET, handleIndex);
  server.on("/api/config", HTTP_GET, handleGetConfig);
  server.on("/api/config", HTTP_POST, handlePostConfig);
  server.on("/api/scan", HTTP_POST, handleScan);
  // Lets "Add to Home Screen" open the page full-screen in landscape
  server.on("/manifest.json", HTTP_GET, [](AsyncWebServerRequest* r) {
    r->send(200, "application/manifest+json",
            "{\"name\":\"Zone Control\",\"short_name\":\"Zones\",\"start_url\":\"/\","
            "\"display\":\"fullscreen\",\"orientation\":\"landscape\","
            "\"background_color\":\"#111315\",\"theme_color\":\"#111315\"}");
  });
  server.on("/favicon.ico", HTTP_GET, [](AsyncWebServerRequest* r) { r->send(204); });
  server.onNotFound([](AsyncWebServerRequest* r) { r->redirect("/"); });
  server.begin();
}

void loop() {
  if (scanRequested && WiFi.status() == WL_CONNECTED) {
    scanRequested = false;
    doScan();
  }
  if (millis() - lastWifiCheck > 10000) {
    lastWifiCheck = millis();
    if (WiFi.status() != WL_CONNECTED) {
      Serial.println("Wi-Fi lost, reconnecting...");
      WiFi.reconnect();
    }
  }
  delay(20);
}
