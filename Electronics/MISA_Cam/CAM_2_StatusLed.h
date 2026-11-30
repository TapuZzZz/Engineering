#pragma once

#include <Arduino.h>
#include "CAM_1_Settings.h"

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

LedColor const COLOR_OFF = {0, 0, 0};
LedColor const COLOR_BOOT = {0, 0, LED_BRIGHTNESS};
LedColor const COLOR_WAITING = {LED_BRIGHTNESS, LED_BRIGHTNESS, 0};
LedColor const COLOR_STREAMING = {0, LED_BRIGHTNESS, 0};
LedColor const COLOR_ERROR = {LED_BRIGHTNESS, 0, 0};

CamState currentCamState = CamState::BOOT;
bool isLedLit = true;
unsigned long lastLedToggleTimeMs = 0;

LedPattern getLedPattern(CamState state) {
  switch (state) {
    case CamState::BOOT:
      return {COLOR_BOOT, false, 0};

    case CamState::WAITING:
      return {COLOR_WAITING, true, LED_BLINK_SLOW_MS};

    case CamState::STREAMING:
      return {COLOR_STREAMING, false, 0};

    case CamState::ERROR:
      return {COLOR_ERROR, true, LED_BLINK_FAST_MS};

    default:
      return {COLOR_ERROR, false, 0};
  }
}

void writeLedColor(LedColor color) {
  neopixelWrite(LED_PIN, color.red, color.green, color.blue);
}

void setCamState(CamState newState) {
  currentCamState = newState;
  isLedLit = true;
  lastLedToggleTimeMs = millis();

  LedPattern pattern = getLedPattern(currentCamState);
  writeLedColor(pattern.color);
}

void updateCamState(CamState newState) {
  if (currentCamState == newState) {
    return;
  }

  setCamState(newState);
}

void handleLedBlinking() {
  LedPattern pattern = getLedPattern(currentCamState);

  if (pattern.isBlinking == false) {
    return;
  }

  unsigned long timeSinceLastToggleMs = millis() - lastLedToggleTimeMs;

  if (timeSinceLastToggleMs < pattern.blinkIntervalMs) {
    return;
  }

  lastLedToggleTimeMs = millis();
  isLedLit = !isLedLit;

  if (isLedLit) {
    writeLedColor(pattern.color);
  } else {
    writeLedColor(COLOR_OFF);
  }
}