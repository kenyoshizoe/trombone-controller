#include <Arduino.h>
#include "Config.h"

#ifdef RUN_COMPONENT_TESTS
// ===== ハードウェア立ち上げモード =====
// platformio.ini の -D RUN_COMPONENT_TESTS が有効なとき。
// シリアルモニタから各ハードを個別に確認できる。
#include "ComponentTests.h"

void setup() {
  component_tests::begin();
}

void loop() {
  component_tests::loop();
}

#else
// ===== 通常動作モード(本番ファーム) =====
#include "TromboneController.h"

TromboneController controller;

void setup() {
  Serial.begin(config::SERIAL_BAUD);
  bool ok = controller.begin();
  Serial.println(ok ? F("[boot] controller ready")
                    : F("[boot] AS5600 not found -- check I2C"));
}

void loop() {
  controller.update();
}

#endif
