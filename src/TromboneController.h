#pragma once
#include <stdint.h>
#include "SlideSensor.h"
#include "DigitalButton.h"
#include "MouseOutput.h"

// コントローラー全体の統括。各ハードを束ね、
//   スライド位置 → マウスY
//   ブレススイッチ → マウス左クリック
//   リミットスイッチ → 原点補正
// を毎ループ処理する。
class TromboneController {
public:
  TromboneController();

  bool begin();   // 全ハード初期化。AS5600 応答で true。
  void update();  // メインループから毎回呼ぶ

private:
  SlideSensor slide_;
  DigitalButton limit_;
  DigitalButton breath_;
  MouseOutput mouse_;

  uint32_t homingBlankUntil_ = 0;  // 補正ジャンプ中のクリック抑制期限[ms]
};
