#include "eyes.h"

void drawNormal(TFT_eSPI &tft) {
  tft.fillRect(60, 35, 200, 95, TFT_BLACK); // 1. Erase old eye area
  // 2. Write your tft.fillRoundRect / fillCircle / fillTriangle lines here
}

void drawSecondFace(TFT_eSPI &tft) {
  tft.fillRect(60, 35, 200, 95, TFT_BLACK); // 1. Erase old eye area
  // 2. Write your second expression's shapes here
}