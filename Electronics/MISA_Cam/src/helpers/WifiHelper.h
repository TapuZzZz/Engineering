#pragma once

#include <WiFi.h>
#include "../../Secrets.h"

class WifiHelper {
public:
  // ! static class - blocks creating objects
  WifiHelper() = delete;

  // * tries the networks from Secrets.h in order, until one connects
  static bool begin() {
    WiFi.mode(WIFI_STA); // * connects to an existing network, does not create one
    WiFi.setSleep(false); // * keeps the WiFi always awake, for a faster stream

    for (int i = 0; i < WIFI_NETWORKS_COUNT; i++) {
      bool connected = connectTo(WIFI_NETWORKS[i]);

      if (connected) {
        return true;
      }
    }

    return false;
  }

  static bool isConnected() {
    return WiFi.status() == WL_CONNECTED;
  }

private:
  // * how long to wait for each network
  inline static const uint32_t _timeoutMs = 5000;

  static bool connectTo(const WiFiNetwork& network) {
    WiFi.disconnect(); // * stops the previous attempt before starting a new one
    WiFi.begin(network.ssid, network.password);

    uint32_t start = millis();

    // * check every 200ms if it connected
    while (!isConnected() && millis() - start < _timeoutMs) {
      delay(200);
    }

    return isConnected();
  }
};