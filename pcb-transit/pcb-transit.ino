// ESP32-C3 SuperMini - Iasi tram map
// Libraries: FastLED, ArduinoJson 7.x, WiFiManager (tzapu)
#define FASTLED_ESP32_USE_CLOCKLESS_SPI
#include <FastLED.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <WiFiManager.h>
#include <ArduinoJson.h>
#include <time.h>
#include <math.h>
#include <sys/time.h>
#include "settings.h"
#include "static.h"      // station coordinates
#include "defaults.h"    // default config values
#include "lines.h"       // line names and colors

CRGB leds[NUM_LEDS];
uint16_t atStation[NUM_LEDS];   // one bit per line currently at that station

#include "remote.h"
#include "web.h" // testing!

int santaLed = -1;
static_assert(sizeof(STATIONS) / sizeof(STATIONS[0]) == NUM_LEDS, "static.h does not match NUM_LEDS");

String apiKey;
uint32_t lastPoll = 0, lastGoodPoll = 0, lastConfig = 0;
bool polledOnce = false;

void clearStations() { 
  memset(atStation, 0, sizeof(atStation)); 
  santaLed = -1;
}

// Closest station where this line stops, within MATCH_RADIUS_M, or -1
int nearestStation(float lat, float lon, int line, int dir = -1) {
  int best = -1;
  float bestDist = MATCH_RADIUS_M;
  const float mPerDegLat = 111320.0f;
  const float mPerDegLon = mPerDegLat * cosf(lat * DEG_TO_RAD);
  for (size_t i = 0; i < NUM_STATIONS; i++) {
    if (line >= 0 && !stopsAt(STATIONS[i].ledIndex, line, dir)) continue;
    float dy = (STATIONS[i].lat - lat) * mPerDegLat;
    float dx = (STATIONS[i].lon - lon) * mPerDegLon;
    float d = sqrtf(dx * dx + dy * dy);
    if (d <= bestDist) {
      bestDist = d;
      best = STATIONS[i].ledIndex;
    }
  }
  return best;
}

time_t parseIso(const char *s) {
  if (!s) return 0;
  struct tm t = {};
  if (sscanf(s, "%d-%d-%dT%d:%d:%d", &t.tm_year, &t.tm_mon, &t.tm_mday,
             &t.tm_hour, &t.tm_min, &t.tm_sec) != 6) return 0;
  t.tm_year -= 1900;
  t.tm_mon -= 1;
  time_t utc = mktime(&t); // the board's clock is set to UTC
  if (strlen(s) > 19) {
    const char *z = strpbrk(s + 19, "+-");
    int h = 0, m = 0;
    if (z && sscanf(z + 1, "%d:%d", &h, &m) >= 1) {
      utc -= (*z == '+' ? 1 : -1) * (h * 3600 + m * 60);
    }
  }
  return utc;
}

// Waits for data while the connection is open, and counts the bytes
struct PatientReader {
  Stream &s;
  HTTPClient &http;
  size_t total;

  int read() {
    uint32_t start = millis();
    while (!s.available()) {
      if (!http.connected() || millis() - start > 15000) return -1;
      delay(5);
    }
    total++;
    return s.read();
  }

  size_t readBytes(char *buf, size_t n) {
    size_t i = 0;
    while (i < n) {
      int c = read();
      if (c < 0) break;
      buf[i++] = c;
    }
    return i;
  }
};

