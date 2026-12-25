#pragma once
#include <HTTPClient.h>
#include <HTTPUpdate.h>
#include <Preferences.h>
#include <WiFiClientSecure.h>

Preferences prefs;

// Last downloaded config if there is one, otherwise the built-in one
void loadSavedConfig() {
  applyConfig(DEFAULT_CONFIG);
  String saved = prefs.getString("cfg", "");
  if (saved.length()) applyConfig(saved.c_str());
}

void refreshConfig() {
  WiFiClientSecure client;
  client.useBuiltinCACertBundle();   // verify that it really is GitHub
  HTTPClient http;
  http.setTimeout(10000);
  if (!http.begin(client, REPO_URL "config-iasi.json")) return;
  int code = http.GET();
  String body = code == HTTP_CODE_OK ? http.getString() : String();
  http.end();

  if (!body.length() || !applyConfig(body.c_str())) {
    Serial.printf("config.json not applied (HTTP %d)\n", code);
    return;
  }
  if (body != prefs.getString("cfg", "")) {
    prefs.putString("cfg", body);
    Serial.println("NEW config applied:");
    Serial.println(body);
  } else {
    Serial.println("config unchanged");
  }
}

// Installs firmware.bin when config.json announces a newer version
void checkFirmware() {
  if (cfg.fw <= FW_VERSION) return;

  // At most 3 attempts per version, so a wrong file can't loop forever
  int tries = prefs.getInt("otaVer", 0) == cfg.fw ? prefs.getInt("otaTries", 0) : 0;
  if (tries >= 3) return;
  prefs.putInt("otaVer", cfg.fw);
  prefs.putInt("otaTries", tries + 1);

  fill_solid(leds, NUM_LEDS, CRGB::Purple);   // updating, do not unplug
  FastLED.show();
  WiFiClientSecure client;
  client.useBuiltinCACertBundle();
  if (httpUpdate.update(client, REPO_URL "firmware.bin") == HTTP_UPDATE_FAILED)
    Serial.printf("Update failed: %s\n", httpUpdate.getLastErrorString().c_str());
}
