# Weather-Clock
# Project Info Checklist

**Project Name:** Desk Clock 

**Hardware Used:**
1. ESP32 Dev board
2. 2.24'' OLED
3. 2x AA Batteries OR use a powerbank and connect it to your ESP32
4. Jumper Wires 
5. Mini Breadboard 

**Key Features:**
* Real-Time Clock (NTP): Synchronizes local time automatically via Network Time Protocol.
* Live Weather Data: Queries the OpenWeatherMap API for live temperature and weather        descriptions.
* Wi-Fi Redundancy:** Built-in multi-network support with automatic failover connection logic.
* Low-Power Display UI: Rendered cleanly on a monochrome OLED using the high-performance `U8g2` library.

**Software & Libraries**
* Language: C++ / Arduino Framework
* IDE: VS Code / Arduino IDE
* Libraries Used:
  * `WiFi.h` & `HTTPClient.h` – Network management and HTTP requests
  * `ArduinoJson.h` – Efficient JSON parsing of weather API payloads
  * `U8g2lib.h` – Custom graphics and font rendering for OLED screens

**Project Structure**
```text
weather-Clock/
├── weather_clock.ino   # Main application logic & UI rendering
└── README.md           # Project documentation
```
**Hardware Setup**
```text
 OLED            ESP32
 GND  -------->  GND
 VCC  -------->  3V3
 SCL  -------->  GPIO22
 SDA  -------->  GPIO21
 * Feel free to connect the components directly or use breadboard to create junctions.
```
**Setup / Credentials Note:**

* ArduinoIDE was used for code editing.
* Please replace wifi password and API keys with your own credentials before uploading code (look for):

```cpp
// --- Configuration & Credentials ---
const char* primary_ssid = "YOUR_WIFI_SSID";
const char* primary_pass = "YOUR_WIFI_PASSWORD";

String apiKey = "YOUR_OPENWEATHERMAP_API_KEY";
String city   = "YOUR_CITY_NAME";
``` 
