#pragma once

// USB HID マウス出力。内部で「累積角度 → 目標Y」の絶対位置を追跡し、
// PC へは前回送信値との差分のみを相対移動として送る。
// 原点補正で累積角度が 0 に戻された場合は、その差分がそのまま
// 「既知の原点への補正ジャンプ」になる。
class MouseOutput {
public:
  void begin();

  // 累積角度[deg]に対応する目標Yへ、必要な相対移動(差分)を送る。
  void moveToAngle(float cumulativeAngleDeg);

  void press();    // 左ボタン押下(息を吹く)
  void release();  // 左ボタン解放
  bool isPressed() const { return pressed_; }

private:
  void emitRelative(int dy);  // Mouse.move の int8 範囲に分割送信

  float lastSentY_ = 0.0f;  // これまでに送った累積移動量(整数)
  bool pressed_ = false;
};
