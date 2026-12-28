#pragma once

#include <Arduino.h>
#include <DFRobotDFPlayerMini.h>

enum class SoundId {
  TARGET_LOCKED = 1,
};

class AudioController {
public:
  static AudioController& getInstance() {
    static AudioController instance;
    return instance;
  }

  AudioController(const AudioController&) = delete;
  AudioController& operator=(const AudioController&) = delete;

  bool init() {
    pinMode(busyPin, INPUT);
    Serial1.begin(baudRate, SERIAL_8N1, rxPin, txPin);
    delay(bootMs);

    bool started = player.begin(Serial1, false, false);
    player.volume(volume);
    delay(commandGapMs);

    return started;
  }

  void play(SoundId sound) {
    player.play((int)sound);
  }

  void stop() {
    player.stop();
  }

  bool isPlaying() {
    return digitalRead(busyPin) == LOW;
  }

private:
  AudioController() {}

  const int rxPin = 13;
  const int txPin = 12;
  const int busyPin = 14;
  const unsigned long baudRate = 9600;
  const uint8_t volume = 25;
  const unsigned long bootMs = 2000;
  const unsigned long commandGapMs = 100;

  DFRobotDFPlayerMini player;
};