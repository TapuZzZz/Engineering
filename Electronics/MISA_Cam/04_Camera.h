#pragma once

#include <Arduino.h>
#include "esp_camera.h"
#include "CAM_1_Settings.h"

camera_config_t createCameraConfig() {
  camera_config_t config = {};

  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;

  config.pin_d0 = CAM_PIN_D0;
  config.pin_d1 = CAM_PIN_D1;
  config.pin_d2 = CAM_PIN_D2;
  config.pin_d3 = CAM_PIN_D3;
  config.pin_d4 = CAM_PIN_D4;
  config.pin_d5 = CAM_PIN_D5;
  config.pin_d6 = CAM_PIN_D6;
  config.pin_d7 = CAM_PIN_D7;

  config.pin_xclk = CAM_PIN_XCLK;
  config.pin_pclk = CAM_PIN_PCLK;
  config.pin_vsync = CAM_PIN_VSYNC;
  config.pin_href = CAM_PIN_HREF;

  config.pin_sccb_sda = CAM_PIN_SIOD;
  config.pin_sccb_scl = CAM_PIN_SIOC;

  config.pin_pwdn = PIN_NOT_USED;
  config.pin_reset = PIN_NOT_USED;

  config.xclk_freq_hz = XCLK_FREQ_HZ;
  config.pixel_format = PIXFORMAT_JPEG;
  config.frame_size = FRAMESIZE_VGA;
  config.jpeg_quality = JPEG_QUALITY;

  config.grab_mode = CAMERA_GRAB_LATEST;
  config.fb_location = CAMERA_FB_IN_PSRAM;
  config.fb_count = FRAME_BUFFER_COUNT;
  config.jpeg_buffer_size = JPEG_BUFFER_SIZE_BYTES;

  return config;
}

bool initCamera() {
  if (!psramFound()) {
    Serial.println("[CAMERA] PSRAM not found, enable OPI PSRAM");
    return false;
  }

  camera_config_t config = createCameraConfig();
  esp_err_t initResult = esp_camera_init(&config);

  if (initResult != ESP_OK) {
    Serial.printf("[CAMERA] Init failed: 0x%x\n", initResult);
    return false;
  }

  Serial.println("[CAMERA] Init OK");
  return true;
}

camera_fb_t* captureFrame() {
  camera_fb_t* frame = esp_camera_fb_get();

  if (frame == nullptr) {
    Serial.println("[CAMERA] Capture failed");
  }

  return frame;
}

void releaseFrame(camera_fb_t* frame) {
  esp_camera_fb_return(frame);
}