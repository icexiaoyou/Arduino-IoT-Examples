// Copyright (c) 2026 Yu Junzhan
// SPDX-License-Identifier: MIT
#include <SPI.h>
#include <DHT11.h>
#include <util/atomic.h>

DHT11 sensor(2);
volatile uint8_t dataBytes[4] = {0, 0, 0, 0};
volatile uint8_t snapshot[4];
volatile byte pos = 4;

// A command latches one complete sample. The next four transfers read it.
ISR(SPI_STC_vect) {
  byte rx = SPDR;
  if (rx == 0xA5) {
    for (byte i = 0; i < 4; ++i) snapshot[i] = dataBytes[i];
    pos = 0;
  }
  SPDR = pos < 4 ? snapshot[pos++] : 0;
}

void setup() {
  pinMode(SS, INPUT_PULLUP);
  pinMode(MISO, OUTPUT);
  SPCR = _BV(SPE) | _BV(SPIE);
}

void loop() {
  delay(2000);
  int t = 0, h = 0;
  byte ok = sensor.readTemperatureHumidity(t, h) == 0;
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    dataBytes[0] = ok;
    dataBytes[1] = (byte)t;
    dataBytes[2] = (byte)h;
    dataBytes[3] = ok ^ (byte)t ^ (byte)h;
  }
}
