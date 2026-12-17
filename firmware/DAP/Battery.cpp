#include "Battery.h"
#include <Arduino.h>
#include "HardwareConfig.h"
#include "Pins.h"

void Battery::updateBattery() {
  //First step is to get the battery voltage. Later, convert it to a percentage.
  //Instructed by https://done.land/components/microcontroller/families/esp/esp32/developmentboards/esp32s/t-display/
  //https://docs.arduino.cc/language-reference/en/functions/analog-io/analogRead/?_gl=1*1ygmw4a*_up*MQ..*_ga*MTE0OTM0NTUxNi4xNzg2NTgwNTY1*_ga_NEXN8H46L5*czE3ODY1ODA1NjIkbzEkZzAkdDE3ODY1ODA1NjIkajYwJGwwJGg4NzIyMjc4Mw..
  rawVoltage = analogRead(BATTERY_PIN);
  voltage = ((float)rawVoltage / ADC_STEPS) * REFERENCE_VOLTAGE;
  // voltage = analogReadMilliVolts(BATTERY_PIN) / 1000.0;
  voltage = voltage * 2.04;
  batteryPercent = ((voltage - 3.3) / (4.2 - 3.3)) * 100;
  // batteryPercent = constrain(batteryPercent, 0, 100);

  Serial.printf("Raw ADC: %d\n", rawVoltage);
  Serial.printf("ADC Voltage: %.3f V\n", voltage);
  Serial.printf("Battery Voltage: %.3f V\n", voltage);
  Serial.printf("Battery Percentage: %d%%\n", batteryPercent);
}

int Battery::getBatteryPercent() {
  return batteryPercent;
}

