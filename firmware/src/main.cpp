#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <DHTesp.h>
#include <time.h>
#include "secrets.h"   // créé par scripts/setup.py

// FLOOR_ID, ZONE_ID et DEVICE_ID viennent de platformio.ini
const char* BUILDING_ID = "hotel-abj";
const char* MQTT_HOST = "host.wokwi.internal";   // votre ordinateur, vu depuis Wokwi
const uint16_t MQTT_PORT = 1883;
const int DHT_PIN = 15;
const int PIR_PIN = 13;
const unsigned long PERIOD_MS = 5000;

WiFiClient net;
PubSubClient mqtt(net);
DHTesp dht;
String baseTopic;
uint32_t sequenceNo = 0;
unsigned long lastSend = 0;

void connectWifi() {
  if (WiFi.status() == WL_CONNECTED) return;
  Serial.print("WiFi");
  WiFi.begin("Wokwi-GUEST", "", 6);
  while (WiFi.status() != WL_CONNECTED) { delay(250); Serial.print("."); }
  Serial.println(" connecté");
}

void connectMqtt() {
  String status = baseTopic + "/status";
  while (!mqtt.connected()) {
    connectWifi();
    // Last Will : le broker publie "offline" si l'ESP32 disparaît
    if (mqtt.connect(DEVICE_ID, DEVICE_ID, MQTT_PASSWORD, status.c_str(), 1, true, "offline")) {
      mqtt.publish(status.c_str(), "online", true);
      Serial.println("MQTT connecté");
    } else {
      Serial.printf("MQTT échec, code %d\n", mqtt.state());
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  dht.setup(DHT_PIN, DHTesp::DHT22);
  baseTopic = String("hotel/") + BUILDING_ID + "/" + FLOOR_ID + "/" + ZONE_ID + "/" + DEVICE_ID;
  connectWifi();
  configTime(0, 0, "pool.ntp.org", "time.google.com");   // UTC
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setBufferSize(512);
}

void loop() {
  if (!mqtt.connected()) connectMqtt();
  mqtt.loop();
  if (millis() - lastSend < PERIOD_MS) return;
  lastSend = millis();

  TempAndHumidity v = dht.getTempAndHumidity();
  if (isnan(v.temperature) || isnan(v.humidity)) { Serial.println("Erreur DHT22"); return; }

  struct tm t;
  if (!getLocalTime(&t, 100)) { Serial.println("Attente de l'heure NTP"); return; }
  char stamp[25];
  strftime(stamp, sizeof(stamp), "%Y-%m-%dT%H:%M:%SZ", &t);

  JsonDocument doc;
  doc["building_id"] = BUILDING_ID;
  doc["floor_id"] = FLOOR_ID;
  doc["zone_id"] = ZONE_ID;
  doc["device_id"] = DEVICE_ID;
  doc["sequence"] = ++sequenceNo;   // un échec d'envoi laisse un trou : perte visible
  doc["temperature"] = round(v.temperature * 10) / 10.0;
  doc["humidity"] = round(v.humidity * 10) / 10.0;
  doc["presence"] = digitalRead(PIR_PIN) == HIGH;
  doc["timestamp"] = stamp;

  char payload[384];
  serializeJson(doc, payload);
  bool ok = mqtt.publish((baseTopic + "/telemetry").c_str(), payload);
  Serial.printf("%s %s\n", ok ? "ENVOYE" : "ECHEC", payload);
}
