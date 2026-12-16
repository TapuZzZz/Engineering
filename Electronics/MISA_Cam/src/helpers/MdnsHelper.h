#pragma once

#include <ESPmDNS.h>

class MdnsHelper {
public:
  MdnsHelper() = delete;

  static bool begin() {
    return MDNS.begin(_hostName);
  }

  static IPAddress findServer() {
    return MDNS.queryHost(_serverName, _lookupTimeoutMs);
  }

  static bool isFound(IPAddress ip) {
    return ip != IPAddress(0, 0, 0, 0);
  }

private:
  inline static const char* const _hostName = "misa-cam";
  inline static const char* const _serverName = "misa-macbook-server";
  inline static const uint32_t _lookupTimeoutMs = 2000;
};
