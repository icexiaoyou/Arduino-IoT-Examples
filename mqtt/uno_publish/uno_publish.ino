// Copyright (c) 2026 Yu Junzhan
// SPDX-License-Identifier: MIT
#include <WiFiS3.h>
#include <ArduinoMqttClient.h>
#include "arduino_secrets.h"

WiFiClient tcp;
MqttClient mqtt(tcp);
unsigned long last = 0;
unsigned long seq = 0;
void setup() {
  Serial.begin(115200);
  mqtt.setId("uno-r4-lab-01");
  mqtt.setUsernamePassword(MQTT_USER, MQTT_PASSWORD);
}
void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    mqtt.stop();
    Serial.println("Joining WiFi");
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    delay(5000);
    return;
  }
  if (!mqtt.connected() && !mqtt.connect(MQTT_HOST, 1883)) {
    Serial.println(mqtt.connectError());
    delay(3000);
    return;
  }
  mqtt.poll();
  if (millis() - last >= 5000) {
    last = millis();
    mqtt.beginMessage("lab/uno/seq");
    mqtt.print(++seq);
    if (mqtt.endMessage()) Serial.println(seq);
  }
}
