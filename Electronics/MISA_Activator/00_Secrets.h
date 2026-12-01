#pragma once

#include <Arduino.h>
#include "01_Settings.h"

const WiFiNetwork WIFI_NETWORKS[] = {
  {"Amal-Student", "Amal1@st"},
  {"MISA-NET", "03032007"},
  {"Artyom Kiselhof’s iPhone", "03032007"},
};

const int WIFI_NETWORKS_COUNT = sizeof(WIFI_NETWORKS) / sizeof(WIFI_NETWORKS[0]);