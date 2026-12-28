#pragma once

#include <WiFiUdp.h>
#include <ArduinoJson.h>
#include "../helpers/Types.h"

class UdpCommands {
public:
  UdpCommands() = delete;

  static bool begin() {
    return _udp.begin(_port);
  }

  static bool hasCommand() {
    int packetSize = _udp.parsePacket();

    return packetSize > 0;
  }

  static bool readCommand(MotorCommand& command) {
    int length = _udp.read(_buffer, sizeof(_buffer) - 1);

    if (length <= 0) {
      return false;
    }

    _buffer[length] = '\0';

    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, _buffer);

    if (error) {
      return false;
    }

    if (!doc["pan"].is<int>() || !doc["tilt"].is<int>()) {
      return false;
    }

    command.panDeg = doc["pan"];
    command.tiltDeg = doc["tilt"];

    return true;
  }

private:
  inline static WiFiUDP _udp;
  inline static const uint16_t _port = 47000;
  inline static char _buffer[128];
};