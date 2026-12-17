#include "MenuBar.h"
#include "DimensionsCoordinates.h"
#include <time.h>
#include <esp_sntp.h>
#include <WiFi.h>
#include "HardwareConfig.h"
#include "Pins.h"

MenuBar::MenuBar(TFT_eSPI &menuBarTFT, Battery &deviceBattery) : tft(menuBarTFT), battery(deviceBattery) {
  
}

void MenuBar::display() {
  displayBackground();
  displayTime();
  displayActiveApp();
  displayBattery();
}

void MenuBar::displayBackground() {
  tft.fillRoundRect(MENU_BAR_X, MENU_BAR_Y, MENU_BAR_WIDTH, MENU_BAR_HEIGHT, 8, TFT_BLUE);
}

void MenuBar::displayTime() {
  // currentTime = time(NULL); //how long does it take for this to be assigned to currentTime
  // //--:-- --

  // //
  
  // if (currentTime != (time_t)(-1)) {
  //   // Serial.printf("The current time is %s local);
  //   strftime(hourMinuteString, sizeof(hourMinuteString), "%I:%M %p", localtime(&currentTime));
  //   tft.fillRect(TIME_X, TIME_Y, TIME_WIDTH, TIME_HEIGHT, TFT_BLUE); //Clear old results
  //   tft.drawString(&hourMinuteString[0], TIME_X, TIME_Y);
  //   Serial.printf("The time is: %s\n", hourMinuteString);  //read the time via a library or something, write the values to the hour and minute variables
  // } else {
  //   Serial.print("Time didn't work");
  // }


  // struct tm timeInfo;
  // if (getLocalTime(&timeInfo)) {
  //   // currentTime = time(NULL);
  //   strftime(hourMinuteString, sizeof(hourMinuteString), "%I:%M %p", &timeInfo);
  //   tft.fillRect(TIME_X, TIME_Y, TIME_WIDTH, TIME_HEIGHT, TFT_BLUE); //Clear old results
  //   tft.drawString(&hourMinuteString[0], TIME_X, TIME_Y);
  //   Serial.printf("The time is: %s\n", hourMinuteString);  //read the time via a library or something, write the values to the hour and minute variables
  // } else {
  //   strcpy(hourMinuteString, "--:-- --");
  //   tft.fillRect(TIME_X, TIME_Y, TIME_WIDTH, TIME_HEIGHT, TFT_BLUE); //Clear old results
  //   tft.drawString(&hourMinuteString[0], TIME_X, TIME_Y);
  // }

  struct tm timeInfo;
  if (!getLocalTime(&timeInfo, 0)) {
    strcpy(hourMinuteString, "--:-- --");
    tft.fillRect(TIME_X, TIME_Y, TIME_WIDTH, TIME_HEIGHT, TFT_BLUE); //Clear old results
    tft.drawString(&hourMinuteString[0], TIME_X, TIME_Y);
  } else {
    currentTime = time(NULL);
    strftime(hourMinuteString, sizeof(hourMinuteString), "%I:%M %p", &timeInfo);
    tft.fillRect(TIME_X, TIME_Y, TIME_WIDTH, TIME_HEIGHT, TFT_BLUE); //Clear old results
    tft.drawString(&hourMinuteString[0], TIME_X, TIME_Y);
    Serial.printf("The time is: %s\n", hourMinuteString);  //read the time via a library or something, write the values to the hour and minute variables
  
  }
}

void MenuBar::displayBattery() {
  battery.updateBattery();
  batteryPercent = battery.getBatteryPercent();
  sprintf(batteryPercentString, "%3d%%", batteryPercent);  //destination, source data (in this case, a variable so we include the format specifier format like normal)

  tft.drawRect(BATTERY_BAR_X, BATTERY_BAR_Y, BATTERY_BAR_WIDTH, BATTERY_BAR_HEIGHT, TFT_WHITE);
  
  tft.fillRect(BATTERY_BAR_INTERIOR_X, BATTERY_BAR_INTERIOR_Y, BATTERY_BAR_INTERIOR_WIDTH, BATTERY_BAR_INTERIOR_HEIGHT, TFT_BLACK); //Clear old results
  tft.fillRect(BATTERY_PERCENT_X, BATTERY_PERCENT_Y, BATTERY_PERCENT_WIDTH, BATTERY_PERCENT_HEIGHT, TFT_BLUE); //Clear old results
  if (batteryPercent > 100) {
    tft.fillRect(BATTERY_BAR_INTERIOR_X, BATTERY_BAR_INTERIOR_Y, 30, BATTERY_BAR_INTERIOR_HEIGHT, TFT_GREEN);
    tft.drawString(" >>>", BATTERY_PERCENT_X, BATTERY_PERCENT_Y);  //TBC coordinates
  } else {
    tft.fillRect(BATTERY_BAR_INTERIOR_X, BATTERY_BAR_INTERIOR_Y, (batteryPercent * 30)/100, BATTERY_BAR_INTERIOR_HEIGHT, TFT_GREEN);
    tft.drawString(batteryPercentString, BATTERY_PERCENT_X, BATTERY_PERCENT_Y);  //TBC coordinates
  }
}

void MenuBar::displayActiveApp() {
  
}

void MenuBar::updateDisplay() {
  // time_t newTime = time(NULL); //newTime is the latest time. currentTime now acts as the previousTime
  // int newBatteryPercent = battery.getBatteryPercent();
  displayTime();
  displayBattery();
  // if (newTime / 60 != currentTime / 60) { //if the minutes don't match
  //   displayTime();
  // }

  // if (newBatteryPercent != batteryPercent) {
  //   displayBattery();
  // }
}