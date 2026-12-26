#pragma once

#include <WiFiUdp.h>
#include "esp_camera.h"

class FrameSender {
public:
  // ! static class - blocks creating objects
  FrameSender() = delete;

  // * saves the server's IP and opens the UDP socket
  static bool begin(IPAddress serverIp) {
    _serverIp = serverIp;

    return _udp.begin(_anyFreePort);
  }

  // * sends one full frame, returns false if a chunk failed
  static bool sendFrame(camera_fb_t* frame) {
    bool sent = sendAllChunks(frame);
    _frameId++; // * circular (mod 2^16 - uint16)

    return sent;
  }

private:
  inline static WiFiUDP _udp;
  inline static IPAddress _serverIp;
  inline static uint16_t _frameId = 0;

  // ! must match the port in the Server side
  inline static const uint16_t _serverPort = 46000;

  // * 0 means the system picks a free port to send from
  inline static const uint16_t _anyFreePort = 0;

  inline static const size_t _headerSize = 6;

  // ! header + data must stay below 1460 bytes, the size of the library's send buffer
  inline static const size_t _chunkDataMaxSize = 1400;

  // * a short break between chunks, so the network can keep up
  inline static const unsigned long _chunkDelayMs = 2;

  // * params for retry sending same chunck in the frame - prevents Wifi Buffer errors
  inline static const int _maxAttempts = 3;
  inline static const unsigned long _retryDelayMs = 5;

  // * splits the frame into chunks and sends them one by one
  static bool sendAllChunks(camera_fb_t* frame) {
    uint16_t chunkCount = countChunks(frame->len);

    for (uint16_t chunkIndex = 0; chunkIndex < chunkCount; chunkIndex++) {
      size_t offset = chunkIndex * _chunkDataMaxSize; // * where this chunk starts
      size_t length = min(_chunkDataMaxSize, frame->len - offset); // * the last chunk can be smaller

      bool sent = sendChunkWithRetry(chunkIndex, chunkCount, frame->buf + offset, length);

      // * the frame is useless without all of its chunks
      if (!sent) {
        return false;
      }

      delay(_chunkDelayMs);
    }

    return true;
  }

  // * rounds up, so the last small chunk is counted too
  static uint16_t countChunks(size_t frameLength) {
    return (frameLength + _chunkDataMaxSize - 1) / _chunkDataMaxSize;
  }

  // * tries to send one chunk up to _maxAttempts times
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

  // * builds the header and sends one UDP packet
  static bool sendChunk(uint16_t chunkIndex, uint16_t chunkCount, const uint8_t* data, size_t length) {
    // * every number is 2 bytes, the high byte is first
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

    return _udp.endPacket(); // * true means it was sent
  }
};