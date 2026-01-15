#include <Arduino.h>
#include "config.h"
#include "inputs.h"

static const uint16_t DEBOUNCE_MS = 25;
static const uint16_t LONGPRESS_MS = 700;

static bool lastStable = false;
static bool lastRead = false;
static uint32_t lastChangeMs = 0;

static uint32_t pressStartMs = 0;
static bool longPressFired = false;

void inputs_begin() {
  pinMode(PIN_BTN, INPUT_PULLUP);
  // Pot pin doesn’t need pinMode on AVR, but it’s fine either way
}

void inputs_update(InputState &s) {
  s.btnPressed = false;
  s.btnReleased = false;
  s.btnLongPress = false;

  // Pot
  s.potRaw = analogRead(PIN_POT);

  // Map pot to 3 pages (0..2)
  // 0..340 => 0, 341..681 => 1, 682..1023 => 2
  if (s.potRaw < 341) s.potPage = 0;
  else if (s.potRaw < 682) s.potPage = 1;
  else s.potPage = 2;

  // Button (active-low)
  bool readingDown = (digitalRead(PIN_BTN) == LOW);

  // Debounce
  uint32_t now = millis();
  if (readingDown != lastRead) {
    lastRead = readingDown;
    lastChangeMs = now;
  }

  if ((now - lastChangeMs) >= DEBOUNCE_MS && lastStable != lastRead) {
    lastStable = lastRead;
    s.btnDown = lastStable;

    if (s.btnDown) {
      s.btnPressed = true;
      pressStartMs = now;
      longPressFired = false;
    } else {
      s.btnReleased = true;
      longPressFired = false;
    }
  } else {
    s.btnDown = lastStable;
  }

  // Long press event (fires once per hold)
  if (s.btnDown && !longPressFired && (now - pressStartMs) >= LONGPRESS_MS) {
    longPressFired = true;
    s.btnLongPress = true;
  }
}
