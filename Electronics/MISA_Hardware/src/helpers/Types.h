#pragma once

struct WiFiNetwork {
  const char* ssid;
  const char* password;
};

struct MotorCommand {
  int panDeg;
  int tiltDeg;
};

struct StatusReport {
  bool laserOn;
  bool audioPlaying;
  int distanceCm;
  int panDeg;
  int tiltDeg;
};