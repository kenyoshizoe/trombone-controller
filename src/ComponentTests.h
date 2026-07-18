#pragma once

// ハードウェア立ち上げ(bring-up)用のコンポーネントテスト。
// シリアルモニタからキー入力で各ハードを個別に確認できる。
// platformio.ini の -D RUN_COMPONENT_TESTS で有効化される。
namespace component_tests {
void begin();  // setup() から呼ぶ: シリアル・各ハード初期化 + メニュー表示
void loop();   // loop() から呼ぶ: 入力に応じてテストを実行
}  // namespace component_tests
