#pragma once

// ====================================================================
// ワールド座標（メートル） → スクリーン座標（ピクセル）の変換
//
// ・Battle はメートルでしか考えない。ピクセルに直すのは描画側の仕事
// ・変換をこのファイルにまとめておけば、倍率やスクロールを変えるときに
//   ここだけ直せば済む
// ====================================================================

constexpr float PIXELS_PER_METER = 14.0f;	// 1m を何ピクセルで描くか（仮）
constexpr float GROUND_Y = 700.0f;			// 地面の高さ（スクリーン座標の y）

// ワールド座標の x を、スクリーン座標の x に変換する
// worldOriginScreenX：ワールドの原点（x = 0）が画面のどこに来るか（ピクセル）
//                     右にスクロールすると、この値はマイナスになっていく
inline float WorldToScreenX(float worldX, float worldOriginScreenX)
{
	return worldOriginScreenX + worldX * PIXELS_PER_METER;
}

// メートル単位の長さを、ピクセル単位の長さに変換する（幅や射程を描くときに使う）
inline float MeterToPixel(float meter)
{
	return meter * PIXELS_PER_METER;
}