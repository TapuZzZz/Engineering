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
  // ! the only one instance of the object - singleton
  static StatusLed& getInstance() {
    static StatusLed instance;
    return instance;
  }

  // ! blocks creating a second object as a copy
  StatusLed(const StatusLed&) = delete;

  // ! blocks copying content between objects
  StatusLed& operator=(const StatusLed&) = delete;

  // * switches to a new state and lights its color immediately
  void setState(CamState newState) {
    currentState = newState;
    isLit = true;
    lastToggleMs = millis();

    writeColor(getMode(currentState).color);
  }

  // * same as (setState), but does nothing if the state did not change
  void updateState(CamState newState) {
    if (currentState == newState) {
      return;
    }

    setState(newState);
  }

  // ? runs every iteration in the main loop to make the effect that the led blinks
  void updateBlink() {
    LedMode mode = getMode(currentState);

    if (mode.blinkMs == noBlinkMs) {
      return;
    }

    if (millis() - lastToggleMs < mode.blinkMs) {
      return;
    }

    lastToggleMs = millis();
    isLit = !isLit;

    if (isLit) {
      writeColor(mode.color);
    } else {
      writeColor(colorOff);
    }
  }

private:
  // ! private constructor - singleton
  StatusLed() {}

  const int ledPin = 48;
  const uint8_t brightness = 255;
  const unsigned long noBlinkMs = 0;
  const unsigned long blinkFastMs = 200;
  const unsigned long blinkSlowMs = 600;

  struct LedColor {
    uint8_t red;
    uint8_t green;
    uint8_t blue;
  };

  struct LedMode {
    LedColor color;
    unsigned long blinkMs;
  };

  const LedColor colorOff = {0, 0, 0};
  const LedColor colorBlue = {0, 0, brightness};
  const LedColor colorYellow = {brightness, brightness, 0};
  const LedColor colorGreen = {0, brightness, 0};
  const LedColor colorRed = {brightness, 0, 0};

  const LedMode modeBoot = {colorBlue, noBlinkMs};
  const LedMode modeWaiting = {colorYellow, blinkSlowMs};
  const LedMode modeStreaming = {colorGreen, noBlinkMs};
  const LedMode modeError = {colorRed, blinkFastMs};

  CamState currentState = CamState::BOOT;
  bool isLit = true;
  unsigned long lastToggleMs = 0;

  LedMode getMode(CamState state) {
    switch (state) {
      case CamState::BOOT:
        return modeBoot;

      case CamState::WAITING:
        return modeWaiting;

      case CamState::STREAMING:
        return modeStreaming;

      case CamState::ERROR:
        return modeError;

      default:
        return modeError;
    }
  }

  // * sets the led as the selected color given 
  void writeColor(LedColor color) {
    neopixelWrite(ledPin, color.red, color.green, color.blue);
  }
};