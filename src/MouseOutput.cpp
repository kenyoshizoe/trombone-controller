#include <Arduino.h>
#include <Mouse.h>
#include <math.h>
#include "MouseOutput.h"
#include "Config.h"

void MouseOutput::begin() {
  Mouse.begin();
  lastSentY_ = 0.0f;
  pressed_ = false;
}

void MouseOutput::moveToAngle(float cumulativeAngleDeg) {
  float targetY = cumulativeAngleDeg * config::SCALE_FACTOR;
  int dy = (int)lroundf(targetY - lastSentY_);
  if (dy == 0) return;  // 1px 未満の変化は送らない(端数は次回に持ち越し)

  emitRelative(dy);
  lastSentY_ += dy;
}

void MouseOutput::emitRelative(int dy) {
  // HID の相対移動は 1レポートあたり signed char(±127)。
  // 大きな補正ジャンプはこの範囲に分割して複数回送る。
  while (dy != 0) {
    int step = dy;
    if (step > 127) step = 127;
    else if (step < -127) step = -127;
    Mouse.move(0, step, 0);
    dy -= step;
  }
}

void MouseOutput::press() {
  if (!pressed_) {
    Mouse.press(MOUSE_LEFT);
    pressed_ = true;
  }
}

void MouseOutput::release() {
  if (pressed_) {
    Mouse.release(MOUSE_LEFT);
    pressed_ = false;
  }
}
