#pragma once

#include <WiFi.h>
#include <ArduinoJson.h>
#include "../helpers/Types.h"

class TcpReporter {
public:
  TcpReporter() = delete;

  static bool begin(IPAddress serverIp) {
    return _client.connect(serverIp, _port);
  }

  static bool isConnected() {
    return _client.connected();
  }

  static bool sendStatus(const StatusReport& report) {
    if (!_client.connected()) {
      return false;
    }

    JsonDocument doc;
    doc["laser"] = report.laserOn;
    doc["audio"] = report.audioPlaying;
    doc["distance"] = report.distanceCm;
    doc["pan"] = report.panDeg;
    doc["tilt"] = report.tiltDeg;

    serializeJson(doc, _client);
    _client.print("\n");

    return true;
  }

private:
  inline static WiFiClient _client;
  inline static const uint16_t _port = 46500;
};