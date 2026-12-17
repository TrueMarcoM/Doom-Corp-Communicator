#pragma once
#include <TFT_eSPI.h>
#include "Battery.h"
#include <time.h>

class MenuBar {
private:
  //Time
  TFT_eSPI &tft;
  Battery &battery;
  
  char hourMinuteString[10];
  time_t currentTime;
  int batteryPercent;
  char batteryPercentString[10];
  char activeApp[15];

  void displayBackground();
  void displayActiveApp();
  void displayTime();
  void displayBattery();
public:
  MenuBar(TFT_eSPI &menuBarTFT, Battery &deviceBattery);
  
  void display();
  void updateDisplay();
  // void displayBattery();

};
