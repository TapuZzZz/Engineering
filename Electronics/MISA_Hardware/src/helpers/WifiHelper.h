#pragma once

#include <WiFi.h>
#include "../../Secrets.h"

class WifiHelper {
public:
  WifiHelper() = delete;

  static bool begin() {
    WiFi.mode(WIFI_STA);
    WiFi.setSleep(false);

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

  static IPAddress getIp() {
    return WiFi.localIP();
  }

  static String getSsid() {
    return WiFi.SSID();
  }

private:
  inline static const uint32_t _timeoutMs = 5000;

  static bool connectTo(const WiFiNetwork& network) {
    WiFi.disconnect();
    WiFi.begin(network.ssid, network.password);

    uint32_t start = millis();

    while (!isConnected() && millis() - start < _timeoutMs) {
      delay(200);
    }

    return isConnected();
  }
};