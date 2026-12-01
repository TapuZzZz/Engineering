#pragma once

#include <Arduino.h>

const int SERIAL_BAUD_RATE = 115200;

// ---- Camera clock & control ----
const int CAM_PIN_XCLK = 15;
const int CAM_PIN_SIOD = 4;
const int CAM_PIN_SIOC = 5;

// ---- Camera sync ----
const int CAM_PIN_PCLK  = 13;
const int CAM_PIN_VSYNC = 6;
const int CAM_PIN_HREF  = 7;

// ---- Camera parallel data bus ----
const int CAM_PIN_D0 = 11;
const int CAM_PIN_D1 = 9;
const int CAM_PIN_D2 = 8;
const int CAM_PIN_D3 = 10;
const int CAM_PIN_D4 = 12;
const int CAM_PIN_D5 = 18;
const int CAM_PIN_D6 = 17;
const int CAM_PIN_D7 = 16;

// ---- Camera driver settings ----
const int PIN_NOT_USED = -1;
const int XCLK_FREQ_HZ = 15000000;
const int JPEG_QUALITY = 12;
const int FRAME_BUFFER_COUNT = 2;
const size_t JPEG_BUFFER_SIZE_BYTES = 128 * 1024;

// ---- LED Status ----
const int LED_PIN = 48;
const uint8_t LED_BRIGHTNESS = 255;
const unsigned long LED_BLINK_FAST_MS = 200;
const unsigned long LED_BLINK_SLOW_MS = 600;

// ---- Boot ----
const unsigned long BOOT_RESTART_DELAY_MS = 5000;

// ---- Camera State ----
enum class CamState {
  BOOT,
  WAITING,
  STREAMING,
  ERROR,
};

// ---- WiFi ----
struct WiFiNetwork {
  const char* name;
  const char* password;
};

// List of WiFi networks to try connecting to (In "CAM_0_Secrets.h") Named: WIFI_NETWORKS and WIFI_NETWORKS_COUNT
const unsigned long WIFI_CONNECT_TIMEOUT_MS = 5000;
const unsigned long WIFI_STATUS_CHECK_INTERVAL_MS = 250;
const unsigned long WIFI_RECONNECT_TIMEOUT_MS = 10000;

// ---- mDNS ----
const char* const CAMERA_MDNS_HOSTNAME = "misa-cam";

// ---- Server (MacBook) ----
const char* const SERVER_MDNS_HOSTNAME = "misa-macbook-server";
const uint16_t SERVER_UDP_PORT = 30001;
const uint16_t CAMERA_UDP_LOCAL_PORT = 30000;
const unsigned long SERVER_LOOKUP_TIMEOUT_MS = 2000;

// ---- Frame Sending ----
const unsigned long TARGET_FPS = 20;
const unsigned long FRAME_INTERVAL_MS = 1000 / TARGET_FPS;
const size_t CHUNK_HEADER_SIZE = 6;
const size_t CHUNK_DATA_MAX_SIZE = 1400;
const int CAPTURE_MAX_CONSECUTIVE_FAILURES = 10;
const unsigned long CHUNK_SEND_DELAY_MS = 2;
const int CHUNK_SEND_MAX_ATTEMPTS = 3;
const unsigned long CHUNK_RETRY_DELAY_MS = 5;