#pragma once

#include <Arduino.h>

enum class CamState {
  BOOT,
  WAITING,
  STREAMING,
  ERROR
};

class StatusLed {
public:
  static StatusLed& getInstance() {
    static StatusLed instance;
    return instance;
  }

  StatusLed(const StatusLed&) = delete;
  StatusLed& operator=(const StatusLed&) = delete;

  void setState(CamState newState) {
    currentState = newState;
    isLit = true;
    lastToggleMs = millis();

    writeColor(getColor(currentState));
  }

  void updateState(CamState newState) {
    if (currentState == newState) {
      return;
    }

    setState(newState);
  }

  void updateBlink() {
    unsigned long blinkMs = getBlinkMs(currentState);

    if (blinkMs == 0) {
      return;
    }

    if (millis() - lastToggleMs < blinkMs) {
      return;
    }

    lastToggleMs = millis();
    isLit = !isLit;

    if (isLit) {
      writeColor(getColor(currentState));
    } else {
      writeColor(colorOff);
    }
  }

  CamState getState() {
    return currentState;
  }

private:
  struct LedColor {
    uint8_t red;
    uint8_t green;
    uint8_t blue;
  };

  StatusLed() {}

  const int ledPin = 48;
  const uint8_t brightness = 255;
  const unsigned long blinkFastMs = 200;
  const unsigned long blinkSlowMs = 600;

  const LedColor colorOff = {0, 0, 0};
  const LedColor colorBoot = {0, 0, brightness};
  const LedColor colorWaiting = {brightness, brightness, 0};
  const LedColor colorStreaming = {0, brightness, 0};
  const LedColor colorError = {brightness, 0, 0};

  CamState currentState = CamState::BOOT;
  bool isLit = true;
  unsigned long lastToggleMs = 0;

  LedColor getColor(CamState state) {
    switch (state) {
      case CamState::BOOT:
        return colorBoot;

      case CamState::WAITING:
        return colorWaiting;

      case CamState::STREAMING:
        return colorStreaming;

      case CamState::ERROR:
        return colorError;

      default:
        return colorError;
    }
  }

  unsigned long getBlinkMs(CamState state) {
    switch (state) {
      case CamState::WAITING:
        return blinkSlowMs;

      case CamState::ERROR:
        return blinkFastMs;

      default:
        return 0;
    }
  }

  void writeColor(LedColor color) {
    neopixelWrite(ledPin, color.red, color.green, color.blue);
  }
};
