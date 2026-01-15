#include <Arduino.h>
#include <Wire.h>
#include "sensors.h"
#include "FastIMU.h"

// ---------- I2C addresses ----------
static const uint8_t AHT_ADDR = 0x38;
static const uint8_t IMU_ADDRESS = 0x69;

// ---------- IMU globals ----------
static BMI160 IMU;
static calData calib = {0};
static AccelData accelData;
static GyroData  gyroData;

// ---------- internal helpers ----------
static bool aht_read_raw(float &tempC, float &humidity) {
  // Trigger measurement
  Wire.beginTransmission(AHT_ADDR);
  Wire.write(0xAC);
  Wire.write(0x33);
  Wire.write(0x00);
  if (Wire.endTransmission() != 0) return false;

  delay(90);

  // Read 6 bytes
  Wire.requestFrom((uint8_t)AHT_ADDR, (uint8_t)6);
  if (Wire.available() < 6) return false;

  uint8_t b0 = Wire.read(); (void)b0; // status byte
  uint8_t b1 = Wire.read();
  uint8_t b2 = Wire.read();
  uint8_t b3 = Wire.read();
  uint8_t b4 = Wire.read();
  uint8_t b5 = Wire.read();

  uint32_t rawHum = ((uint32_t)b1 << 12) | ((uint32_t)b2 << 4) | ((b3 >> 4) & 0x0F);
  uint32_t rawTmp = (((uint32_t)b3 & 0x0F) << 16) | ((uint32_t)b4 << 8) | b5;

  humidity = (rawHum * 100.0f) / 1048576.0f;
  tempC    = (rawTmp * 200.0f) / 1048576.0f - 50.0f;
  return true;
}

static bool imu_begin() {
  int err = IMU.init(calib, IMU_ADDRESS);
  return (err == 0);
}

static bool imu_read(float &ax, float &ay, float &az, float &gx, float &gy, float &gz) {
  IMU.update();
  IMU.getAccel(&accelData);
  IMU.getGyro(&gyroData);

  ax = accelData.accelX;
  ay = accelData.accelY;
  az = accelData.accelZ;

  gx = gyroData.gyroX;
  gy = gyroData.gyroY;
  gz = gyroData.gyroZ;

  return true;
}

// ---------- public API ----------
bool sensors_begin() {
  // I2C should be initialized ONCE.
  Wire.begin();
  Wire.setClock(100000);

  // If you want: probe devices here (optional)

  // Init IMU (AHT raw doesn't need a begin)
  bool imu_ok = imu_begin();

  return imu_ok; // you can return true even if imu fails; your call
}

void sensors_update(SensorReadings &out) {
  // AHT
  out.aht_ok = aht_read_raw(out.tempC, out.humidity);

  // IMU
  out.imu_ok = imu_read(out.ax, out.ay, out.az, out.gx, out.gy, out.gz);
}

void sensors_reset(){
  sensors_begin();
}
