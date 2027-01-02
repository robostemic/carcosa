#include <Arduino.h>
#include "SensorHub.h"

SensorHub hub;

void setup() {
#if defined(PROFILE_WALLOPS)
  SensorHubConfig config = SensorHubConfig::makeWallops();
#elif defined(PROFILE_SEMI)
  SensorHubConfig config = SensorHubConfig::makeSemi();
#else
  SensorHubConfig config = SensorHubConfig::makeBenchie();
#endif

  Serial.begin(config.serial_baud);
  while (!Serial && millis() < 3000) {}
  delay(200);
  Serial.println("Delay hit");
  hub.begin(config);
}

void loop() {
  hub.update();
}