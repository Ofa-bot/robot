#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <RTClib.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include "eyes.h"

#define TFT_CS   10
#define TFT_DC   9
#define TFT_RST  8

#define I2C_SDA  6
#define I2C_SCL  7

// Use the DS1307 stand-in in Wokwi.
// Change to 0 when you connect a physical DS3231.
#define USE_WOKWI_DS1307 1

#if USE_WOKWI_DS1307
RTC_DS1307 rtc;
#else
RTC_DS3231 rtc;
#endif

Adafruit_MPU6050 mpu;
Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);

void drawface() {
  tft.fillEllipse(80, 80, 30, 45, ILI9341_CYAN);
  tft.fillEllipse(240, 80, 30, 45, ILI9341_CYAN);
  tft.fillCircle(160, 160, 30, ILI9341_CYAN);
  tft.fillCircle(160, 150, 30, ILI9341_BLACK);
  tft.fillRect(60, 150, 200, 20, ILI9341_BLACK);
}

void closeEyes() {
  tft.fillRect(49, 34, 62, 93, ILI9341_BLACK);
  tft.fillRect(209, 34, 62, 93, ILI9341_BLACK);
  tft.drawFastHLine(55, 80, 50, ILI9341_CYAN);
  tft.drawFastHLine(215, 80, 50, ILI9341_CYAN);
}

void setup() {
  Serial.begin(115200);

  // Match the SPI wiring in diagram.json:
  // SCK = GPIO 12, MISO = GPIO 13, MOSI = GPIO 11
  SPI.begin(12, 13, 11);

  Wire.begin(I2C_SDA, I2C_SCL);

  tft.begin();
  tft.setRotation(1);
  tft.fillScreen(ILI9341_BLACK);
  drawface();

  if (rtc.begin()) {
    Serial.println("RTC connected");
  } else {
    Serial.println("RTC not found");
  }

  // AD0 is high in diagram.json, so the MPU6050 address is 0x69.
  if (mpu.begin(0x69)) {
    Serial.println("MPU6050 connected");
  } else {
    Serial.println("MPU6050 not found");
  }
}

void loop() {
  const unsigned long blinkInterval = 3000;
  const unsigned long blinkDuration = 150;

  static unsigned long lastBlinkTime = millis();
  static bool eyesClosed = false;

  const unsigned long now = millis();

  if (!eyesClosed && now - lastBlinkTime >= blinkInterval) {
    closeEyes();
    eyesClosed = true;
    lastBlinkTime = now;
  } else if (eyesClosed && now - lastBlinkTime >= blinkDuration) {
    drawface();
    eyesClosed = false;
    lastBlinkTime = now;
  }
}