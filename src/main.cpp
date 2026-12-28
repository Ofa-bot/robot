#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include "eyes.h"

#define TFT_CS   10
#define TFT_DC   9
#define TFT_RST  8

Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);

void drawface(){
  tft.fillEllipse(80, 80, 30, 45, ILI9341_CYAN); // Draw a cyan circle in the center of the screen
  tft.fillEllipse(240, 80, 30, 45, ILI9341_CYAN); // Draw a dark cyan ellipse in the center of the screen
  tft.fillEllipse(240, 80, 30, 45, ILI9341_CYAN);
  tft.fillCircle(160, 160, 30, ILI9341_CYAN); // Draw a red triangle in the center of the screen
  tft.fillCircle(160, 150, 30, ILI9341_BLACK); // Draw a red triangle 
  tft.fillRect(60, 150, 200, 20, ILI9341_BLACK); // Erase old eye are

}

void setup() {
  
  tft.begin();               // Turn on communication with the display
  tft.setRotation(1);        // Rotate to landscape (320 wide x 240 tall)
  tft.fillScreen(ILI9341_BLACK); // Paint the whole screen black
  drawface();
}


void loop() {
  
}