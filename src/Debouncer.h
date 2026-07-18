#pragma once
#include <stdint.h>

// 時間注入式のデバウンサ。生入力(bool)と現在時刻[ms]を渡すと、
// 一定時間安定した状態のみを「確定状態」として反映する。
// 立ち上がり/立ち下がりエッジも検出する。
//
// millis() を内部で呼ばず引数で受け取るため、Arduino 非依存 → 単体テスト可能。
class Debouncer {
public:
  explicit Debouncer(uint32_t intervalMs = 15) : intervalMs_(intervalMs) {}

  void begin(bool initialState, uint32_t nowMs) {
    stable_ = last_ = initialState;
    lastChangeMs_ = nowMs;
    pressedEdge_ = releasedEdge_ = false;
  }

  // 生値と現在時刻を渡して更新。確定状態を返す。
  bool update(bool raw, uint32_t nowMs) {
    pressedEdge_ = releasedEdge_ = false;
    if (raw != last_) {
      // 生値が変化 → デバウンスタイマを再スタート
      last_ = raw;
      lastChangeMs_ = nowMs;
    } else if (raw != stable_ && (nowMs - lastChangeMs_) >= intervalMs_) {
      // 一定時間同じ値で安定 → 確定
      stable_ = raw;
      if (stable_) pressedEdge_ = true;
      else         releasedEdge_ = true;
    }
    return stable_;
  }

  bool state() const { return stable_; }        // 現在の確定状態(true=active)
  bool pressed() const { return pressedEdge_; }  // active に確定した瞬間
  bool released() const { return releasedEdge_; }// inactive に確定した瞬間

private:
  uint32_t intervalMs_;
  uint32_t lastChangeMs_ = 0;
  bool stable_ = false;
  bool last_ = false;
  bool pressedEdge_ = false;
  bool releasedEdge_ = false;
};
