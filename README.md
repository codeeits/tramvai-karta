<div align="center">
  <h1>Tramvai Karta</h1>
  <p>
    <strong>A live LED map of your city's public transport.</strong>
  </p>
  <p>
    <img src="https://img.shields.io/badge/ESP32--C3-SuperMini-E7352C?style=flat-square&logo=espressif&logoColor=white" alt="ESP32-C3">
    <img src="https://img.shields.io/badge/Arduino-C++-00979D?style=flat-square&logo=arduino&logoColor=white" alt="Arduino">
    <img src="https://img.shields.io/badge/LEDs-WS2812B-8000FF?style=flat-square" alt="WS2812B LEDs">
    <img src="https://img.shields.io/badge/Data-Tranzy_OpenData-00ADEF?style=flat-square" alt="Tranzy OpenData">
  </p>

  <p>
    <a href="#-getting-started">Getting Started</a> •
    <a href="#installation">Installation</a> •
    <a href="#adapting-it-to-your-city">Your City</a> •
    <a href="#configuration">Configuration</a> •
    <a href="#over-the-air-updates">Updates</a> •
    <a href="#license">License</a>
  </p>
</div>

<br>

---

Each LED is a station. When a vehicle is near a station, its LED lights up in the color of the line.

Build it on your own PCB, or with a WS2812B strip or string behind a printed map. It works with cities that publish live data through [Tranzy OpenData](https://tranzy.ai).

<p align="center">
  <img src="https://github.com/user-attachments/assets/9cdfd531-b9c5-4276-978c-8b8290902aa9" alt="one" width="80%">
</p>

<p align="center">
  <img src="https://github.com/user-attachments/assets/4514d7d1-a90e-4aae-b3c1-a34e91f0d71e" alt="top" width="48%">
  <img src="https://github.com/user-attachments/assets/1d5f1467-1a68-4474-87e0-0158b3792fa6" alt="close-up" width="48%">
</p>

## For sale

I'm selling my **remaining 4 boards**, set up for **Iași trams**.

- **Price:** 300 RON (~56 EUR, ~59 USD, at the BNR rate of 31 December 2026)
- **Includes:** The board with an ESP32-C3 SuperMini soldered to it.
- **Contact:** mail@its-codee.com, Instagram: [@codeeits](https://instagram.com/codeeits)

You'll need a 2.4 GHz Wi-Fi network, a 5 V USB charger, a USB-C cable and your own free [Tranzy](https://tranzy.ai) API key. Boards get their settings and firmware updates from this repository. To use a different one, change `REPO_URL` and re-upload the code over USB.

## 🚀 Getting Started

### Prerequisites
- WS2812B-compatible LEDs, one per station, on any board or strip
- An ESP32 board (tested on the ESP32-C3 SuperMini)
- A USB-C cable and a 5 V USB charger
- A 2.4 GHz Wi-Fi network
- Your own [Tranzy OpenData](https://tranzy.ai) API key
- Arduino IDE with the ESP32 board package
- Libraries: FastLED, ArduinoJson 7.x, WiFiManager (tzapu)

### Installation
1. Clone the repository:
   ```bash
   git clone https://github.com/codeeits/tramvai-karta.git
   cd tramvai-karta
   ```
2. [Adapt it to your city](#adapting-it-to-your-city), then open `pcb-transit/pcb-transit.ino` in Arduino IDE.
3. If you forked the project, set `REPO_URL` in `pcb-transit/settings.h` to **your** repository. Otherwise your board takes its settings and firmware from this one.
4. Select these options under **Tools** (shown for the ESP32-C3; pick your own board if different):
   ```
   Board:            ESP32C3 Dev Module
   USB CDC On Boot:  Enabled
   Partition Scheme: Minimal SPIFFS (1.9MB APP with OTA)
   ```
5. Upload over USB.
6. On your phone, join the `TramvaiKarta-Setup` network, choose your Wi-Fi and enter your Tranzy key. The key is stored only on the board.

After successfully connecting, and after four green blinks, the vehicles appear.

## Adapting it to your city
The repository ships with **Iași trams** as the example.

| What to change | Where |
|---|---|
| Number of LEDs, data pin, button pin | `NUM_LEDS`, `LED_PIN`, `BUTTON_PIN` in `pcb-transit/settings.h` |
| City / transport operator | `AGENCY_ID` in `pcb-transit/settings.h` (the Tranzy agency ID) |
| Stations: LED number, latitude, longitude | `STATIONS` in `pcb-transit/static.h` |
| Lines, colors, station rules | `config-iasi.json`, with a copy in `pcb-transit/defaults.h` |
| Vehicle type (trams by default) | the `vehicle_type` check in `pcb-transit.ino` |

`STATIONS` must have exactly `NUM_LEDS` entries, numbered from 0, or the sketch will not compile. Up to 16 lines are supported.

The current limit is set to 750 mA in `pcb-transit.ino`. Change it to suit your LEDs and power supply.

## Configuration
Boards read `config-iasi.json` from this repository, so most changes need no re-flashing.

| Field | Meaning |
|---|---|
| `brightness` | 5 to 80 |
| `pollSeconds` | Time between data requests, 15 to 600 |
| `lines` | Name, Tranzy route ID and color of each line |
| `only` | Which lines stop at an LED, e.g. `"44": ["8"]` |
| `onlyDir` | Direction that stops at an LED: `0` (outbound) or `1` (inbound), e.g. `"5": "0"`. Or list lines per direction: `"53": { "0": ["1", "5"], "1": ["7"] }` |
| `special` | Fleet number and colors of a special tram |
| `fw` | Newest firmware version available |

If you rename `config-iasi.json`, change the name in `pcb-transit/remote.h` too.

## Over-the-air updates
1. Raise `FW_VERSION` in `settings.h`.
2. **Sketch → Export Compiled Binary**.
3. Rename the file ending in `.ino.bin` to `firmware.bin` and upload it to the top level of the repository.
4. Set `"fw"` in `config-iasi.json` to the same number.

The board turns purple while updating. **Do not unplug it from power!!**. Test on one board over USB first.

## Quick status guide
| What you see | Meaning |
|---|---|
| Blue trail | Connecting, or waiting for Wi-Fi setup |
| LED 0 blinking red | Wi-Fi lost |
| LED 0 blinking orange | No fresh data |
| Whole board purple | Updating |

Holding **BOOT** for 3 seconds, while vehicles are shown, forgets the saved Wi-Fi.

## License

The firmware and software code in this repository are licensed under the **MIT License** (see the `LICENSE` file for details).

All hardware designs, PCB schematics, Gerbers, BOMs, and physical layouts are **proprietary and not included in this repository** — All Rights Reserved.

### One last thing
If the board behaves strangely, open the Serial Monitor at 115200.

This is a personal project, not affiliated with or endorsed by any transport operator or Tranzy. It uses [FastLED](https://github.com/FastLED/FastLED), [ArduinoJson](https://arduinojson.org) and [WiFiManager](https://github.com/tzapu/WiFiManager).

### Contributing
Suggestions and pull requests are welcome. Please do not include API keys or compiled `.bin` files in pull requests.

### A note on AI usage
Parts of the firmware were drafted or debugged with AI assistance to move faster, then reviewed and tested on the actual board. The brainstorming, PCB design, and prototyping were all done without AI.
