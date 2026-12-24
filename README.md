<div align="center">
  <h1>Tramvai Karta</h1>
  <p>
    <strong>A live LED map of the Iași trams, on a custom PCB.</strong>
  </p>
  <p>
    <img src="https://img.shields.io/badge/ESP32--C3-SuperMini-E7352C?style=flat-square&logo=espressif&logoColor=white" alt="ESP32-C3">
    <img src="https://img.shields.io/badge/Arduino-C++-00979D?style=flat-square&logo=arduino&logoColor=white" alt="Arduino">
    <img src="https://img.shields.io/badge/WS2812B-61_LEDs-8000FF?style=flat-square" alt="61 LEDs">
    <img src="https://img.shields.io/badge/Data-Tranzy_OpenData-00ADEF?style=flat-square" alt="Tranzy OpenData">
  </p>

  <p>
    <a href="#-getting-started">Getting Started</a> •
    <a href="#installation">Installation</a> •
    <a href="#configuration">Configuration</a> •
    <a href="#over-the-air-updates">Updates</a>
  </p>
</div>

<br>

---

Each LED is a tram station. When a tram is near a station, its LED lights up in the color of the line.

## 🚀 Getting Started

### Prerequisites
- The map PCB (61 WS2812B-2020 LEDs)
- An ESP32-C3 SuperMini soldered on it (LED data on GPIO4)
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
2. Open `pcb-transit/pcb-transit.ino` in Arduino IDE.
3. If you forked the project, set `REPO_URL` in `pcb-transit/settings.h` to **your** repository. Otherwise your board takes its settings and firmware from this one.
4. Select these options under **Tools**:
   ```
   Board:            ESP32C3 Dev Module
   USB CDC On Boot:  Enabled
   Partition Scheme: Minimal SPIFFS (1.9MB APP with OTA)
   ```
5. Upload over USB.
6. On your phone, join the `TramMap-Setup` network, choose your Wi-Fi and enter your Tranzy key. The key is stored only on the board.

After a blue trail and four green blinks, the trams appear.

## Configuration
Boards read `config-iasi.json` from this repository, so most changes need no re-flashing.

| Field | Meaning |
|---|---|
| `brightness` | 5 to 80 |
| `pollSeconds` | Time between data requests, 15 to 600 |
| `lines` | Name, Tranzy route ID and color of each line |
| `only` | Which lines stop at an LED, e.g. `"44": ["8"]` |
| `special` | Fleet number and colors of a special tram |
| `fw` | Newest firmware version available |

LED numbers and station coordinates are in `pcb-transit/static.h`.

## Over-the-air updates
1. Raise `FW_VERSION` in `settings.h`.
2. **Sketch → Export Compiled Binary**.
3. Rename the file ending in `.ino.bin` to `firmware.bin` and upload it to the top level of the repository.
4. Set `"fw"` in `config-iasi.json` to the same number.

The board turns purple while updating. Do not unplug it. Test on one board over USB first.

## Quick status guide
| What you see | Meaning |
|---|---|
| Blue trail | Connecting, or waiting for Wi-Fi setup |
| First LED blinking red | Wi-Fi lost |
| First LED blinking orange | No fresh data |
| Whole board purple | Updating |

Holding **BOOT** for 3 seconds, while trams are shown, forgets the saved Wi-Fi.

### Small hardware note
The current board revision has exposed copper along the river artwork. Cover those spots with insulating tape or clear lacquer.

### One last thing
If the board behaves strangely, open the Serial Monitor at 115200.

This is a personal project, not affiliated with or endorsed by CTP Iași or Tranzy. It uses [FastLED](https://github.com/FastLED/FastLED), [ArduinoJson](https://arduinojson.org) and [WiFiManager](https://github.com/tzapu/WiFiManager).

### Contributing
Suggestions and pull requests are welcome. Please do not include API keys or compiled `.bin` files in pull requests.
