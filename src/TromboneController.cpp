#include <Arduino.h>
#include "TromboneController.h"
#include "Config.h"

TromboneController::TromboneController()
    : limit_(config::PIN_LIMIT_SWITCH, config::DEBOUNCE_MS),
      breath_(config::PIN_BREATH_SWITCH, config::DEBOUNCE_MS) {}

bool TromboneController::begin() {
  bool ok = slide_.begin();
  limit_.begin();
  breath_.begin();
  mouse_.begin();
  return ok;
}

void TromboneController::update() {
  slide_.update();
  limit_.update();
  breath_.update();

  // --- 原点補正 ---
  // リミットスイッチ(1stポジション)が押された瞬間に累積角度をゼロ化。
  // これにより、次の moveToAngle が「既知の原点へ戻す補正ジャンプ」を送る。
  if (limit_.pressed()) {
    slide_.zero();
    homingBlankUntil_ = millis() + config::HOMING_BLANK_MS;
  }

  // --- スライド位置 → マウスY ---
  mouse_.moveToAngle(slide_.cumulativeAngleDeg());

  // --- ブレス → クリック ---
  // 補正ジャンプ中は不自然な音程スイープ中の発音を避けるためクリックを抑制。
  bool blanking = (int32_t)(millis() - homingBlankUntil_) < 0;
  if (blanking || !breath_.isDown()) {
    mouse_.release();
  } else {
    mouse_.press();
  }
}
