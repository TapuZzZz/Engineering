#pragma once

#include <ESPmDNS.h>

class MdnsHelper
{
public:
  MdnsHelper() = delete;

  static bool begin()
  {
    return MDNS.begin(_hostName);
  }

  static IPAddress findServer()
  {
    return MDNS.queryHost(_serverName);
  }

  static bool isFound(IPAddress ip)
  {
    return ip != IPAddress(0, 0, 0, 0);
  }

private:
  inline static const char *const _hostName = "misa-hardware";
  inline static const char *const _serverName = "misa-server";
};