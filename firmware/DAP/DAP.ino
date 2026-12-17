//DIRECTIVES
#include <stdio.h>
#include <stdint.h>
#include <TFT_eSPI.h>

#include "MenuBar.h"
#include "Battery.h"
#include <time.h>
#include "Home.h"
#include <WiFi.h>
#include <RotaryEncoder.h>

#include "DimensionsCoordinates.h"
#include "HardwareConfig.h"
#include "Pins.h"



//States
int encoderCenterButtonState = LOW;
int lastCenterButtonState = HIGH;

//============================================================//
//Coordinates, dimensions, margins, etc
//Defined in DimensionsCoordinates.h
const char *ssid = "SSID_NAME";
const char *password = "PASSWORD";

const char *ntpServer1 = "pool.ntp.org";
const char *ntpServer2 = "time.nist.gov";
const long gmtOffset_sec = -28800;
const long daylightOffset_sec = 3600;

long previousMillis = 0;
const long interval = 60000;


TFT_eSPI tft;
Battery battery;
MenuBar menuBar(tft, battery);
int activeApp = 0; //Home
int previousApp = 0;
bool appChanged = false;

RotaryEncoder encoder(ENCODER_ENCA, ENCODER_ENCB, RotaryEncoder::LatchMode::TWO03);
//Apps
Home home(tft);

int encaState;
int encaLastState;

int last_rotary = 0;

bool syncFlag = false;


void setup() {
  Serial.begin(460800);
  pinMode(ENCODER_ENCA, INPUT_PULLUP);
  pinMode(ENCODER_ENCB, INPUT_PULLUP);
  encaLastState = digitalRead(ENCODER_ENCA);

  pinMode(14, OUTPUT);
  digitalWrite(14, HIGH);

  analogReadResolution(ADC_RES_BITS);              //why?
  analogSetPinAttenuation(BATTERY_PIN, ADC_11db);  //why not able to do 12db

  // attachInterrupt(digitalPinToInterrupt(ENCODER_ENCA), checkPosition, CHANGE);
  // attachInterrupt(digitalPinToInterrupt(ENCODER_ENCB), checkPosition, CHANGE);

  tft.init();
  tft.setRotation(1);
  tft.setTextColor(TFT_WHITE);
  tft.fillScreen(TFT_BLACK);  //didnt include the dimensions, its fine I assume  //correct, after rotating, the w and heights are reversed
  tft.setTextSize(1);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" CONNECTED");
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer1, ntpServer2);


  menuBar.display();
  home.start();
}

// void loop() {
//   long currentMillis = millis();

//   if (currentMillis - previousMillis >= interval) { //Calling updates to display once every minute. Although we'll see about time stuff. I dont think itll cause issues.
//     previousMillis = currentMillis;
//     menuBar.updateDisplay();
//   }

//   int curr_rotary = encoder.getPosition();
//   RotaryEncoder::Direction direction = encoder.getDirection();

//   if (curr_rotary != last_rotary) {
//     Serial.print("Encoder value: ");
//     Serial.print(curr_rotary);
//     Serial.print(" direction: ");
//     Serial.println((int)direction);
//     if ((int)direction == 1) { //CCW
//       home.moveSelectionUp();
//     } else if ((int)direction == -1) { //CW
//       home.moveSelectionDown();
//     }
//     last_rotary = curr_rotary;
//   }

void loop() {
  long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) { //Update the menu bar every minute (Mainly for time and battery updating)
    previousMillis = currentMillis;
    menuBar.updateDisplay();
  }
  encoder.tick(); //Checks the state of the encoder. It reads the current levels of the encoder's signal pins.
  int curr_rotary = encoder.getPosition();

  while (last_rotary < curr_rotary) {
    home.moveSelectionUp();
    last_rotary++;
  }

  while (last_rotary > curr_rotary) {
    home.moveSelectionDown();
    last_rotary--;
  }

  struct tm timeInfo;
  if (syncFlag == false) {
    if (getLocalTime(&timeInfo, 0)) {
      menuBar.updateDisplay();
      syncFlag = true;
    }
  }

  if (activeApp != previousApp) {
    appChanged = true;

    menuBar.updateDisplay();
    switch (activeApp) {
      case 0: 
        home.start();
        break;
      case 1:
      // music.start();
        break;
      default: 
        delay(100);
        
    }
    previousApp = activeApp;
  }

  


}

