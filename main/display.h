#pragma once
#include <Arduino.h>
#include "sensors.h"
#include "inputs.h"

void display_begin();
void display_render(uint8_t page, const SensorReadings &r, const InputState &in);
