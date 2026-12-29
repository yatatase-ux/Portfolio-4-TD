#pragma once
#include "DxLib.h"
#include "IntXY.h"

enum MouseType
{
	LEFT,
	RIGHT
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
	IntXY pos;					// マウスの位置（画面の座標）
	bool  leftDown = false;		// 今のフレームで、左ボタンが押されているか
	bool  leftDownPrev = false;	// 前のフレームで、左ボタンが押されていたか

public:
	// 1フレームに1回、一番最初に呼ぶ
	void Update()
	{
		leftDownPrev = leftDown;
		leftDown = (GetMouseInput() & MOUSE_INPUT_LEFT) != 0;	// 押されているボタンがビットで返ってくるので、左ボタンのビットだけを見る
		GetMousePoint(&pos.x, &pos.y);
	}

	// 左ボタンを押した瞬間か（押しっぱなしの間は、押した最初のフレームだけ true）
	bool IsLeftPushed() const { return leftDown && !leftDownPrev; }

	// マウスの位置（画面の座標）
	IntXY GetPos() const { return pos; }
};