#pragma once

#include <Arduino.h>
#include "CAM_1_Settings.h"
#include "CAM_2_StatusLed.h"
#include "CAM_4_Camera.h"
#include "CAM_5_Network.h"

void failBoot(const char* failureReason) {
  Serial.printf("[BOOT] Failed: %s\n", failureReason);
  Serial.printf("[BOOT] Restarting in %lu ms\n", BOOT_RESTART_DELAY_MS);

  setCamState(CamState::ERROR);
  delay(BOOT_RESTART_DELAY_MS);
  ESP.restart();
}

void bootSystem() {
  Serial.begin(SERIAL_BAUD_RATE);
  setCamState(CamState::BOOT);

  bool isCameraReady = initCamera();
  if (isCameraReady == false) {
    failBoot("Camera init");
  }

  bool isWiFiConnected = connectToWiFi();
  if (isWiFiConnected == false) {
    failBoot("WiFi connection");
  }

  bool isMdnsReady = startMdns();
  if (isMdnsReady == false) {
    failBoot("mDNS start");
  }

  // Stage 2: find the MacBook and prepare UDP
  // bool isServerConnected = connectToServer();

  setCamState(CamState::WAITING);
  Serial.println("[BOOT] System ready");
}