#pragma once

#include <Arduino.h>
#include <WiFi.h>
#include <ESPmDNS.h>
#include "CAM_0_Secrets.h"
#include "CAM_1_Settings.h"

bool tryConnectToWiFiNetwork(WiFiNetwork network) {
  Serial.printf("[WIFI] Trying network: %s\n", network.name);

  WiFi.disconnect();
  WiFi.begin(network.name, network.password);

  unsigned long connectStartTimeMs = millis();

  while (WiFi.status() != WL_CONNECTED) {
    unsigned long timeSinceConnectStartMs = millis() - connectStartTimeMs;

    if (timeSinceConnectStartMs >= WIFI_CONNECT_TIMEOUT_MS) {
      Serial.printf("[WIFI] Timeout on network: %s\n", network.name);
      return false;
    }

    delay(WIFI_STATUS_CHECK_INTERVAL_MS);
  }

  Serial.printf("[WIFI] Connected to %s, IP: %s\n", network.name, WiFi.localIP().toString().c_str());
  return true;
}

bool connectToWiFi() {
  WiFi.mode(WIFI_STA);

  for (int networkIndex = 0; networkIndex < WIFI_NETWORKS_COUNT; networkIndex++) {
    bool isConnected = tryConnectToWiFiNetwork(WIFI_NETWORKS[networkIndex]);

    if (isConnected) {
      return true;
    }
  }

  Serial.println("[WIFI] No network available");
  return false;
}

bool startMdns() {
  bool isMdnsStarted = MDNS.begin(MDNS_CAMERA_HOSTNAME);

  if (isMdnsStarted == false) {
    Serial.println("[MDNS] Failed to start");
    return false;
  }

  Serial.printf("[MDNS] Camera reachable as %s.local\n", MDNS_CAMERA_HOSTNAME);
  return true;
}