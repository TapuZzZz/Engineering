#pragma once

#include <Arduino.h>
#include <ESP32Servo.h>
#include "01_Settings.h"

class ServoController {
public:
  void init() {
    attachServo(panServo, SERVO_PAN_PIN, HOME_PAN_DEG);
    delay(SERVO_INIT_GAP_MS);
    attachServo(tiltServo, SERVO_TILT_PIN, HOME_TILT_DEG);
    delay(SERVO_INIT_GAP_MS);
    Serial.println("[SERVO] Ready at home");
  }

  void setTargetAngles(int panDeg, int tiltDeg) {
    targetPanDeg = constrain(panDeg, PAN_MIN_DEG, PAN_MAX_DEG);
    targetTiltDeg = constrain(tiltDeg, TILT_MIN_DEG, TILT_MAX_DEG);
  }

  void goHome() {
    setTargetAngles(HOME_PAN_DEG, HOME_TILT_DEG);
  }

  void update() {
    if (millis() - lastStepTimeMs < SERVO_STEP_INTERVAL_MS) {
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
  Servo panServo;
  Servo tiltServo;

  int currentPanDeg = HOME_PAN_DEG;
  int currentTiltDeg = HOME_TILT_DEG;
  int targetPanDeg = HOME_PAN_DEG;
  int targetTiltDeg = HOME_TILT_DEG;
  unsigned long lastStepTimeMs = 0;

  void attachServo(Servo& servo, int pin, int startDeg) {
    servo.setPeriodHertz(50);
    servo.attach(pin, SERVO_MIN_PULSE_US, SERVO_MAX_PULSE_US);
    servo.write(startDeg);
  }

  int stepToward(int currentDeg, int targetDeg) {
    if (currentDeg < targetDeg) {
      return min(currentDeg + SERVO_STEP_DEG, targetDeg);
    }

    if (currentDeg > targetDeg) {
      return max(currentDeg - SERVO_STEP_DEG, targetDeg);
    }

    return currentDeg;
  }
};