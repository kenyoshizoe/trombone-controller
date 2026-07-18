#pragma once

// AS5600 の絶対角度(0〜360°)を入力に、360°ラップを跨いだ「累積角度[deg]」を追跡する。
// スライドはピニオンが複数回転するため、単純な絶対角度では位置を表せない。
//
// Arduino 非依存の純粋ロジック → PC 上での単体テストが可能。
class CumulativeAngleTracker {
public:
  // 最初の生角度を基準として登録する(累積値は変更しない)。
  void begin(float rawAngleDeg) {
    prevRaw_ = rawAngleDeg;
    initialized_ = true;
  }

  // 生角度[deg]を渡すと、ラップ検出して累積角度を更新し、その値を返す。
  float update(float rawAngleDeg) {
    if (!initialized_) {
      begin(rawAngleDeg);
      return cumulative_;
    }
    float delta = rawAngleDeg - prevRaw_;
    // 1フレームで ±180°を超える変化は、実際は逆方向の 360°ラップとみなす。
    if (delta > 180.0f) delta -= 360.0f;
    else if (delta < -180.0f) delta += 360.0f;

    cumulative_ += delta;
    prevRaw_ = rawAngleDeg;
    return cumulative_;
  }

  float cumulative() const { return cumulative_; }

  // 原点補正: 現在位置を累積 0 にする(生角度の基準は維持)。
  void zero() { cumulative_ = 0.0f; }

private:
  float prevRaw_ = 0.0f;
  float cumulative_ = 0.0f;
  bool initialized_ = false;
};
