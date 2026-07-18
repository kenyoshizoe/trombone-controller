#include <Arduino.h>
#include "DigitalButton.h"

void DigitalButton::begin() {
  pinMode(pin_, INPUT_PULLUP);
  // 押下 = LOW を active(true) として正規化
  deb_.begin(digitalRead(pin_) == LOW, millis());
}

void DigitalButton::update() {
  deb_.update(digitalRead(pin_) == LOW, millis());
}
