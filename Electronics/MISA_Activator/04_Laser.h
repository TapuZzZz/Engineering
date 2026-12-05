#pragma once

#include <Arduino.h>
#include "01_Settings.h"

class LaserController {
public:
  void init() {
    pinMode(LASER_PIN, OUTPUT);
    digitalWrite(LASER_PIN, LOW);
  }

  bool on() {
    if (isCooling) {
      Serial.println("[LASER] Refused, still cooling down");
      return false;
    }

    if (isActive) {
      return true;
    }

    digitalWrite(LASER_PIN, HIGH);
    isActive = true;
    onTimeMs = millis();
    Serial.println("[LASER] On");
    return true;
  }

  void off() {
    if (!isActive) {
      return;
    }

    digitalWrite(LASER_PIN, LOW);
    isActive = false;
    isCooling = true;
    offTimeMs = millis();
    Serial.println("[LASER] Off, cooling down");
  }

  void update() {
    unsigned long nowMs = millis();

    if (isActive && nowMs - onTimeMs >= LASER_MAX_ON_MS) {
      Serial.println("[LASER] Max on time reached");
      off();
    }

    if (isCooling && nowMs - offTimeMs >= LASER_COOLDOWN_MS) {
      isCooling = false;
      Serial.println("[LASER] Ready");
    }
  }

  bool isOn() {
    return isActive;
  }

  bool isCoolingDown() {
    return isCooling;
  }

private:
  bool isActive = false;
  bool isCooling = false;
  unsigned long onTimeMs = 0;
  unsigned long offTimeMs = 0;
};