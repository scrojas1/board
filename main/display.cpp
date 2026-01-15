#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include "config.h"
#include "display.h"

static Adafruit_SSD1306 display(OLED_W, OLED_H, &Wire, -1);

void display_begin() {
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    while (1) { delay(10); }
  }
  display.clearDisplay();
  display.display();
}

static void header(const char *title, const InputState &in) {
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  // Row 0 (y=0)
  display.setCursor(0, 0);
  display.print(title);

  // Right side (still row 0)
  display.setCursor(74, 0);
  display.print("P:");
  display.print(in.potRaw);

  // Divider line at y=9 (fits 32px screens)
  display.drawLine(0, 9, 127, 9, SSD1306_WHITE);
}

void display_render(uint8_t page, const SensorReadings &r, const InputState &in) {
  display.clearDisplay();
  header((page == 0) ? "AHT" : (page == 1) ? "ACC" : "GYR", in);

  // Content starts at y=12, leaving room for 2 lines on a 32px display
  display.setCursor(0, 12);

  if (page == 0) {
    if (r.aht_ok) {
      display.print("T:");
      display.print(r.tempC, 1);
      display.print("C H:");
      display.print(r.humidity, 0);
      display.println("%");
    } else {
      display.println("AHT FAIL");
    }
  } else if (page == 1) {
    if (r.imu_ok) {
      display.print("X:"); display.print(r.ax, 1);
      display.print(" Y:"); display.println(r.ay, 1);
      display.print("Z:"); display.println(r.az, 1);
    } else {
      display.println("IMU FAIL");
    }
  } else {
    if (r.imu_ok) {
      display.print("X:"); display.print(r.gx, 1);
      display.print(" Y:"); display.println(r.gy, 1);
      display.print("Z:"); display.println(r.gz, 1);
    } else {
      display.println("IMU FAIL");
    }
  }

  display.display();
}

