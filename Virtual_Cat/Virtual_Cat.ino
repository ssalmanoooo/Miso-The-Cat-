#include <Arduino.h>
#include <WiFi.h>
#include <WiFiManager.h>
#include <WebServer.h>
#include <Preferences.h>
#include "cat_page.h"

constexpr int kSensorPin = 27;
constexpr int kFeedButtonPin = 25;
constexpr unsigned long kDebounceMs = 50;

struct Input {
  int pin;
  int reading = HIGH;
  int stable = HIGH;
  unsigned long changedAt = 0;
  bool armed = false;

  void begin(int mode) {
    pinMode(pin, mode);
    reading = stable = digitalRead(pin);
    armed = stable == HIGH;
    changedAt = millis();
  }

  bool pressed(unsigned long now) {
    const int value = digitalRead(pin);
    if (value != reading) {
      reading = value;
      changedAt = now;
    }
    if (reading != stable && now - changedAt >= kDebounceMs) {
      stable = reading;
      if (stable == HIGH) {
        armed = true;
      } else if (armed) {
        armed = false;
        return true;
      }
    }
    return false;
  }
};

Input sensor{kSensorPin};
Input button{kFeedButtonPin};
WebServer server(80);
Preferences storage;
uint32_t pets = 0;
uint32_t feeds = 0;
uint32_t bootId;
bool dirty = false;
unsigned long savedAt = 0;
unsigned long lastReconnect = 0;

void setup() {
  Serial.begin(115200);
  sensor.begin(INPUT);
  button.begin(INPUT_PULLUP);
  // No actuator output is used in this project.
  pinMode(18, INPUT);
  pinMode(26, INPUT);
  storage.begin("virtual-cat", false);
  pets = storage.getUInt("pets", 0);
  feeds = storage.getUInt("feeds", 0);
  bootId = esp_random();
  WiFi.mode(WIFI_STA);
  WiFiManager pairing;
  pairing.setConfigPortalTimeout(180);
  Serial.println("Wi-Fi setup if needed: join Miso-Cat-Setup / misocat25");
  if (!pairing.autoConnect("Miso-Cat-Setup", "misocat25")) ESP.restart();
  WiFi.setAutoReconnect(true);

  // Reinitialize after Wi-Fi setup so a held input cannot cause a phantom event.
  sensor.begin(INPUT);
  button.begin(INPUT_PULLUP);
  server.on("/", HTTP_GET, []() {
    server.sendHeader("Cache-Control", "no-store");
    server.send_P(200, "text/html; charset=utf-8", CAT_PAGE);
  });
  server.on("/api/state", HTTP_GET, []() {
    char json[180];
    snprintf(json, sizeof(json),
      "{\"boot\":%lu,\"pets\":%lu,\"feeds\":%lu,\"detected\":%s}",
      (unsigned long)bootId, (unsigned long)pets, (unsigned long)feeds,
      sensor.stable == LOW ? "true" : "false");
    server.sendHeader("Cache-Control", "no-store");
    server.send(200, "application/json", json);
  });
  server.onNotFound([]() { server.send(404, "text/plain", "Not found"); });
  server.begin();
  Serial.print("CAT PAGE: http://");
  Serial.println(WiFi.localIP());
  savedAt = millis();
}

void loop() {
  const unsigned long now = millis();
  if (sensor.pressed(now)) {
    pets++;
    dirty = true;
    Serial.printf("PET: %lu\n", (unsigned long)pets);
  }
  if (button.pressed(now)) {
    feeds++;
    dirty = true;
    Serial.printf("FEED: %lu\n", (unsigned long)feeds);
  }
  server.handleClient();
  if (dirty && now - savedAt >= 10000) {
    storage.putUInt("pets", pets);
    storage.putUInt("feeds", feeds);
    dirty = false;
    savedAt = now;
  }
  if (WiFi.status() != WL_CONNECTED && now - lastReconnect >= 10000) {
    lastReconnect = now;
    WiFi.reconnect();
  }
  delay(1);
}
