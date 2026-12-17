#pragma once
#include <TFT_eSPI.h>
#include "Cursor.h"

class Home {
private:
  TFT_eSPI &tft;
  int optionCount = 4;
  // Cursor cursor;
public:
  Cursor cursor; //temp
  Home(TFT_eSPI &homeTFT);
  void start();
  void update();

  void moveSelectionUp();
  void moveSelectionDown();

  // void setOptionCount(int optionCount);
  // void getOptionCount();
};