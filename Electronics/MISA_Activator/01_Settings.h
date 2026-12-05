#pragma once

#include <Arduino.h>

const int SERIAL_BAUD_RATE = 115200;

// ---- Status LED ----
const int LED_PIN = 38;
const uint8_t LED_BRIGHTNESS = 255;
const unsigned long LED_BLINK_FAST_MS = 200;
const unsigned long LED_BLINK_SLOW_MS = 600;

// ---- Servos ----
const int SERVO_PAN_PIN = 18;
const int SERVO_TILT_PIN = 10;
const int SERVO_MIN_PULSE_US = 500;
const int SERVO_MAX_PULSE_US = 2500;
const int PAN_MIN_DEG = 20;
const int PAN_MAX_DEG = 160;
const int TILT_MIN_DEG = 60;
const int TILT_MAX_DEG = 145;
const int HOME_PAN_DEG = 90;
const int HOME_TILT_DEG = 90;
const int SERVO_STEP_DEG = 1;
const unsigned long SERVO_STEP_INTERVAL_MS = 15;
const unsigned long SERVO_INIT_GAP_MS = 500;

// ---- Laser ----
const int LASER_PIN = 11;
const unsigned long LASER_MAX_ON_MS = 10000;
const unsigned long LASER_COOLDOWN_MS = 5000;
const int LASER_AIM_TOLERANCE_DEG = 3;
const unsigned long LASER_LOCK_HOLD_MS = 300;

// ---- Lidar (TF-Luna) ----
const int LIDAR_RX_PIN = 16;
const int LIDAR_TX_PIN = 17;
const unsigned long LIDAR_BAUD_RATE = 115200;
const uint8_t LIDAR_HEADER_BYTE = 0x59;
const int LIDAR_FRAME_SIZE = 9;
const uint16_t LIDAR_MIN_STRENGTH = 100;
const unsigned long LIDAR_DATA_TIMEOUT_MS = 500;

// ---- Display (TFT) ----
const int TFT_CS_PIN = 4;
const int TFT_DC_PIN = 5;
const int TFT_RST_PIN = 6;
const int TFT_MOSI_PIN = 7;
const int TFT_SCK_PIN = 15;
const int TFT_ROTATION = 3;
const unsigned long DISPLAY_REFRESH_MS = 200;

// ---- Audio (DFPlayer) ----
const int AUDIO_RX_PIN = 13;
const int AUDIO_TX_PIN = 12;
const int AUDIO_BUSY_PIN = 14;
const unsigned long AUDIO_BAUD_RATE = 9600;
const uint8_t AUDIO_VOLUME = 25;
const unsigned long AUDIO_BOOT_MS = 2000;
const unsigned long AUDIO_COMMAND_GAP_MS = 100;

enum class SoundId {
  TARGET_LOCKED = 1,
};

// ---- WiFi ----
struct WiFiNetwork {
  const char* name;
  const char* password;
};

const unsigned long WIFI_CONNECT_TIMEOUT_MS = 5000;
const unsigned long WIFI_STATUS_CHECK_INTERVAL_MS = 250;
const unsigned long WIFI_RECONNECT_TIMEOUT_MS = 10000;

// ---- mDNS ----
const char* const ACTIVATOR_MDNS_HOSTNAME = "esp-activator";
const char* const SERVER_MDNS_HOSTNAME = "misa-macbook-server";
const unsigned long SERVER_LOOKUP_TIMEOUT_MS = 2000;

// ---- UDP ----
const uint16_t ACTIVATOR_UDP_PORT = 20000;
const uint16_t SERVER_ACT_UDP_PORT = 20001;
const size_t UDP_PACKET_MAX_SIZE = 256;

// ---- Boot ----
const unsigned long BOOT_RESTART_DELAY_MS = 5000;

// ---- Activator State ----
enum class ActState {
  BOOT,
  WAITING,
  ACTIVE,
  ERROR,
};