bool pollVehicles() {
  if (WiFi.status() != WL_CONNECTED) return false;

  WiFiClientSecure client;
  client.setInsecure(); // !!
  HTTPClient http;
  http.useHTTP10(true);
  http.setTimeout(10000);
  if (!http.begin(client, "https://api.tranzy.ai/v1/opendata/vehicles")) return false;
  http.addHeader("X-API-KEY", apiKey);
  http.addHeader("X-Agency-Id", AGENCY_ID);
  http.addHeader("Accept", "application/json");

  int code = http.GET();
  if (code != HTTP_CODE_OK) {
    Serial.printf("Vehicles request failed: %d\n", code);
    http.end();
    return false;
  }

  // Keep only the fields we need to save RAM
  JsonDocument filter;
  JsonObject f = filter.add<JsonObject>();
  f["latitude"] = true;
  f["longitude"] = true;
  f["route_id"] = true;
  f["vehicle_type"] = true;
  f["label"] = true;
  f["timestamp"] = true;
  f["trip_id"] = true; // we colect the last digit to get the direction (0 - outbound, 1 - inbound)

  JsonDocument doc;
  PatientReader reader{http.getStream(), http, 0};
  DeserializationError err = deserializeJson(doc, reader, DeserializationOption::Filter(filter));
  if (err) {
    Serial.printf("JSON error: %s after %u bytes (expected %d), free heap %u\n",
                  err.c_str(), (unsigned)reader.total, http.getSize(), (unsigned)ESP.getFreeHeap());
    http.end();
    return false;
  }
  http.end();

  time_t now = time(nullptr);
  bool clockOk = now > 1700000000; // NTP has synced
  int shown = 0;

  clearStations();

  for (JsonObject v : doc.as<JsonArray>()) {
    if ((v["vehicle_type"] | -1) != 0) continue; // trams only
    if (!v["latitude"].is<float>() || !v["longitude"].is<float>()) continue;

    int line = lineFor(v["route_id"] | -1);
    const char *label = v["label"] | "";
    const char *tripIdStr = v["trip_id"] | "";

    // Parse the trip_id to get the direction
    const char *sep = strrchr(tripIdStr, '_'); // trip_id looks like "41_0"
    int direction = sep ? atoi(sep + 1) : -1;   // 0 - outbound, 1 - inbound
    
    int number = v["label"] | -1;
    bool special = cfg.special[0] && cfg.specialCount &&
                   (!strcmp(label, cfg.special) || number == atoi(cfg.special));
    if (line < 0 && !special) continue;

    time_t seen = parseIso(v["timestamp"].as<const char *>());
    if (clockOk && seen && now - seen > MAX_AGE_S) continue;

    int led = nearestStation(v["latitude"].as<float>(), v["longitude"].as<float>(), line, direction);
    if (led < 0) continue;
    if (special) {
      santaLed = led;
      Serial.printf("Special tram at LED %d\n", led);
    } else {
      atStation[led] |= 1 << line;
    }
    shown++;
  }
  Serial.printf("Trams shown: %d, Wi-Fi %d dBm, free heap %u\n",
                shown, WiFi.RSSI(), (unsigned)ESP.getFreeHeap());
  return true;
}

uint64_t clockMs() {
  struct timeval tv;
  gettimeofday(&tv, nullptr);
  return (uint64_t)tv.tv_sec * 1000 + tv.tv_usec / 1000;
}

void render() {
  uint32_t tick = clockMs() / BLINK_MS;
  for (int i = 0; i < NUM_LEDS; i++) {
    uint8_t here[MAX_LINES], n = 0;
    for (int l = 0; l < cfg.count; l++)
      if (atStation[i] & ~hiddenLines & (1 << l)) here[n++] = l;
    leds[i] = n ? CRGB(cfg.lines[here[tick % n]].color) : CRGB(CRGB::Black);
  }

  if (santaLed >= 0 && cfg.specialCount)
    leds[santaLed] = CRGB(cfg.specialColors[(clockMs() / 250) % cfg.specialCount]);

  // error handling: red = no Wi-Fi, orange = no fresh data
  const int STATUS_LED = 0;
  bool blinkOn = (clockMs() / 100) % 2;
  if (WiFi.status() != WL_CONNECTED) {
    leds[STATUS_LED] = blinkOn ? CRGB::Red : CRGB::Black;
  } else if (!isNight() && millis() - lastGoodPoll > cfg.pollSeconds * 1000UL + 15000UL) {
    leds[STATUS_LED] = blinkOn ? CRGB::Orange : CRGB::Black;
  }

  if (!lightsOn) fill_solid(leds, NUM_LEDS, CRGB::Black);
  FastLED.setBrightness(userBri ? userBri : cfg.brightness);
  FastLED.show();
}

