#pragma once
#include <Arduino.h>

struct InputState {
  uint16_t potRaw = 0;      // 0..1023
  uint8_t  potPage = 0;     // derived 0..2
  bool     btnDown = false; // current debounced state
  bool     btnPressed = false;  // edge: went down this frame
  bool     btnReleased = false; // edge: went up this frame
  bool     btnLongPress = false; // edge: long press fired
};

void inputs_begin();
void inputs_update(InputState &s);
