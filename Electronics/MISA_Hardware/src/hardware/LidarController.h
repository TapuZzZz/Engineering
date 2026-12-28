#pragma once

#include <Arduino.h>

class LidarController {
public:
  static LidarController& getInstance() {
    static LidarController instance;
    return instance;
  }

  LidarController(const LidarController&) = delete;
  LidarController& operator=(const LidarController&) = delete;

  void init() {
    Serial2.begin(baudRate, SERIAL_8N1, rxPin, txPin);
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
    bool isFresh = millis() - lastFrameTimeMs < dataTimeoutMs;
    bool isStrongEnough = strength >= minStrength && strength != 0xFFFF;
    return isFresh && isStrongEnough;
  }

private:
  LidarController() {}

  static const int frameSize = 9;

  const int rxPin = 16;
  const int txPin = 17;
  const unsigned long baudRate = 115200;
  const uint8_t headerByte = 0x59;
  const uint16_t minStrength = 100;
  const unsigned long dataTimeoutMs = 500;

  uint8_t frame[frameSize];
  int frameIndex = 0;
  uint16_t distanceCm = 0;
  uint16_t strength = 0;
  unsigned long lastFrameTimeMs = 0;

  void addByte(uint8_t value) {
    if (frameIndex < 2 && value != headerByte) {
      frameIndex = 0;
      return;
    }

    frame[frameIndex] = value;
    frameIndex++;

    if (frameIndex < frameSize) {
      return;
    }

    frameIndex = 0;

    if (isChecksumValid()) {
      parseFrame();
    }
  }

  bool isChecksumValid() {
    uint8_t sum = 0;

    for (int i = 0; i < frameSize - 1; i++) {
      sum += frame[i];
    }

    return sum == frame[frameSize - 1];
  }

  void parseFrame() {
    distanceCm = frame[2] | (frame[3] << 8);
    strength = frame[4] | (frame[5] << 8);
    lastFrameTimeMs = millis();
  }
};