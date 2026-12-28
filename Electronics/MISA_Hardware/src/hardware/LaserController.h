#pragma once

#include <Arduino.h>

class LaserController {
public:
  static LaserController& getInstance() {
    static LaserController instance;
    return instance;
  }

  LaserController(const LaserController&) = delete;
  LaserController& operator=(const LaserController&) = delete;

  void init() {
    pinMode(laserPin, OUTPUT);
    digitalWrite(laserPin, LOW);
  }

  void on() {
    if (isActive) {
      return;
    }

    digitalWrite(laserPin, HIGH);
    isActive = true;
    onTimeMs = millis();
  }

  void off() {
    if (!isActive) {
      return;
    }

    digitalWrite(laserPin, LOW);
    isActive = false;
  }

  void update() {
    if (isActive && millis() - onTimeMs >= maxOnMs) {
      off();
    }
  }

  bool isOn() {
    return isActive;
  }

private:
  LaserController() {}

  const int laserPin = 11;
  const unsigned long maxOnMs = 10000;

  bool isActive = false;
  unsigned long onTimeMs = 0;
};