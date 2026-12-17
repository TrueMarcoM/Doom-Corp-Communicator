#include "Home.h"
#include "DimensionsCoordinates.h"

Home::Home(TFT_eSPI &homeTFT) : tft(homeTFT), cursor(homeTFT, optionCount) {

}

void Home::start() {
  // tft.drawString("Music", TIME_X, TIME_Y + (TIME_HEIGHT * 3));
  // tft.drawString("Clock", TIME_X, TIME_Y + (TIME_HEIGHT * 5));
  // tft.drawString("Remote", TIME_X, TIME_Y + (TIME_HEIGHT * 7));
  // tft.drawString("Settings", TIME_X, TIME_Y + (TIME_HEIGHT * 9));

  // tft.fillRoundRect(MENU_BAR_X, MENU_BAR_Y + 4 + MENU_BAR_HEIGHT + VERTICAL_SPACER, MENU_BAR_WIDTH, MENU_BAR_HEIGHT, 8, TFT_BLUE);
  // tft.fillRoundRect(MENU_BAR_X, MENU_BAR_Y + 4 + ((MENU_BAR_HEIGHT + VERTICAL_SPACER) * 2), MENU_BAR_WIDTH, MENU_BAR_HEIGHT, 8, TFT_BLUE);
  // tft.fillRoundRect(MENU_BAR_X, MENU_BAR_Y + 4 + ((MENU_BAR_HEIGHT + VERTICAL_SPACER) * 3), MENU_BAR_WIDTH, MENU_BAR_HEIGHT, 8, TFT_BLUE);
  // tft.fillRoundRect(MENU_BAR_X, MENU_BAR_Y + 4 + ((MENU_BAR_HEIGHT + VERTICAL_SPACER) * 4), MENU_BAR_WIDTH, MENU_BAR_HEIGHT, 8, TFT_BLUE);



  tft.drawString("Music", TIME_X, TIME_Y + 4 + MENU_BAR_HEIGHT + VERTICAL_SPACER);
  tft.drawString("Clock", TIME_X, TIME_Y + 4 + ((MENU_BAR_HEIGHT + VERTICAL_SPACER) * 2));
  tft.drawString("Remote", TIME_X, TIME_Y + 4 + ((MENU_BAR_HEIGHT + VERTICAL_SPACER) * 3));
  tft.drawString("Settings", TIME_X, TIME_Y + 4 +((MENU_BAR_HEIGHT + VERTICAL_SPACER) * 4));
  // tft.drawString("Clock", TIME_X, TIME_Y + (TIME_HEIGHT * 5));
  // tft.drawString("Remote", TIME_X, TIME_Y + (TIME_HEIGHT * 7));
  // tft.drawString("Settings", TIME_X, TIME_Y + (TIME_HEIGHT * 9));

  cursor.draw();
}

void Home::update() {
  
}

void Home::moveSelectionUp() {
  cursor.moveUp();
}

void Home::moveSelectionDown() {
  cursor.moveDown();
}


  // tft.drawString("[=]", STRAIGHT_END_X - 17, TIME_Y + (TIME_HEIGHT * 3));
