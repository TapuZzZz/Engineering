#pragma once

#include <Arduino.h>
#include <DFRobotDFPlayerMini.h>
#include "01_Settings.h"

class AudioPlayer {
public:
  bool init() {
    pinMode(AUDIO_BUSY_PIN, INPUT);
    Serial1.begin(AUDIO_BAUD_RATE, SERIAL_8N1, AUDIO_RX_PIN, AUDIO_TX_PIN);
    delay(AUDIO_BOOT_MS);

    player.begin(Serial1, false, false);
    player.volume(AUDIO_VOLUME);
    delay(AUDIO_COMMAND_GAP_MS);

    Serial.println("[AUDIO] Ready");
    return true;
  }

  void play(SoundId sound) {
    player.play((int)sound);
  }

  void stop() {
    player.stop();
  }

  bool isPlaying() {
    return digitalRead(AUDIO_BUSY_PIN) == LOW;
  }

private:
  DFRobotDFPlayerMini player;
};