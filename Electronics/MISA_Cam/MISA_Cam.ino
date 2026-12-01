#include "01_Settings.h"
#include "02_StatusLed.h"
#include "03_Boot.h"
#include "04_Camera.h"
#include "05_Network.h"
#include "06_SendingFrames.h"

void setup() {
  bootSystem();
}

void loop() {
  handleLedBlinking();

  bool isConnected = checkConnectionState();
  if (!isConnected) {
    if (isWiFiLostTooLong()) {
      failBoot("[loop] WiFi lost");
    }
    return;
  }

  sendImageToServer();
}