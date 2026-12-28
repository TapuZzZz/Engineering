#pragma once

#include <Arduino.h>
#include <ESP32Servo.h>

class ServoController {
public:
  static ServoController& getInstance() {
    static ServoController instance;
    return instance;
  }

  ServoController(const ServoController&) = delete;
  ServoController& operator=(const ServoController&) = delete;

  void init() {
    attachServo(panServo, panPin);
    delay(initGapMs);
    attachServo(tiltServo, tiltPin);
    delay(initGapMs);
  }

  void setTargetAngles(int panDeg, int tiltDeg) {
    targetPanDeg = constrain(panDeg, panMinDeg, panMaxDeg);
    targetTiltDeg = constrain(tiltDeg, tiltMinDeg, tiltMaxDeg);
  }

  void goHome() {
    setTargetAngles(servosHomeDeg, servosHomeDeg);
  }

  void update() {
    if (millis() - lastStepTimeMs < stepIntervalMs) {
      return;
    }

    lastStepTimeMs = millis();
    currentPanDeg = stepToward(currentPanDeg, targetPanDeg);
    currentTiltDeg = stepToward(currentTiltDeg, targetTiltDeg);
    panServo.write(currentPanDeg);
    tiltServo.write(currentTiltDeg);
  }

  int getPanAngle() {
    return currentPanDeg;
  }

  int getTiltAngle() {
    return currentTiltDeg;
  }

  bool isMoving() {
    return currentPanDeg != targetPanDeg || currentTiltDeg != targetTiltDeg;
  }

private:
  ServoController() {}

  const int panPin = 18;
  const int tiltPin = 10;
  const int minPulseUs = 500;
  const int maxPulseUs = 2500;
  const int panMinDeg = 20;
  const int panMaxDeg = 160;
  const int tiltMinDeg = 60;
  const int tiltMaxDeg = 145;
  const int servosHomeDeg = 90;
  const int stepDeg = 1;
  const unsigned long stepIntervalMs = 15;
  const unsigned long initGapMs = 500;

  Servo panServo;
  Servo tiltServo;

  int currentPanDeg = servosHomeDeg;
  int currentTiltDeg = servosHomeDeg;
  int targetPanDeg = servosHomeDeg;
  int targetTiltDeg = servosHomeDeg;
  unsigned long lastStepTimeMs = 0;

  void attachServo(Servo& servo, int pin) {
    servo.setPeriodHertz(50);
    servo.attach(pin, minPulseUs, maxPulseUs);
    servo.write(servosHomeDeg);
  }

  int stepToward(int currentDeg, int targetDeg) {
    if (currentDeg < targetDeg) {
      return min(currentDeg + stepDeg, targetDeg);
    }

    if (currentDeg > targetDeg) {
      return max(currentDeg - stepDeg, targetDeg);
    }

    return currentDeg;
  }
};