#pragma once

#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include "01_Settings.h"

class DisplayScreen {
public:
  DisplayScreen() : tft(&SPI, TFT_CS_PIN, TFT_DC_PIN, TFT_RST_PIN) {}

  void init() {
    SPI.begin(TFT_SCK_PIN, -1, TFT_MOSI_PIN, TFT_CS_PIN);
    tft.initR(INITR_BLACKTAB);
    tft.setRotation(TFT_ROTATION);
    tft.fillScreen(ST77XX_BLACK);
  }

  void showState(ActState state) {
    tft.fillScreen(ST77XX_BLACK);
    tft.setTextSize(2);
    tft.setTextColor(getStateColor(state), ST77XX_BLACK);
    tft.setCursor(10, 10);
    tft.print(getStateName(state));
  }

  void showLidar(uint16_t distanceCm, uint16_t strength, bool isValid) {
    tft.setTextSize(2);
    tft.setTextColor(isValid ? ST77XX_GREEN : ST77XX_RED, ST77XX_BLACK);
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
  Adafruit_ST7735 tft;

  const char* getStateName(ActState state) {
    switch (state) {
      case ActState::BOOT:    return "BOOT";
      case ActState::WAITING: return "WAITING";
      case ActState::ACTIVE:  return "ACTIVE";
      case ActState::ERROR:   return "ERROR";
      default:                return "?";
    }
  }

  uint16_t getStateColor(ActState state) {
    switch (state) {
      case ActState::BOOT:    return ST77XX_BLUE;
      case ActState::WAITING: return ST77XX_YELLOW;
      case ActState::ACTIVE:  return ST77XX_GREEN;
      case ActState::ERROR:   return ST77XX_RED;
      default:                return ST77XX_WHITE;
    }
  }
};