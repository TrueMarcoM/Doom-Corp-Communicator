#include "Cursor.h"
#include "DimensionsCoordinates.h"

Cursor::Cursor(TFT_eSPI &cursorTFT, int connectedAppOptionCount)
  : tft(cursorTFT), optionCount(connectedAppOptionCount) {

}

void Cursor::draw() {
  tft.fillRoundRect(x, y, CURSOR_WIDTH, CURSOR_HEIGHT, RADIUS, TFT_BLUE);
}

void Cursor::erase() {
  tft.fillRoundRect(x, y, CURSOR_WIDTH, CURSOR_HEIGHT, RADIUS, TFT_BLACK);
}

void Cursor::moveDown() {
  if (optionCount <= 0) {
    return;
  }
  erase();

  pointedOption = pointedOption + 1;

  if (pointedOption >= optionCount) {
    pointedOption = 0;
    y = CURSOR_Y;
  } else {
    y += CURSOR_HEIGHT + VERTICAL_SPACER;
  }

  draw();
}

void Cursor::moveUp() {
  if (optionCount <= 0) {
    return;
  }
  erase();

  pointedOption = pointedOption - 1;

  if (pointedOption < 0) {
    pointedOption = optionCount - 1;
    y = CURSOR_Y + ((CURSOR_HEIGHT + VERTICAL_SPACER) * pointedOption);
  } else {
    y -= CURSOR_HEIGHT + VERTICAL_SPACER;
  }

  draw();
}