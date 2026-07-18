#pragma once
#include <AS5600.h>
#include "CumulativeAngleTracker.h"

// スライド位置検出。AS5600(磁気ロータリーエンコーダ, I2C)を読み、
// CumulativeAngleTracker で複数回転を跨いだ累積角度[deg]を保持する。
class SlideSensor {
public:
  // I2C + AS5600 を初期化。センサが応答すれば true。
  bool begin();

  // 生角度を読み取り累積角度を更新。読み取り成功で true。
  bool update();

  float rawAngleDeg() const { return lastRaw_; }          // 直近の生角度 [0,360)
  float cumulativeAngleDeg() const { return tracker_.cumulative(); }  // 累積角度

  void zero() { tracker_.zero(); }  // 原点補正(累積を0に)
  bool connected();                 // I2C 応答確認

private:
  AS5600 as5600_;
  CumulativeAngleTracker tracker_;
  float lastRaw_ = 0.0f;
};
