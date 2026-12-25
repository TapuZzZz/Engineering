#include "src/helpers/Types.h"
#include "src/helpers/WifiHelper.h"
#include "src/helpers/MdnsHelper.h"
#include "src/hardware/StatusLed.h"
#include "src/hardware/CameraController.h"
#include "src/communication/FrameSender.h"
#include "src/communication/KeepAliveServer.h"

const unsigned int fpsTarget = 22;
const unsigned long frameIntervalMs = 1000 / fpsTarget;
unsigned long lastFrameMs = 0;

const unsigned long restartDelayMs = 5000;

const unsigned long wifiLostTimeoutMs = 10000;
bool isWifiLost = false;
unsigned long wifiLostMs = 0;

void setup() {
  StatusLed::getInstance().setState(CamState::BOOT);

  if (!CameraController::getInstance().init()) {
    restartSystem();
  }

  if (!WifiHelper::begin()) {
    restartSystem();
  }

  if (!MdnsHelper::begin()) {
    restartSystem();
  }

  IPAddress serverIp = MdnsHelper::findServer();

  if (!MdnsHelper::isFound(serverIp)) {
    restartSystem();
  }

  if (!FrameSender::begin(serverIp)) {
    restartSystem();
  }

  if (!KeepAliveServer::begin(serverIp)) {
    restartSystem();
  }
}

void loop() {
  StatusLed::getInstance().updateBlink();

  if (!checkWifi()) {
    return;
  }

  KeepAliveServer::update();
  if (!KeepAliveServer::isComputerAlive()) {
    StatusLed::getInstance().updateState(CamState::WAITING);
    return;
  }

  sendNextFrame();
}

void restartSystem() {
  StatusLed::getInstance().setState(CamState::ERROR);

  unsigned long restartStartMs = millis();

  while (millis() - restartStartMs < restartDelayMs) {
    StatusLed::getInstance().updateBlink();
  }

  ESP.restart();
}

// ? should be in the (WifiHelper.h)
bool checkWifi() {
  if (WifiHelper::isConnected()) {
    isWifiLost = false;
    return true;
  }

  if (!isWifiLost) {
    isWifiLost = true;
    wifiLostMs = millis();

    StatusLed::getInstance().setState(CamState::WAITING);
  }

  if (millis() - wifiLostMs >= wifiLostTimeoutMs) {
    restartSystem();
  }

  return false;
}

// ? should be in the (FrameSender.h)
void sendNextFrame() {
  if (millis() - lastFrameMs < frameIntervalMs) {
    return;
  }

  lastFrameMs = millis();

  camera_fb_t* frame = CameraController::getInstance().capture();

  if (frame == nullptr) {
    return;
  }

  bool sent = FrameSender::sendFrame(frame);

  CameraController::getInstance().release(frame);

  if (sent) {
    StatusLed::getInstance().updateState(CamState::STREAMING);
  }
}