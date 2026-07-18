#include <Arduino.h>
#include <Mouse.h>
#include "ComponentTests.h"
#include "SlideSensor.h"
#include "DigitalButton.h"
#include "MouseOutput.h"
#include "Config.h"

namespace {

// テスト対象のハードインスタンス(本番の TromboneController とは独立)
SlideSensor   slide;
DigitalButton limit(config::PIN_LIMIT_SWITCH, config::DEBOUNCE_MS);
DigitalButton breath(config::PIN_BREATH_SWITCH, config::DEBOUNCE_MS);
MouseOutput   mouse;

char mode = 'h';         // 現在のテストモード
uint32_t lastPrint = 0;  // 定期表示のタイマ

void printHelp() {
  Serial.println();
  Serial.println(F("===== tronborn コンポーネントテスト ====="));
  Serial.println(F("  s : スライドセンサ(AS5600) 角度を表示"));
  Serial.println(F("  l : リミットスイッチ 状態/エッジを表示"));
  Serial.println(F("  b : ブレススイッチ   状態/エッジを表示"));
  Serial.println(F("  d : 全センサ ダッシュボード表示"));
  Serial.println(F("  z : スライド累積角度をゼロ(原点補正の確認)"));
  Serial.println(F("  m : マウス移動テスト  (カーソルが動きます!)"));
  Serial.println(F("  c : マウス左クリックテスト"));
  Serial.println(F("  h : このヘルプを再表示"));
  Serial.println(F("========================================="));
}

// --- 各コンポーネントの単発テスト ---

void testSlideSensor() {
  Serial.print(F("[slide] raw="));
  Serial.print(slide.rawAngleDeg(), 1);
  Serial.print(F(" deg   cumulative="));
  Serial.print(slide.cumulativeAngleDeg(), 1);
  Serial.print(F(" deg   connected="));
  Serial.println(slide.connected() ? F("yes") : F("NO"));
}

void testDashboard() {
  Serial.print(F("[dash] slideCum="));
  Serial.print(slide.cumulativeAngleDeg(), 1);
  Serial.print(F(" deg | limit="));
  Serial.print(limit.isDown() ? F("DOWN") : F("up  "));
  Serial.print(F(" | breath="));
  Serial.println(breath.isDown() ? F("DOWN") : F("up  "));
}

void testMouseMove() {
  Serial.println(F("[mouse] 四角形にカーソルを動かします..."));
  const int8_t path[4][2] = {{0, -40}, {40, 0}, {0, 40}, {-40, 0}};
  for (auto& p : path) {
    Mouse.move(p[0], p[1], 0);
    delay(250);
  }
  Serial.println(F("[mouse] 完了"));
}

void testMouseClick() {
  Serial.println(F("[mouse] 左クリックを1回送信します"));
  mouse.press();
  delay(120);
  mouse.release();
  Serial.println(F("[mouse] 完了"));
}

}  // namespace

void component_tests::begin() {
  Serial.begin(config::SERIAL_BAUD);
  uint32_t t0 = millis();
  while (!Serial && (millis() - t0) < 3000) { /* USB CDC 接続待ち(最大3秒) */ }

  bool ok = slide.begin();
  limit.begin();
  breath.begin();
  mouse.begin();

  Serial.println();
  Serial.print(F("[init] AS5600: "));
  Serial.println(ok ? F("OK") : F("NOT FOUND -- I2C配線/磁石を確認"));
  printHelp();
}

void component_tests::loop() {
  // --- モード切替 & 単発コマンド ---
  if (Serial.available()) {
    char c = Serial.read();
    if (c != '\n' && c != '\r') {
      switch (c) {
        case 'h':
          mode = 'h';
          printHelp();
          break;
        case 'z':
          slide.zero();
          Serial.println(F("[slide] 累積角度をゼロにしました"));
          mode = 'd';
          break;
        case 'm':
          testMouseMove();
          mode = 'h';
          break;
        case 'c':
          testMouseClick();
          mode = 'h';
          break;
        default:
          mode = c;
          Serial.print(F("[mode] "));
          Serial.println(mode);
          break;
      }
    }
  }

  // --- 常時センサ更新 ---
  slide.update();
  limit.update();
  breath.update();

  // --- エッジは取りこぼし防止のため即時表示 ---
  if (mode == 'l') {
    if (limit.pressed())  Serial.println(F("[limit]  >>> PRESSED"));
    if (limit.released()) Serial.println(F("[limit]      released"));
  }
  if (mode == 'b') {
    if (breath.pressed())  Serial.println(F("[breath] >>> PRESSED"));
    if (breath.released()) Serial.println(F("[breath]     released"));
  }

  // --- 定期表示 (約10Hz) ---
  if (millis() - lastPrint >= 100) {
    lastPrint = millis();
    if (mode == 's') testSlideSensor();
    else if (mode == 'd') testDashboard();
  }
}
