#pragma once
#include <Arduino.h>

// ---- Pins ----
static const uint8_t PIN_POT = A0;
static const uint8_t PIN_BTN = 2;   // D2, uses INPUT_PULLUP

// ---- OLED ----
static const uint8_t OLED_ADDR = 0x3C;
static const uint8_t OLED_W = 128;
static const uint8_t OLED_H = 32;

// ---- Timing ----
static const uint16_t UI_HZ = 20;         // UI updates ~20Hz
static const uint16_t SENSOR_PERIOD_MS = 250; // sensor refresh
