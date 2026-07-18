#include <Arduino.h>
#include <Wire.h>
#include "SlideSensor.h"
#include "Config.h"

bool SlideSensor::begin() {
  // earlephilhower core: Wire.begin() の前にピンを指定する
  Wire.setSDA(config::PIN_SDA);
  Wire.setSCL(config::PIN_SCL);
  Wire.begin();

  as5600_.begin();  // I2C は上で初期化済み
  as5600_.setDirection(AS5600_CLOCK_WISE);

  bool ok = as5600_.isConnected();
  if (ok) {
    lastRaw_ = as5600_.rawAngle() * AS5600_RAW_TO_DEGREES;
    tracker_.begin(lastRaw_);
  }
  return ok;
}

bool SlideSensor::update() {
  if (!as5600_.isConnected()) return false;
  lastRaw_ = as5600_.rawAngle() * AS5600_RAW_TO_DEGREES;
  tracker_.update(lastRaw_);
  return true;
}

bool SlideSensor::connected() {
  return as5600_.isConnected();
}
