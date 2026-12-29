#pragma once
#include "DxLib.h"
#include "IntXY.h"

// マウスのボタン（配列の添え字として使う）
enum MouseButton
{
	MOUSE_LEFT,
	MOUSE_RIGHT,

	MOUSE_BUTTON_MAX	// ボタンの数（配列の大きさに使う）
};

// ====================================================================
// マウス入力
//
// ・毎フレームの最初に Update を1回だけ呼ぶ。そのフレームの間は、何回読んでも同じ結果になる
//   （KeyAction の Push は「呼んだとき」に状態を更新するので、毎フレーム呼ばないとずれる。
//     こちらは更新する場所を1か所に決めて、その問題が起きないようにしている）
// ====================================================================
class MouseAction
{
	// ボタンごとの、DxLib のビット（MouseButton と同じ順番に並べる）
	int buttonBits[MOUSE_BUTTON_MAX] = { MOUSE_INPUT_LEFT, MOUSE_INPUT_RIGHT };

	IntXY pos;									// マウスの位置（画面の座標）
	bool  down[MOUSE_BUTTON_MAX] = {};			// 今のフレームで押されているか
	bool  downPrev[MOUSE_BUTTON_MAX] = {};		// 前のフレームで押されていたか

public:
	// 1フレームに1回、一番最初に呼ぶ
	void Update()
	{
		// GetMouseInput は1回だけ呼んで、その結果をすべてのボタンの判定に使う
		const int input = GetMouseInput();
		for (int i = 0; i < MOUSE_BUTTON_MAX; ++i)
		{
			downPrev[i] = down[i];
			down[i] = (input & buttonBits[i]) != 0;
		}
		GetMousePoint(&pos.x, &pos.y);
	}

	// 押されているか（長押し）
	bool Check(MouseButton button) const { return down[button]; }

	// 押した瞬間か（短押し）
	bool Push(MouseButton button) const { return down[button] && !downPrev[button]; }

	IntXY GetPos() const { return pos; }
};