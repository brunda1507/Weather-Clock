#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <U8g2lib.h>
#include <time.h>


const char* primary_ssid     = "YOUR WIFI NAME HERE";
const char* primary_password = "YOUR PASSWORD HERE";
const char* backup_ssid      = "YOUR BACKUP WIFI NAME HERE";
const char* backup_password  = "YOUR BACKUP WIFI PASSWORD HERE";


const char* apiKey = "YOUR API KEY HERE";
const char* city   = "YOUR CITY NAME HERE";


U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R2, U8X8_PIN_NONE);


float temp = 0;
String weatherDesc = "";
unsigned long lastWeatherFetch = 0;
unsigned long lastClockUpdate = 0;
const unsigned long weatherInterval = 300000;


void drawScreen() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) return;


  char timeStr[6];
  strftime(timeStr, sizeof(timeStr), "%H:%M", &timeinfo);
  char dateStr[16];
  strftime(dateStr, sizeof(dateStr), "%a %d %b", &timeinfo);
  char tempStr[10];
  sprintf(tempStr, "%.1fC", temp);


  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_logisoso24_tf);
  u8g2.drawStr(0, 28, timeStr);
  u8g2.setFont(u8g2_font_6x10_tf);
  u8g2.drawStr(0, 42, dateStr);
  u8g2.drawStr(90, 42, tempStr);
  u8g2.drawStr(0, 56, weatherDesc.c_str());
  u8g2.drawStr(110, 56, "W");
  u8g2.sendBuffer();
}


void fetchWeather() {
  HTTPClient http;
  String url = "http://api.openweathermap.org/data/2.5/weather?q="
               + String(city)
               + "&appid=" + String(apiKey)
               + "&units=metric";
  http.begin(url);
  int httpCode = http.GET();
  if (httpCode == 200) {
    String payload = http.getString();
    DynamicJsonDocument doc(1024);
    deserializeJson(doc, payload);
    temp = doc["main"]["temp"];
    weatherDesc = doc["weather"][0]["main"].as<String>();
    Serial.println("Weather fetched!");
    Serial.println(weatherDesc);
    Serial.println(temp);
  } else {
    Serial.print("Weather error: ");
    Serial.println(httpCode);
  }
  http.end();
}


bool connectWiFi(const char* ssid, const char* password) {
  Serial.print("Trying: ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    attempts++;
    Serial.print(".");
  }
  Serial.println();
  return WiFi.status() == WL_CONNECTED;
}


void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_OFF);
  delay(1000);
  WiFi.mode(WIFI_STA);
  WiFi.disconnect(true);
  delay(1000);


  u8g2.begin();
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x10_tf);
  u8g2.drawStr(0, 20, "Connecting...");
  u8g2.sendBuffer();


  bool connected = connectWiFi(primary_ssid, primary_password);
  if (!connected) {
    u8g2.clearBuffer();
    u8g2.drawStr(0, 20, "Trying backup...");
    u8g2.sendBuffer();
    connected = connectWiFi(backup_ssid, backup_password);
  }


  if (connected) {
    Serial.println("WiFi connected!");
    Serial.println(WiFi.localIP());
    u8g2.clearBuffer();
    u8g2.drawStr(0, 20, "WiFi Connected!");
    u8g2.drawStr(0, 35, "Syncing time...");
    u8g2.sendBuffer();
    configTime(19800, 0, "pool.ntp.org");
    delay(2000);
    fetchWeather();
    lastWeatherFetch = millis();
    lastClockUpdate = millis();
  } else {
    Serial.println("All WiFi FAILED");
    u8g2.clearBuffer();
    u8g2.drawStr(0, 20, "WiFi Failed!");
    u8g2.drawStr(0, 35, "Check credentials");
    u8g2.sendBuffer();
  }
}


void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    unsigned long now = millis();
    if (now - lastWeatherFetch >= weatherInterval) {
      fetchWeather();
      lastWeatherFetch = now;
    }
    if (now - lastClockUpdate >= 1000) {
      drawScreen();
      lastClockUpdate = now;
    }
  } else {
    Serial.println("Reconnecting...");
    WiFi.disconnect(true);
    delay(1000);
    bool connected = connectWiFi(primary_ssid, primary_password);
    if (!connected) connected = connectWiFi(backup_ssid, backup_password);
    if (connected) {
      configTime(19800, 0, "pool.ntp.org");
      delay(2000);
      fetchWeather();
      lastWeatherFetch = millis();
    }
  }
  delay(100);
}

