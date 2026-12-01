#pragma once

#include <Arduino.h>
#include "01_Settings.h"
#include "02_StatusLed.h"
#include "04_Camera.h"
#include "05_Network.h"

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

  bool isWiFiConnected = connectToWiFi();
  if (!isWiFiConnected) {
    failBoot("WiFi connection");
  }

  bool isMdnsReady = startMdns();
  if (!isMdnsReady) {
    failBoot("mDNS start");
  }

  bool isServerConnected = connectToServer();
  if (!isServerConnected) {
    failBoot("Server connection");
  }

  bool isCameraReady = initCamera();
  if (!isCameraReady) {
    failBoot("Camera init");
  }

  Serial.println("[BOOT] System ready");
}