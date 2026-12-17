#pragma once
#include <TFT_eSPI.h>
#include "DimensionsCoordinates.h"

class Cursor {
private:
  TFT_eSPI &tft;

  int pointedOption = 0;
  int optionCount;

  int x = CURSOR_X;
  int y = CURSOR_Y;

  void erase();

public:
  Cursor(TFT_eSPI &cursorTFT, int connectedAppOptionCount);

  void draw();
  void moveDown();
  void moveUp();
};