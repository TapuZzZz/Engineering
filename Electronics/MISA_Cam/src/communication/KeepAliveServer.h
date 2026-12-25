#pragma once

#include <WiFi.h>

class KeepAliveServer {
public:
  // ! static class - blocks creating objects
  KeepAliveServer() = delete;

  // * saves the server's IP and starts listening for connections
  static bool begin(IPAddress serverIp) {
    _serverIp = serverIp;
    _server.begin();

    return (bool)_server;
  }

  // * runs every iteration in the main loop
  static void update() {
    acceptClient();
    receiveMessage();
  }

  // * false if no message arrived yet
  static bool isComputerAlive() {
    if (!_hasReceivedMessage) {
      return false;
    }

    return millis() - _lastMessageTime < _timeoutMs;
  }

private:
  // ! must match the port in the Server side
  inline static const uint16_t _port = 45000;

  // * the only computer that is allowed to connect
  inline static IPAddress _serverIp;

  // ! must match the interval in the Server side
  inline static const unsigned long _messageIntervalMs = 1000;
  inline static const unsigned long _maxMissedMessages = 3;

  // * extra time, for a message that is a little late
  inline static const unsigned long _marginMs = 500;
  inline static const unsigned long _timeoutMs = _messageIntervalMs * _maxMissedMessages + _marginMs;

  inline static WiFiServer _server = WiFiServer(_port);
  inline static WiFiClient _client;
  inline static unsigned long _lastMessageTime = 0;
  inline static bool _hasReceivedMessage = false;

  // * a new connection from the server replaces the old one
  static void acceptClient() {
    WiFiClient newClient = _server.accept();

    // * nobody connected in this iteration
    if (!newClient) {
      return;
    }

    // ! blocks any computer that is not the server
    if (newClient.remoteIP() != _serverIp) {
      newClient.stop();
      return;
    }

    _client = newClient;
  }

  // * reads one message and saves the time it arrived
  static void receiveMessage() {
    if (!_client.available()) {
      return;
    }

    String message = _client.readStringUntil('\n');

    if (!message.startsWith("Keep-Alive")) {
      return;
    }

    _lastMessageTime = millis();
    _hasReceivedMessage = true;
  }
};