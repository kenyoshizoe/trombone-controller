#pragma once
#include <stdint.h>
#include "Debouncer.h"

// INPUT_PULLUP 配線(押下時 LOW)のスイッチを、
// 「押下 = active(true)」に正規化してデバウンス付きで扱う汎用クラス。
// リミットスイッチ・ブレススイッチの両方に使う。
class DigitalButton {
public:
  DigitalButton(uint8_t pin, uint32_t debounceMs)
      : pin_(pin), deb_(debounceMs) {}

  void begin();
  void update();  // millis() を用いて状態更新

  bool isDown() const { return deb_.state(); }      // 押されている
  bool pressed() const { return deb_.pressed(); }    // 押された瞬間
  bool released() const { return deb_.released(); }  // 離された瞬間

private:
  uint8_t pin_;
  Debouncer deb_;
};
