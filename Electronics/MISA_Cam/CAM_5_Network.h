#pragma once

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>
#include <ESPmDNS.h>
#include "CAM_0_Secrets.h"
#include "CAM_1_Settings.h"
#include "CAM_2_StatusLed.h"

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
  WiFi.setSleep(false);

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
  bool isMdnsStarted = MDNS.begin(CAMERA_MDNS_HOSTNAME);

  if (!isMdnsStarted) {
    Serial.println("[MDNS] Failed to start");
    return false;
  }

  Serial.printf("[MDNS] Camera reachable as %s.local\n", CAMERA_MDNS_HOSTNAME);
  return true;
}

IPAddress serverIp;
bool findServerIp() {
  serverIp = MDNS.queryHost(SERVER_MDNS_HOSTNAME, SERVER_LOOKUP_TIMEOUT_MS);

  if (serverIp == IPAddress(0, 0, 0, 0)) {
    Serial.printf("[SERVER] %s.local not found\n", SERVER_MDNS_HOSTNAME);
    return false;
  }

  Serial.printf("[SERVER] Found %s.local at %s\n", SERVER_MDNS_HOSTNAME, serverIp.toString().c_str());
  return true;
}

WiFiUDP udp;
bool startUdp() {
  bool isUdpStarted = udp.begin(CAMERA_UDP_LOCAL_PORT);

  if (!isUdpStarted) {
    Serial.println("[UDP] Failed to start");
    return false;
  }

  Serial.printf("[UDP] Listening on port %u\n", CAMERA_UDP_LOCAL_PORT);
  return true;
}

bool connectToServer() {
  bool isServerFound = findServerIp();

  if (!isServerFound) {
    return false;
  }

  return startUdp();
}

bool isWiFiLost = false;
unsigned long wifiLostTimeMs = 0;

// Check if WiFi is still connected, and update the camera state (for the loop)
bool checkConnectionState() {
  bool isWiFiConnected = WiFi.status() == WL_CONNECTED;

  if (isWiFiConnected) {
    isWiFiLost = false;
    return true;
  }

  if (!isWiFiLost) {
    isWiFiLost = true;
    wifiLostTimeMs = millis();
    Serial.println("[WIFI] Connection lost, waiting for reconnect");
    setCamState(CamState::WAITING);
  }

  return false;
}

bool isWiFiLostTooLong() {
  unsigned long timeSinceWiFiLostMs = millis() - wifiLostTimeMs;
  return timeSinceWiFiLostMs >= WIFI_RECONNECT_TIMEOUT_MS;
}