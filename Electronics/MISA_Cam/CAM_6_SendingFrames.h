#pragma once

#include <Arduino.h>
#include "esp_camera.h"
#include "CAM_1_Settings.h"
#include "CAM_2_StatusLed.h"
#include "CAM_3_Boot.h"
#include "CAM_4_Camera.h"
#include "CAM_5_Network.h"

uint16_t currentFrameId = 0;
unsigned long lastFrameTimeMs = 0;
int consecutiveCaptureFailures = 0;

bool sendFrameChunk(uint16_t frameId, uint16_t chunkIndex, uint16_t chunkCount, const uint8_t* chunkData, size_t chunkLength) {
  uint8_t header[CHUNK_HEADER_SIZE] = {
    highByte(frameId), lowByte(frameId),
    highByte(chunkIndex), lowByte(chunkIndex),
    highByte(chunkCount), lowByte(chunkCount),
  };

  udp.beginPacket(serverIp, SERVER_UDP_PORT);
  udp.write(header, CHUNK_HEADER_SIZE);
  udp.write(chunkData, chunkLength);
  return udp.endPacket();
}

bool sendFrameChunkWithRetry(uint16_t frameId, uint16_t chunkIndex, uint16_t chunkCount, const uint8_t* chunkData, size_t chunkLength) {
  for (int attempt = 1; attempt <= CHUNK_SEND_MAX_ATTEMPTS; attempt++) {
    bool isChunkSent = sendFrameChunk(frameId, chunkIndex, chunkCount, chunkData, chunkLength);

    if (isChunkSent) {
      return true;
    }

    delay(CHUNK_RETRY_DELAY_MS);
  }

  return false;
}

uint16_t calculateChunkCount(size_t frameLength) {
  return (frameLength + CHUNK_DATA_MAX_SIZE - 1) / CHUNK_DATA_MAX_SIZE;
}

bool sendFrame(camera_fb_t* frame) {
  uint16_t chunkCount = calculateChunkCount(frame->len);

  for (uint16_t chunkIndex = 0; chunkIndex < chunkCount; chunkIndex++) {
    size_t chunkOffset = chunkIndex * CHUNK_DATA_MAX_SIZE;
    size_t chunkLength = min(CHUNK_DATA_MAX_SIZE, frame->len - chunkOffset);

    bool isChunkSent = sendFrameChunkWithRetry(currentFrameId, chunkIndex, chunkCount, frame->buf + chunkOffset, chunkLength);

    if (!isChunkSent) {
      Serial.printf("[FRAME] Failed to send chunk %u/%u\n", chunkIndex + 1, chunkCount);
      return false;
    }

    delay(CHUNK_SEND_DELAY_MS);
  }

  return true;
}

bool isTimeForNextFrame() {
  unsigned long timeSinceLastFrameMs = millis() - lastFrameTimeMs;
  return timeSinceLastFrameMs >= FRAME_INTERVAL_MS;
}

void handleCaptureFailure() {
  consecutiveCaptureFailures++;
  updateCamState(CamState::ERROR);

  if (consecutiveCaptureFailures >= CAPTURE_MAX_CONSECUTIVE_FAILURES) {
    failBoot("Camera stuck");
  }
}

void sendImageToServer() {
  if (!isTimeForNextFrame()) {
    return;
  }

  lastFrameTimeMs = millis();

  camera_fb_t* frame = captureFrame();

  if (frame == nullptr) {
    handleCaptureFailure();
    return;
  }

  consecutiveCaptureFailures = 0;

  bool isFrameSent = sendFrame(frame);
  releaseFrame(frame);
  currentFrameId++;

  if (isFrameSent) {
    updateCamState(CamState::STREAMING);
  }
}