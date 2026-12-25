#pragma once

#include <ESPmDNS.h>

class MdnsHelper {
public:
  // ! static class - blocks creating objects
  MdnsHelper() = delete;

  // * publishes the camera in the network as misa-cam.local
  static bool begin() {
    return MDNS.begin(_hostName);
  }

  // * asks at the network for the server's IP, returns 0.0.0.0 if nobody answered
  static IPAddress findServer() {
    return MDNS.queryHost(_serverName, _lookupTimeoutMs);
  }

  // * 0.0.0.0 means the server was not found
  static bool isFound(IPAddress ip) {
    return ip != IPAddress(0, 0, 0, 0);
  }

private:
  // ! must match the names in the Server side, written without .local
  inline static const char* const _hostName = "misa-cam";
  inline static const char* const _serverName = "misa-server";
  
  inline static const uint32_t _lookupTimeoutMs = 2000;
};