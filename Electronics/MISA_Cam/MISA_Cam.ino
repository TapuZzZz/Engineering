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
const unsigned long serverSearchDelayMs = 1000;

const unsigned long wifiLostTimeoutMs = 10000;
bool isWifiLost = false;
unsigned long wifiLostMs = 0;


void setup() {
  StatusLed::getInstance().setState(CamState::BOOT);

  if (!CameraController::init()) {
    restartSystem();
  }

  if (!WifiHelper::begin()) {
    restartSystem();
  }

  if (!MdnsHelper::begin()) {
    restartSystem();
  }

  IPAddress serverIp = waitForServer();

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

// * helper functions - keep the main loop clean
// ! they stay here and not inside a class, because each one combines several classes

void waitWithBlink(unsigned long waitMs) {
  unsigned long startMs = millis();

  while (millis() - startMs < waitMs) {
    StatusLed::getInstance().updateBlink();
  }
}

IPAddress waitForServer() {
  StatusLed::getInstance().updateState(CamState::WAITING);

  IPAddress serverIp = MdnsHelper::findServer();

  while (!MdnsHelper::isFound(serverIp)) {
    waitWithBlink(serverSearchDelayMs);
    serverIp = MdnsHelper::findServer();
  }

  return serverIp;
}

void restartSystem() {
  StatusLed::getInstance().setState(CamState::ERROR);

  waitWithBlink(restartDelayMs);

  ESP.restart();
}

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

void sendNextFrame() {
  if (millis() - lastFrameMs < frameIntervalMs) {
    return;
  }

  lastFrameMs = millis();

  camera_fb_t* frame = CameraController::capture();

  if (frame == nullptr) {
    StatusLed::getInstance().updateState(CamState::ERROR);
    return;
  }

  bool sent = FrameSender::sendFrame(frame);

  CameraController::release(frame);

  if (sent) {
    StatusLed::getInstance().updateState(CamState::STREAMING);
  }
}