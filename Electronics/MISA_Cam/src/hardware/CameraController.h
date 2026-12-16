#pragma once

#include <Arduino.h>
#include "esp_camera.h"

class CameraController {
public:
  static CameraController& getInstance() {
    static CameraController instance;
    return instance;
  }

  CameraController(const CameraController&) = delete;
  CameraController& operator=(const CameraController&) = delete;

  bool init() {
    if (!psramFound()) {
      return false;
    }

    camera_config_t config = createConfig();
    esp_err_t result = esp_camera_init(&config);

    return result == ESP_OK;
  }

  camera_fb_t* capture() {
    return esp_camera_fb_get();
  }

  void release(camera_fb_t* frame) {
    esp_camera_fb_return(frame);
  }

private:
  CameraController() {}

  const int pinXclk = 15;
  const int pinSda = 4;
  const int pinScl = 5;

  const int pinPclk = 13;
  const int pinVsync = 6;
  const int pinHref = 7;

  const int pinD0 = 11;
  const int pinD1 = 9;
  const int pinD2 = 8;
  const int pinD3 = 10;
  const int pinD4 = 12;
  const int pinD5 = 18;
  const int pinD6 = 17;
  const int pinD7 = 16;

  const int pinNotUsed = -1;
  const int xclkFreqHz = 15000000;
  const int jpegQuality = 12;
  const int frameBufferCount = 2;
  const size_t jpegBufferSize = 128 * 1024;

  camera_config_t createConfig() {
    camera_config_t config = {};

    config.ledc_channel = LEDC_CHANNEL_0;
    config.ledc_timer = LEDC_TIMER_0;

    config.pin_d0 = pinD0;
    config.pin_d1 = pinD1;
    config.pin_d2 = pinD2;
    config.pin_d3 = pinD3;
    config.pin_d4 = pinD4;
    config.pin_d5 = pinD5;
    config.pin_d6 = pinD6;
    config.pin_d7 = pinD7;

    config.pin_xclk = pinXclk;
    config.pin_pclk = pinPclk;
    config.pin_vsync = pinVsync;
    config.pin_href = pinHref;

    config.pin_sccb_sda = pinSda;
    config.pin_sccb_scl = pinScl;

    config.pin_pwdn = pinNotUsed;
    config.pin_reset = pinNotUsed;

    config.xclk_freq_hz = xclkFreqHz;
    config.pixel_format = PIXFORMAT_JPEG;
    config.frame_size = FRAMESIZE_VGA;
    config.jpeg_quality = jpegQuality;

    config.grab_mode = CAMERA_GRAB_LATEST;
    config.fb_location = CAMERA_FB_IN_PSRAM;
    config.fb_count = frameBufferCount;
    config.jpeg_buffer_size = jpegBufferSize;

    return config;
  }
};
