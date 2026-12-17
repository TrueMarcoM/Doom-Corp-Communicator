#pragma once

class Battery {
private:
  int batteryPercent;

 //First step is to get the battery voltage. Later, convert it to a percentage.
  //Instructed by https://done.land/components/microcontroller/families/esp/esp32/developmentboards/esp32s/t-display/
  //https://docs.arduino.cc/language-reference/en/functions/analog-io/analogRead/?_gl=1*1ygmw4a*_up*MQ..*_ga*MTE0OTM0NTUxNi4xNzg2NTgwNTY1*_ga_NEXN8H46L5*czE3ODY1ODA1NjIkbzEkZzAkdDE3ODY1ODA1NjIkajYwJGwwJGg4NzIyMjc4Mw..
  int rawVoltage;
  float voltage;
  

public:
  void updateBattery();
  int getBatteryPercent();
};


