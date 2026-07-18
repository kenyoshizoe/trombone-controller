#pragma once
#include <stdint.h>

// プロジェクト全体の設定値(ピン配置・定数)を一元管理。
// 実機に合わせてここだけ書き換えれば良いようにしている。
namespace config {

// --- I2C (AS5600 磁気ロータリーエンコーダ) ---
// Pico の I2C0 デフォルトピン
constexpr uint8_t PIN_SDA = 4;   // GP4
constexpr uint8_t PIN_SCL = 5;   // GP5

// --- スイッチ (いずれも INPUT_PULLUP 配線 = 押下時 LOW) ---
constexpr uint8_t PIN_LIMIT_SWITCH  = 16;  // 原点(1stポジション)リミットスイッチ
constexpr uint8_t PIN_BREATH_SWITCH = 17;  // ブレス/クリック用マイクロスイッチ

// --- デバウンス時間 [ms] ---
constexpr uint32_t DEBOUNCE_MS = 15;

// --- 位置 → マウス変換 ---
// 累積角度[deg] × SCALE_FACTOR = 目標マウスY[px相当]。要実機チューニング。
constexpr float SCALE_FACTOR = 1.5f;

// 原点補正でカーソルを飛ばす際に誤クリックを抑制する時間 [ms]
constexpr uint32_t HOMING_BLANK_MS = 120;

// --- シリアル ---
constexpr uint32_t SERIAL_BAUD = 115200;

}  // namespace config
