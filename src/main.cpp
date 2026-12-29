#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <Adafruit_ST7789.h>

// Set to 1 for Wokwi simulator (ILI9341)
// Set to 0 for physical hardware (ST7789)
#define USE_WOKWI_SIM 1

#define TFT_CS   10
#define TFT_DC   9
#define TFT_RST  8

#define COLOR_BG 0x0000 // Black
#define COLOR_FG 0x07FF // Cyan

#if USE_WOKWI_SIM
  Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);
#else
  Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);
#endif

enum Expression {
  EXPR_HAPPY,
  EXPR_NEUTRAL,
  EXPR_SAD,
  EXPR_ANGRY,
  EXPR_SURPRISED,
  EXPR_COUNT
};

Expression currentExpr = EXPR_HAPPY;

// --- Eye Helpers ---

void clearEyesArea() {
  tft.fillRect(45, 25, 70, 103, COLOR_BG);
  tft.fillRect(205, 25, 70, 103, COLOR_BG);
}

void openEyes() {
  clearEyesArea();

  if (currentExpr == EXPR_SURPRISED) {
    tft.fillCircle(80, 80, 36, COLOR_FG);
    tft.fillCircle(240, 80, 36, COLOR_FG);
    return;
  }

  tft.fillEllipse(80, 80, 30, 45, COLOR_FG);
  tft.fillEllipse(240, 80, 30, 45, COLOR_FG);

  if (currentExpr == EXPR_SAD) {
    tft.fillTriangle(45, 25, 115, 25, 45, 65, COLOR_BG);
    tft.fillTriangle(205, 25, 275, 25, 275, 65, COLOR_BG);
  } else if (currentExpr == EXPR_ANGRY) {
    tft.fillTriangle(45, 25, 115, 25, 115, 65, COLOR_BG);
    tft.fillTriangle(205, 25, 275, 25, 205, 65, COLOR_BG);
  }
}

void closeEyes() {
  clearEyesArea();
  tft.drawFastHLine(55, 80, 50, COLOR_FG);
  tft.drawFastHLine(215, 80, 50, COLOR_FG);
}

// --- Mouth & Expression Functions ---

void clearMouthArea() {
  tft.fillRect(110, 129, 100, 78, COLOR_BG);
}

void exprHappy() {
  currentExpr = EXPR_HAPPY;
  openEyes();
  clearMouthArea();
  tft.fillCircle(160, 160, 30, COLOR_FG);
  tft.fillCircle(160, 150, 30, COLOR_BG);
  tft.fillRect(110, 145, 100, 25, COLOR_BG);
}

void exprNeutral() {
  currentExpr = EXPR_NEUTRAL;
  openEyes();
  clearMouthArea();
  tft.fillRoundRect(135, 162, 50, 8, 4, COLOR_FG);
}

void exprSad() {
  currentExpr = EXPR_SAD;
  openEyes();
  clearMouthArea();
  tft.fillCircle(160, 175, 25, COLOR_FG);
  tft.fillCircle(160, 183, 25, COLOR_BG);
  tft.fillRect(125, 168, 70, 35, COLOR_BG);
}

void exprAngry() {
  currentExpr = EXPR_ANGRY;
  openEyes();
  clearMouthArea();
  tft.fillRoundRect(135, 165, 50, 7, 3, COLOR_FG);
}

void exprSurprised() {
  currentExpr = EXPR_SURPRISED;
  openEyes();
  clearMouthArea();
  tft.fillCircle(160, 165, 16, COLOR_FG);
  tft.fillCircle(160, 165, 9, COLOR_BG);
}

void setExpression(Expression expr) {
  switch (expr) {
    case EXPR_HAPPY:     exprHappy(); break;
    case EXPR_NEUTRAL:   exprNeutral(); break;
    case EXPR_SAD:       exprSad(); break;
    case EXPR_ANGRY:     exprAngry(); break;
    case EXPR_SURPRISED: exprSurprised(); break;
    default:             exprHappy(); break;
  }
}

// --- Non-Blocking Blink ---

void updateBlink(unsigned long interval = 3000, unsigned long duration = 150) {
  static unsigned long lastBlinkTime = millis();
  static bool eyesClosed = false;
  const unsigned long now = millis();

  if (!eyesClosed && now - lastBlinkTime >= interval) {
    closeEyes();
    eyesClosed = true;
    lastBlinkTime = now;
  } else if (eyesClosed && now - lastBlinkTime >= duration) {
    openEyes();
    eyesClosed = false;
    lastBlinkTime = now;
  }
}

void setup() {
  Serial.begin(115200);
  SPI.begin(12, 13, 11);

  #if USE_WOKWI_SIM
    tft.begin();
    tft.setRotation(1);
  #else
    tft.init(240, 320);
    tft.invertDisplay(false);
    tft.setRotation(3);
  #endif

  tft.fillScreen(COLOR_BG);
  exprHappy();
}

void loop() {
  updateBlink();
  // Switch moods anytime with: exprHappy(), exprNeutral(), exprSad(), exprAngry(), exprSurprised()
}