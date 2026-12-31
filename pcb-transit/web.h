#pragma once
// control brightness, visible lines, lights on/off, restart
#include <WebServer.h>
#include <ESPmDNS.h>
#include <WiFi.h>

// e.g. "tramvai-a1b2", different for every board
String boardName() {
  String mac = WiFi.macAddress();   // AA:BB:CC:DD:EE:FF
  String n = "tramvai-" + mac.substring(12, 14) + mac.substring(15, 17);
  n.toLowerCase();
  return n;
}

WebServer web(80);

uint8_t  userBri = 0;       // 0 = default
uint16_t hiddenLines = 0;   // one bit per line
bool     lightsOn = true;

void webRoot() {
  String h = F("<!doctype html><meta charset=utf-8>"
               "<meta name=viewport content='width=device-width,initial-scale=1'>"
               "<title>Tramvai Karta</title>"
               "<style>body{font:18px sans-serif;max-width:420px;margin:auto;padding:16px}"
               "label{display:block;padding:6px 0}button{font:inherit;padding:12px;width:100%}"
               "input[type=range]{width:100%}</style>"
               "<h2>Tramvai Karta</h2><form method=post action=/save>");
  h += "<label><input type=checkbox name=on" + String(lightsOn ? " checked" : "") + "> Lumini pornite</label>";
  h += "<label><input type=checkbox name=auto" + String(userBri ? "" : " checked") + "> Luminozitate automata (din GitHub)</label>";
  h += "<label>Luminozitate manuala<input type=range name=bri min=5 max=80 value=" +
       String(userBri ? userBri : cfg.brightness) + "></label><h3>Linii</h3>";
  for (int i = 0; i < cfg.count; i++)
    h += "<label><input type=checkbox name=l" + String(i) + ((hiddenLines & (1 << i)) ? "" : " checked") +
         "> Linia " + cfg.lines[i].name + "</label>";
  h += F("<button>Salveaza</button></form><br>"
         "<form method=post action=/restart><button>Reporneste placa</button></form>");
  web.send(200, "text/html", h);
}

void webSave() {
  lightsOn = web.hasArg("on");
  userBri = web.hasArg("auto") ? 0 : constrain(web.arg("bri").toInt(), 5, 80);
  hiddenLines = 0;
  for (int i = 0; i < cfg.count; i++)
    if (!web.hasArg("l" + String(i))) hiddenLines |= 1 << i;

  prefs.putBool("on", lightsOn);
  prefs.putUChar("bri", userBri);
  prefs.putUShort("hide", hiddenLines);

  web.sendHeader("Location", "/");
  web.send(303);
}

void webRestart() {
  web.send(200, "text/plain", "Repornesc...");
  delay(500);
  ESP.restart();
}

void webBegin() {
  lightsOn = prefs.getBool("on", true);
  userBri = prefs.getUChar("bri", 0);
  hiddenLines = prefs.getUShort("hide", 0);

  web.on("/", HTTP_GET, webRoot);
  web.on("/save", HTTP_POST, webSave);
  web.on("/restart", HTTP_POST, webRestart);
  web.begin();
  
  if (MDNS.begin(boardName().c_str())) {
    MDNS.addService("http", "tcp", 80);
    Serial.println("Or: http://" + boardName() + ".local");
  }
  
  Serial.print("Control page: http://");
  Serial.println(WiFi.localIP());
}