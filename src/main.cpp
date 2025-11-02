#include <Arduino.h>
#include "app_logic.h"

void setup() {
  Serial.begin(115200);
  Serial.println("ESP32 Piano Page Turner Starting...");
  
  AppLogic::init();
  
  Serial.println("Setup complete!");
}

void loop() {
  AppLogic::update();
}