#include "src/helpers/Types.h"
#include "src/helpers/WifiHelper.h"
#include "src/helpers/MdnsHelper.h"
#include "src/hardware/ServoController.h"
#include "src/hardware/LaserController.h"
#include "src/hardware/LidarController.h"
#include "src/hardware/AudioController.h"
#include "src/hardware/DisplayController.h"
#include "src/communication/UdpCommands.h"
#include "src/communication/TcpReporter.h"

const unsigned long displayRefreshMs = 200;
unsigned long lastDisplayMs = 0;

const unsigned long statusIntervalMs = 200;
unsigned long lastStatusMs = 0;

void setup() {
  DisplayController::getInstance().init();
  DisplayController::getInstance().showState(DisplayState::BOOT);

  LaserController::getInstance().init();
  ServoController::getInstance().init();
  LidarController::getInstance().init();
  AudioController::getInstance().init();

  DisplayController::getInstance().showState(DisplayState::WAITING);

  DisplayController::getInstance().showInfo("WiFi connecting ");

  while (!WifiHelper::begin()) {
    delay(1000);
  }

  while (!MdnsHelper::begin()) {
    delay(1000);
  }

  while (!UdpCommands::begin()) {
    delay(1000);
  }

  waitForServer();
}

void loop() {
  if (!TcpReporter::isConnected()) {
    waitForServer();
    return;
  }

  MotorCommand command;

  if (UdpCommands::hasCommand() && UdpCommands::readCommand(command)) {
    ServoController::getInstance().setTargetAngles(command.panDeg, command.tiltDeg);
  }

  ServoController::getInstance().update();
  LaserController::getInstance().update();
  LidarController::getInstance().update();

  refreshDisplay();
  sendStatus();
}

void waitForServer() {
  LaserController::getInstance().off();
  ServoController::getInstance().goHome();
  DisplayController::getInstance().showState(DisplayState::WAITING);

  while (!connectToServer()) {
    delay(1000);
  }

  DisplayController::getInstance().showState(DisplayState::ACTIVE);
}

bool connectToServer() {
  if (!WifiHelper::isConnected()) {
    DisplayController::getInstance().showInfo("WiFi connecting ");

    if (!WifiHelper::begin()) {
      return false;
    }
  }

  DisplayController::getInstance().showInfo("Finding server  ");
  IPAddress serverIp = MdnsHelper::findServer();

  if (!MdnsHelper::isFound(serverIp)) {
    return false;
  }

  DisplayController::getInstance().showInfo("Server connect  ");
  return TcpReporter::begin(serverIp);
}

void refreshDisplay() {
  if (millis() - lastDisplayMs < displayRefreshMs) {
    return;
  }

  lastDisplayMs = millis();

  LidarController& lidar = LidarController::getInstance();
  DisplayController::getInstance().showLidar(lidar.getDistanceCm(), lidar.getStrength(), lidar.isValid());
}

void sendStatus() {
  if (millis() - lastStatusMs < statusIntervalMs) {
    return;
  }

  lastStatusMs = millis();

  StatusReport report;
  report.laserOn = LaserController::getInstance().isOn();
  report.audioPlaying = AudioController::getInstance().isPlaying();
  report.distanceCm = LidarController::getInstance().getDistanceCm();
  report.panDeg = ServoController::getInstance().getPanAngle();
  report.tiltDeg = ServoController::getInstance().getTiltAngle();

  TcpReporter::sendStatus(report);
}