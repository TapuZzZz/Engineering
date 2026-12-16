#pragma once

#include <WiFiUdp.h>
#include "esp_camera.h"

class FrameSender {
public:
  FrameSender() = delete;

  static bool begin(IPAddress serverIp) {
    _serverIp = serverIp;

    return _udp.begin(_localPort);
  }

  static bool sendFrame(camera_fb_t* frame) {
    bool sent = sendAllChunks(frame);

    _frameId++;

    return sent;
  }

private:
  inline static WiFiUDP _udp;
  inline static IPAddress _serverIp;
  inline static uint16_t _frameId = 0;

  inline static const uint16_t _serverPort = 46000;
  inline static const uint16_t _localPort = 30000;

  inline static const size_t _headerSize = 6;
  inline static const size_t _chunkDataMaxSize = 1400;
  inline static const unsigned long _chunkDelayMs = 2;
  inline static const int _maxAttempts = 3;
  inline static const unsigned long _retryDelayMs = 5;

  static bool sendAllChunks(camera_fb_t* frame) {
    uint16_t chunkCount = countChunks(frame->len);

    for (uint16_t chunkIndex = 0; chunkIndex < chunkCount; chunkIndex++) {
      size_t offset = chunkIndex * _chunkDataMaxSize;
      size_t length = min(_chunkDataMaxSize, frame->len - offset);

      bool sent = sendChunkWithRetry(chunkIndex, chunkCount, frame->buf + offset, length);

      if (!sent) {
        return false;
      }

      delay(_chunkDelayMs);
    }

    return true;
  }

  static uint16_t countChunks(size_t frameLength) {
    return (frameLength + _chunkDataMaxSize - 1) / _chunkDataMaxSize;
  }

  static bool sendChunkWithRetry(uint16_t chunkIndex, uint16_t chunkCount, const uint8_t* data, size_t length) {
    for (int attempt = 1; attempt <= _maxAttempts; attempt++) {
      bool sent = sendChunk(chunkIndex, chunkCount, data, length);

      if (sent) {
        return true;
      }

      delay(_retryDelayMs);
    }

    return false;
  }

  static bool sendChunk(uint16_t chunkIndex, uint16_t chunkCount, const uint8_t* data, size_t length) {
    uint8_t header[_headerSize] = {
      highByte(_frameId),
      lowByte(_frameId),
      highByte(chunkIndex),
      lowByte(chunkIndex),
      highByte(chunkCount),
      lowByte(chunkCount)
    };

    _udp.beginPacket(_serverIp, _serverPort);
    _udp.write(header, _headerSize);
    _udp.write(data, length);

    return _udp.endPacket();
  }
};
