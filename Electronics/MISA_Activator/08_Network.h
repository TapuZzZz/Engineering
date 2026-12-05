#pragma once

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>
#include <ESPmDNS.h>
#include "00_Secrets.h"
#include "01_Settings.h"

class NetworkManager {
public:
  bool connectToWiFi() {
    WiFi.mode(WIFI_STA);
    WiFi.setSleep(false);

    for (int i = 0; i < WIFI_NETWORKS_COUNT; i++) {
      if (tryConnect(WIFI_NETWORKS[i])) {
        return true;
      }
    }

    Serial.println("[WIFI] No network available");
    return false;
  }

  bool startMdns() {
    if (!MDNS.begin(ACTIVATOR_MDNS_HOSTNAME)) {
      Serial.println("[MDNS] Failed to start");
      return false;
    }

    Serial.printf("[MDNS] Reachable as %s.local\n", ACTIVATOR_MDNS_HOSTNAME);
    return true;
  }

  bool findServer() {
    serverIp = MDNS.queryHost(SERVER_MDNS_HOSTNAME, SERVER_LOOKUP_TIMEOUT_MS);

    if (serverIp == IPAddress(0, 0, 0, 0)) {
      Serial.printf("[SERVER] %s.local not found\n", SERVER_MDNS_HOSTNAME);
      return false;
    }

    Serial.printf("[SERVER] Found at %s\n", serverIp.toString().c_str());
    return true;
  }

  bool startUdp() {
    if (!udp.begin(ACTIVATOR_UDP_PORT)) {
      Serial.println("[UDP] Failed to start");
      return false;
    }

    Serial.printf("[UDP] Listening on port %u\n", ACTIVATOR_UDP_PORT);
    return true;
  }

  bool sendPacket(const uint8_t* data, size_t length) {
    udp.beginPacket(serverIp, SERVER_ACT_UDP_PORT);
    udp.write(data, length);
    return udp.endPacket();
  }

  int receivePacket(uint8_t* buffer, size_t maxLength) {
    if (udp.parsePacket() <= 0) {
      return 0;
    }

    return udp.read(buffer, maxLength);
  }

  bool checkConnection() {
    if (WiFi.status() == WL_CONNECTED) {
      if (isWiFiLost) {
        isWiFiLost = false;
        Serial.println("[WIFI] Reconnected");
        findServer();
      }
      return true;
    }

    if (!isWiFiLost) {
      isWiFiLost = true;
      wifiLostTimeMs = millis();
      Serial.println("[WIFI] Connection lost");
    }
    return false;
  }

  bool isLostTooLong() {
    return isWiFiLost && millis() - wifiLostTimeMs >= WIFI_RECONNECT_TIMEOUT_MS;
  }

  String getLocalIp() {
    return WiFi.localIP().toString();
  }

private:
  WiFiUDP udp;
  IPAddress serverIp;
  bool isWiFiLost = false;
  unsigned long wifiLostTimeMs = 0;

  bool tryConnect(const WiFiNetwork& network) {
    Serial.printf("[WIFI] Trying %s\n", network.name);
    WiFi.disconnect();
    WiFi.begin(network.name, network.password);

    unsigned long startMs = millis();
    while (WiFi.status() != WL_CONNECTED) {
      if (millis() - startMs >= WIFI_CONNECT_TIMEOUT_MS) {
        return false;
      }
      delay(WIFI_STATUS_CHECK_INTERVAL_MS);
    }

    Serial.printf("[WIFI] Connected to %s\n", network.name);
    return true;
  }
};