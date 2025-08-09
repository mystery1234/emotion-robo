#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET     -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void drawHappyFace() {
  display.clearDisplay();
  display.drawCircle(64, 32, 30, SSD1306_WHITE);
  display.fillCircle(45, 25, 5, SSD1306_WHITE);
  display.fillCircle(83, 25, 5, SSD1306_WHITE);

  //smile
  display.drawLine(44, 40, 54, 50, SSD1306_WHITE);
  display.drawLine(54, 50, 74, 50, SSD1306_WHITE);
  display.drawLine(74, 50, 84, 40, SSD1306_WHITE);
  display.display();
}

void drawSadFace() {
  display.clearDisplay();
  display.drawCircle(64, 32, 30, SSD1306_WHITE);
  // sad eyes 
  display.drawLine(40, 25, 50, 25, SSD1306_WHITE);
  display.drawLine(78, 25, 88, 25, SSD1306_WHITE);
  // sad mouth 
  display.drawLine(44, 50, 54, 40, SSD1306_WHITE);
  display.drawLine(54, 40, 74, 40, SSD1306_WHITE);
  display.drawLine(74, 40, 84, 50, SSD1306_WHITE);
  display.display();
}

void drawNeutralFace() {
  display.clearDisplay();
  display.drawCircle(64, 32, 30, SSD1306_WHITE);
  // neutral eyes
  display.fillCircle(45, 25, 2, SSD1306_WHITE);
  display.fillCircle(83, 25, 2, SSD1306_WHITE);
  // Neutral mouth
  display.drawLine(44, 45, 84, 45, SSD1306_WHITE);
  display.display();
}

void setup() {
  Serial.begin(115200);
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  drawNeutralFace();
}

void loop() {
  if (Serial.available()) {
    char cmd = Serial.read();
    if (cmd == 'H') {
      drawHappyFace();
    } else if (cmd == 'S') {
      drawSadFace();
    } else if (cmd == 'N') {
      drawNeutralFace();
    }
  }
}
