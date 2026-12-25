#pragma once
// Used until the board has downloaded config.json from GitHub.
const char DEFAULT_CONFIG[] = R"json(
{
  "brightness": 20,
  "pollSeconds": 30,
  "fw": 1,
  "lines": [
    { "name": "1",  "id": 41,  "color": "#FF0080" },
    { "name": "3",  "id": 81,  "color": "#00FF00" },
    { "name": "5",  "id": 85,  "color": "#FF4000" },
    { "name": "6",  "id": 19,  "color": "#8000FF" },
    { "name": "7",  "id": 105, "color": "#0000FF" },
    { "name": "8",  "id": 13,  "color": "#FFA000" },
    { "name": "9",  "id": 23,  "color": "#80FF40" },
    { "name": "11", "id": 18,  "color": "#FF0000" },
    { "name": "13", "id": 1,   "color": "#00FFFF" }
  ],
  "only": {
    "44": ["8"]
  }
}
)json";
