#pragma once

#include <WiFi.h>

class KeepAliveServer {
public:
  KeepAliveServer() = delete;

  static bool begin(IPAddress serverIp) {
    _serverIp = serverIp
    _server.begin();

    return (bool)_server;
  }

  static void update() {
    acceptClient();
    receiveMessage();
  }

  static bool isComputerAlive() {
    if (!_hasReceivedMessage) {
      return false;
    }

    return millis() - _lastMessageTime < _timeoutMs;
  }

private:
  inline static const uint16_t _port = 45000;

  inline static IPAddress _serverIp;

  inline static const unsigned long _messageIntervalMs = 1000;
  inline static const unsigned long _maxMissedMessages = 3;
  inline static const unsigned long _marginMs = 500;
  inline static const unsigned long _timeoutMs = _messageIntervalMs * _maxMissedMessages + _marginMs;

  inline static WiFiServer _server = WiFiServer(_port);
  inline static WiFiClient _client;
  inline static unsigned long _lastMessageTime = 0;
  inline static bool _hasReceivedMessage = false;

  static void acceptClient() {
    WiFiClient newClient = _server.accept();
    
    if (!newClient) {
      return;
    }

    if (newClient.remoteIP() != _serverIp) {
        newClient.stop();
        return;
    }
    
    _client = newClient;
  }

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

    sendReply();
  }

  static void sendReply() {
    _client.print("OK\n");
  }
};