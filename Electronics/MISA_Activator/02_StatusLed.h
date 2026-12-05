#pragma once

#include <Arduino.h>
#include "01_Settings.h"

struct LedColor {
  uint8_t red;
  uint8_t green;
  uint8_t blue;
};

struct LedPattern {
  LedColor color;
  bool isBlinking;
  unsigned long blinkIntervalMs;
};

class StatusLed {
public:
  void setState(ActState newState) {
    if (currentState == newState) {
      return;
    }

    currentState = newState;
    isLit = true;
    lastToggleTimeMs = millis();
    writeColor(getPattern(currentState).color);
  }

  void handleBlinking() {
    LedPattern pattern = getPattern(currentState);

    if (!pattern.isBlinking) {
      return;
    }

    if (millis() - lastToggleTimeMs < pattern.blinkIntervalMs) {
      return;
    }

    lastToggleTimeMs = millis();
    isLit = !isLit;
    writeColor(isLit ? pattern.color : COLOR_OFF);
  }

private:
  const LedColor COLOR_OFF = {0, 0, 0};
  const LedColor COLOR_BOOT = {0, 0, LED_BRIGHTNESS};
  const LedColor COLOR_WAITING = {LED_BRIGHTNESS, LED_BRIGHTNESS, 0};
  const LedColor COLOR_ACTIVE = {0, LED_BRIGHTNESS, 0};
  const LedColor COLOR_ERROR = {LED_BRIGHTNESS, 0, 0};

  ActState currentState = ActState::BOOT;
  bool isLit = true;
  unsigned long lastToggleTimeMs = 0;

  LedPattern getPattern(ActState state) {
    switch (state) {
      case ActState::BOOT:    return {COLOR_BOOT, false, 0};
      case ActState::WAITING: return {COLOR_WAITING, true, LED_BLINK_SLOW_MS};
      case ActState::ACTIVE:  return {COLOR_ACTIVE, false, 0};
      case ActState::ERROR:   return {COLOR_ERROR, true, LED_BLINK_FAST_MS};
      default:                return {COLOR_ERROR, false, 0};
    }
  }

  void writeColor(LedColor color) {
    rgbLedWrite(LED_PIN, color.red, color.green, color.blue);
  }
};