#pragma once

// 前方宣言：ここでは「そういう名前のクラスがある」ことだけ伝える
class KeyAction;
class MouseAction;
class StageView;
class Stage;

// ====================================================================
// 戦闘中のプレイヤーの操作（Controller）
//
// ・キー入力を、Stage への命令（出撃など）に変える
// ・「どのキーで何をするか」を知っているのは、ここだけ
// ====================================================================
class StageController
{
public:

	// 1フレーム分の入力を読んで、Stage に命令する
	// view：クリックした場所に何があるかを聞くために使う（読むだけ）
	void Input(KeyAction& key, const MouseAction& mouse, const StageView& view, Stage& stage);
};