#pragma once

#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

enum class DisplayState {
  BOOT,
  WAITING,
  ACTIVE,
  ERROR,
};

class DisplayController {
public:
  static DisplayController& getInstance() {
    static DisplayController instance;
    return instance;
  }

  DisplayController(const DisplayController&) = delete;
  DisplayController& operator=(const DisplayController&) = delete;

  void init() {
    SPI.begin(sckPin, -1, mosiPin, csPin);
    tft.initR(INITR_BLACKTAB);
    tft.setRotation(rotation);
    tft.fillScreen(ST77XX_BLACK);
  }

  void showState(DisplayState state) {
    tft.fillScreen(ST77XX_BLACK);
    tft.setTextSize(2);
    tft.setTextColor(getStateColor(state), ST77XX_BLACK);
    tft.setCursor(10, 10);
    tft.print(getStateName(state));
  }

  void showLidar(uint16_t distanceCm, uint16_t strength, bool isValid) {
    uint16_t color = ST77XX_RED;

    if (isValid) {
      color = ST77XX_GREEN;
    }

    tft.setTextSize(2);
    tft.setTextColor(color, ST77XX_BLACK);
    tft.setCursor(10, 50);
    tft.printf("%4u cm  ", distanceCm);

    tft.setTextSize(1);
    tft.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
    tft.setCursor(10, 80);
    tft.printf("Strength: %5u  ", strength);
  }

  void showInfo(const char* text) {
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
    tft.setCursor(10, 110);
    tft.print(text);
  }

private:
  DisplayController() : tft(&SPI, csPin, dcPin, rstPin) {
  }

  const int csPin = 4;
  const int dcPin = 5;
  const int rstPin = 6;
  const int mosiPin = 7;
  const int sckPin = 15;
  const int rotation = 3;

  Adafruit_ST7735 tft;

  const char* getStateName(DisplayState state) {
    switch (state) {
      case DisplayState::BOOT:
        return "BOOT";
      case DisplayState::WAITING:
        return "WAITING";
      case DisplayState::ACTIVE:
        return "ACTIVE";
      case DisplayState::ERROR:
        return "ERROR";
      default:
        return "?";
    }
  }

  uint16_t getStateColor(DisplayState state) {
    switch (state) {
      case DisplayState::BOOT:
        return ST77XX_BLUE;
      case DisplayState::WAITING:
        return ST77XX_YELLOW;
      case DisplayState::ACTIVE:
        return ST77XX_GREEN;
      case DisplayState::ERROR:
        return ST77XX_RED;
      default:
        return ST77XX_WHITE;
    }
  }
};