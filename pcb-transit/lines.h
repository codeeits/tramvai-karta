#pragma once
// Which lines exist, their colors, and which lines stop where.
#include <ArduinoJson.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 16

struct Line { int id; char name[6]; uint32_t color; };

struct LineConfig {
  Line lines[MAX_LINES];
  uint8_t count;
  uint16_t allowed[NUM_LEDS];   // one bit per line, filled from "only"
  uint8_t brightness;
  uint16_t pollSeconds;
  int fw;

  char special[8];
  uint32_t specialColors[4];
  uint8_t specialCount;
};

LineConfig cfg;

// Changes cfg only if the whole file is valid
bool applyConfig(const char *json) {
  JsonDocument doc;
  if (deserializeJson(doc, json)) return false;

  LineConfig c = {};
  for (JsonObject l : doc["lines"].as<JsonArray>()) {
    const char *name = l["name"] | "";
    const char *color = l["color"] | "";
    if (c.count >= MAX_LINES || !*name || strlen(color) != 7 || color[0] != '#') return false;
    Line &line = c.lines[c.count++];
    line.id = l["id"] | -1;
    strncpy(line.name, name, sizeof(line.name) - 1);
    line.color = strtoul(color + 1, nullptr, 16);
  }
  if (c.count == 0) return false;

  for (int i = 0; i < NUM_LEDS; i++) c.allowed[i] = 0xFFFF;   // default: every line stops
  for (JsonPair p : doc["only"].as<JsonObject>()) {
    int led = atoi(p.key().c_str());
    if (led < 0 || led >= NUM_LEDS) return false;
    c.allowed[led] = 0;
    for (JsonVariant v : p.value().as<JsonArray>()) {
      const char *name = v | "";
      for (int i = 0; i < c.count; i++)
        if (strcmp(c.lines[i].name, name) == 0) c.allowed[led] |= 1 << i;
    }
  }

  int b = doc["brightness"] | 20;
  int s = doc["pollSeconds"] | 30;
  c.brightness = b < 5 ? 5 : b > 80 ? 80 : b;
  c.pollSeconds = s < 15 ? 15 : s > 600 ? 600 : s;
  c.fw = doc["fw"] | 0;

  strncpy(c.special, doc["special"]["label"] | "", sizeof(c.special) - 1);
  for (JsonVariant v : doc["special"]["colors"].as<JsonArray>()) {
    const char *color = v | "";
    if (c.specialCount < 4 && strlen(color) == 7)
      c.specialColors[c.specialCount++] = strtoul(color + 1, nullptr, 16);
  }

  cfg = c;
  return true;
}

// Index in cfg.lines, or -1 if the route is not listed
int lineFor(int routeId) {
  for (int i = 0; i < cfg.count; i++)
    if (cfg.lines[i].id == routeId) return i;
  return -1;
}

bool stopsAt(int led, int line) { return cfg.allowed[led] & (1 << line); }
