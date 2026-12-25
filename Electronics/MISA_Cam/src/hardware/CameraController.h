#pragma once

#include <Arduino.h>
#include "esp_camera.h"

class CameraController {
public:
  // ! static class - blocks creating objects
  CameraController() = delete;

  // * creates the config and initializes the camera
  static bool init() {
    // ! can't work properly without extra RAM
    if (!psramFound()) {
      return false;
    }

    camera_config_t config = createConfig();
    esp_err_t result = esp_camera_init(&config);

    return result == ESP_OK;
  }

  // * every captured frame must be returned with release()
  static camera_fb_t* capture() {
    return esp_camera_fb_get();
  }

  // * returns the frame buffer to the camera
  static void release(camera_fb_t* frame) {
    esp_camera_fb_return(frame);
  }

private:
  inline static const int _pinXclk = 15;
  inline static const int _pinSda = 4;
  inline static const int _pinScl = 5;

  inline static const int _pinPclk = 13;
  inline static const int _pinVsync = 6;
  inline static const int _pinHref = 7;

  inline static const int _pinD0 = 11;
  inline static const int _pinD1 = 9;
  inline static const int _pinD2 = 8;
  inline static const int _pinD3 = 10;
  inline static const int _pinD4 = 12;
  inline static const int _pinD5 = 18;
  inline static const int _pinD6 = 17;
  inline static const int _pinD7 = 16;

  inline static const int _pinNotUsed = -1;
  inline static const int _xclkFreqHz = 15000000;
  inline static const int _jpegQuality = 12;
  inline static const int _frameBufferCount = 2;
  inline static const size_t _jpegBufferSize = 128 * 1024;
  inline static const framesize_t _frameSize = FRAMESIZE_VGA;

  static camera_config_t createConfig() {
    camera_config_t config = {};

    config.ledc_channel = LEDC_CHANNEL_0;
    config.ledc_timer = LEDC_TIMER_0;

    config.pin_d0 = _pinD0;
    config.pin_d1 = _pinD1;
    config.pin_d2 = _pinD2;
    config.pin_d3 = _pinD3;
    config.pin_d4 = _pinD4;
    config.pin_d5 = _pinD5;
    config.pin_d6 = _pinD6;
    config.pin_d7 = _pinD7;

    config.pin_xclk = _pinXclk;
    config.pin_pclk = _pinPclk;
    config.pin_vsync = _pinVsync;
    config.pin_href = _pinHref;

    config.pin_sccb_sda = _pinSda;
    config.pin_sccb_scl = _pinScl;

    config.pin_pwdn = _pinNotUsed;
    config.pin_reset = _pinNotUsed;

    config.xclk_freq_hz = _xclkFreqHz;
    config.pixel_format = PIXFORMAT_JPEG;
    config.frame_size = _frameSize;
    config.jpeg_quality = _jpegQuality; // * a lower number means better quality and a bigger image

    config.grab_mode = CAMERA_GRAB_LATEST;
    config.fb_location = CAMERA_FB_IN_PSRAM;
    config.fb_count = _frameBufferCount;
    config.jpeg_buffer_size = _jpegBufferSize;

    return config;
  }
};