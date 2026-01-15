#include "config.h"
#include "sensors.h"
#include "inputs.h"
#include "display.h"

static SensorReadings R;
static InputState IN;

static uint8_t page = 0;
static uint32_t lastSensorMs = 0;
static uint32_t lastUiMs = 0;

void setup() {
  Serial.begin(115200);
  delay(200);

  inputs_begin();

  // Important: Wire.begin is done in sensors_begin (and OLED uses Wire too),
  // so call sensors_begin before display_begin OR vice versa, but only one should do Wire.begin.
  // Our sensors_begin does Wire.begin; OLED constructor uses Wire object.
  sensors_begin();
  display_begin();

  page = 0;
}

void loop() {
  uint32_t now = millis();

  // Inputs at full loop speed
  inputs_update(IN);

  // Page control:
  // - Pot picks a page
  // - Button press cycles (overrides pot selection by stepping)
  // Simple rule: if button pressed, cycle; else follow pot.
  if (IN.btnPressed) {
    page = (page + 1) % 3;
  } else {
    page = IN.potPage;
  }

  if (IN.btnLongPress) {
    sensors_reset();
  }

  // Sensors (rate-limited)
  if (now - lastSensorMs >= SENSOR_PERIOD_MS) {
    lastSensorMs = now;
    sensors_update(R);
  }

  // UI render (rate-limited)
  if (now - lastUiMs >= (1000 / UI_HZ)) {
    lastUiMs = now;
    display_render(page, R, IN);
  }
}
