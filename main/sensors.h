#pragma once
#include <Arduino.h>

struct SensorReadings {
  bool aht_ok = false;
  float tempC = NAN;
  float humidity = NAN;

  bool imu_ok = false;
  float ax = NAN, ay = NAN, az = NAN;
  float gx = NAN, gy = NAN, gz = NAN;
};

bool sensors_begin();
void sensors_update(SensorReadings &out);
void sensors_reset(); // we’ll implement this lightly