// First start (no key yet) always opens the setup page
void connectWiFi() {
  apiKey = prefs.getString("key", "");
  WiFiManagerParameter keyField("tranzy", "Tranzy API key (leave empty to keep)", "", 64);
  WiFiManager wm;
  wm.addParameter(&keyField);

  WiFi.onEvent([](WiFiEvent_t e, WiFiEventInfo_t i) {
    WiFi.setTxPower(WIFI_POWER_8_5dBm);
  }, ARDUINO_EVENT_WIFI_STA_START);
  wm.setAPCallback([](WiFiManager *) {
    WiFi.setTxPower(WIFI_POWER_8_5dBm);
  });

  WiFi.mode(WIFI_STA);  
  WiFi.setTxPower(WIFI_POWER_8_5dBm);
  WiFi.setSleep(false);
  WiFi.setAutoReconnect(false);

  static String info = "<p>After setup, open <b>http://" + boardName() + ".local</b></p>";
  static WiFiManagerParameter infoText(info.c_str());
  wm.addParameter(&infoText);
  wm.setConfigPortalTimeout(180);
  wm.setConnectTimeout(15);
  wm.setConnectRetries(3);

  Serial.printf("[WIFI] Pre-connect TX enum=%d (8.5dBm=%d)\n",
                (int)WiFi.getTxPower(), WiFi.getTxPower() == WIFI_POWER_8_5dBm);

  bool ok = apiKey.length() ? wm.autoConnect(AP_NAME)
                            : wm.startConfigPortal(AP_NAME);
  if (strlen(keyField.getValue())) {
    apiKey = keyField.getValue();
    apiKey.trim();
    prefs.putString("key", apiKey);
  }
  if (!ok || !apiKey.length()) ESP.restart();

  WiFi.setTxPower(WIFI_POWER_8_5dBm);
  Serial.printf("[WIFI] Connected TX enum=%d (8.5dBm=%d) RSSI=%d\n",
                (int)WiFi.getTxPower(), WiFi.getTxPower() == WIFI_POWER_8_5dBm, WiFi.RSSI());
}

volatile bool animating = false;
volatile bool animDone = true;

void bootTask(void *) {
  int i = 0;
  while (animating) {
    fadeToBlackBy(leds, NUM_LEDS, 60);
    if (i < NUM_LEDS) leds[i] = CRGB::Blue;
    FastLED.show();
    i = (i + 1) % (NUM_LEDS + 10);
    vTaskDelay(pdMS_TO_TICKS(35));
  }
  FastLED.clear(true);
  animDone = true;
  vTaskDelete(NULL);
}

void connectedBlink(){
  for(int i = 0; i < 4; i++){
    fill_solid(leds, NUM_LEDS, CRGB::Green);
    FastLED.show();
    delay(250);
    FastLED.clear(true);
    delay(200);
  }
}

// Hold BOOT for 3 seconds to forget the saved Wi-Fi
void checkResetButton() {
  static uint32_t pressedAt = 0;
  if (digitalRead(BUTTON_PIN) == HIGH) { pressedAt = 0; return; }
  if (pressedAt == 0) pressedAt = millis();
  if (millis() - pressedAt > 3000) {
    WiFiManager wm;
    wm.resetSettings();
    ESP.restart();
  }
}

bool isNight() {
  time_t now = time(nullptr);
  if (now <= 1700000000) return false; // NTP nesincronizat
  struct tm t;
  gmtime_r(&now, &t);
  int utcMin = t.tm_hour * 60 + t.tm_min;
  return utcMin >= (22 * 60 + 30) || utcMin < (2 * 60 + 30); // 22:30 - 02:30 UTC
}

void setup() {
  Serial.begin(115200);
  prefs.begin("tram");
  loadSavedConfig();

  FastLED.addLeds<WS2812B, LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(cfg.brightness);
  FastLED.setDither(0);
  FastLED.setMaxPowerInVoltsAndMilliamps(5, 750);
  clearStations();
  FastLED.show();

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  animating = true;
  animDone = false;
  xTaskCreate(bootTask, "boot", 4096, NULL, 1, NULL);

  connectWiFi();

  animating = false;
  while (!animDone) delay(5);   // let the last frame finish

  connectedBlink();
  WiFi.setAutoReconnect(true);
  configTime(0, 0, "pool.ntp.org", "time.google.com"); // UTC
  webBegin();
}

void loop() {
  checkResetButton();
  web.handleClient();
  uint32_t ms = millis();
  uint32_t pollMs = isNight() ? 600000UL : cfg.pollSeconds * 1000UL; // 10 min at night, otherwise configured

  if (WiFi.status() == WL_CONNECTED) {
    if (lastConfig == 0 || ms - lastConfig >= CONFIG_MS) {
      lastConfig = ms ? ms : 1;
      refreshConfig();
      checkFirmware();
    }
    uint32_t slot = time(nullptr) / (pollMs / 1000);
    if (!polledOnce || slot != lastPoll) {
      polledOnce = true;
      lastPoll = slot;
      if (pollVehicles()) lastGoodPoll = millis();
      else Serial.println("Poll failed");
    }
  }

  if (millis() - lastGoodPoll > max((uint32_t)150000, 3 * (cfg.pollSeconds * 1000UL))) clearStations();
  render();
  delay(20);
}
