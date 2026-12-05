#pragma once

#include <Arduino.h>
#include "01_Settings.h"

class LidarSensor {
public:
  void init() {
    Serial2.begin(LIDAR_BAUD_RATE, SERIAL_8N1, LIDAR_RX_PIN, LIDAR_TX_PIN);
    Serial.println("[LIDAR] Ready");
  }

  void update() {
    while (Serial2.available() > 0) {
      addByte(Serial2.read());
    }
  }

  uint16_t getDistanceCm() {
    return distanceCm;
  }

  uint16_t getStrength() {
    return strength;
  }

  bool isValid() {
    bool isFresh = millis() - lastFrameTimeMs < LIDAR_DATA_TIMEOUT_MS;
    bool isStrongEnough = strength >= LIDAR_MIN_STRENGTH && strength != 0xFFFF;
    return isFresh && isStrongEnough;
  }

private:
  uint8_t frame[LIDAR_FRAME_SIZE];
  int frameIndex = 0;
  uint16_t distanceCm = 0;
  uint16_t strength = 0;
  unsigned long lastFrameTimeMs = 0;

  void addByte(uint8_t value) {
    if (frameIndex < 2 && value != LIDAR_HEADER_BYTE) {
      frameIndex = 0;
      return;
    }

    frame[frameIndex] = value;
    frameIndex++;

    if (frameIndex < LIDAR_FRAME_SIZE) {
      return;
    }

    frameIndex = 0;
    if (isChecksumValid()) {
      parseFrame();
    }
  }

  bool isChecksumValid() {
    uint8_t sum = 0;
    for (int i = 0; i < LIDAR_FRAME_SIZE - 1; i++) {
      sum += frame[i];
    }
    return sum == frame[LIDAR_FRAME_SIZE - 1];
  }

  void parseFrame() {
    distanceCm = frame[2] | (frame[3] << 8);
    strength = frame[4] | (frame[5] << 8);
    lastFrameTimeMs = millis();
  }
};