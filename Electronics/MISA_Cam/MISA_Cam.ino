#include "CAM_1_Settings.h"
#include "CAM_2_StatusLed.h"
#include "CAM_3_Boot.h"
#include "CAM_4_Camera.h"
#include "CAM_5_Network.h"
#include "CAM_6_SendingFrames.h"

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