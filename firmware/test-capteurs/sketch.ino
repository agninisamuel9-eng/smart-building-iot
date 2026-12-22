#include <DHTesp.h>

DHTesp dht;
const int DHT_PIN = 15;
const int PIR_PIN = 13;

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  dht.setup(DHT_PIN, DHTesp::DHT22);
}

void loop() {
  TempAndHumidity v = dht.getTempAndHumidity();
  Serial.printf("T=%.1f C  H=%.1f %%  presence=%d\n", v.temperature, v.humidity, digitalRead(PIR_PIN));
  delay(2000);
}
