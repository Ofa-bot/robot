#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include "eyes.h"

#define TFT_CS   10
#define TFT_DC   9
#define TFT_RST  8

Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);



void setup() {
  SPI.begin(12, 13, 11, 10); // SCK=12, MISO=13, MOSI=11, CS=10
  tft.begin();               // Turn on communication with the display
  tft.setRotation(1);        // Rotate to landscape (320 wide x 240 tall)
  tft.fillScreen(ILI9341_BLACK); // Paint the whole screen black
}


void loop() {
  
}