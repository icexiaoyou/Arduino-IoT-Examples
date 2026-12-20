// Copyright (c) 2026 Yu Junzhan
// SPDX-License-Identifier: MIT
#include <SPI.h>

// Classic ESP32 DevKit (VSPI), not C3/S3
constexpr int CS_PIN = 27;
void setup() {
  Serial.begin(115200);
  pinMode(CS_PIN, OUTPUT);
  digitalWrite(CS_PIN, HIGH);
  SPI.begin(18, 19, 23, CS_PIN);
}

void loop() {
  byte b[4];
  SPI.beginTransaction(SPISettings(100000, MSBFIRST, SPI_MODE0));
  digitalWrite(CS_PIN, LOW);
  SPI.transfer(0xA5);
  for (byte i = 0; i < 4; i++) {
    delayMicroseconds(100);
    b[i] = SPI.transfer(0);
  }
  digitalWrite(CS_PIN, HIGH);
  SPI.endTransaction();
  if (b[0] == 1 && b[2] <= 100 && (b[0] ^ b[1] ^ b[2]) == b[3])
    Serial.printf("T=%d C, RH=%u %%\n", (int8_t)b[1], b[2]);
  else
    Serial.println("Sample unavailable; retrying");
  delay(2300);
}
