#pragma once
#include "BattleField.h"
#include "SoulWallet.h"
#include "UnitData.h"

// ====================================================================
// 1ステージ分の戦闘（ゲーム専用）
//
// ・戦場（BattleField）と、プレイヤーの魂の財布を持つ
// ・1-E で、出撃枠・再出撃の待ち時間・CPU の出撃もここに足していく
// ・1tick の処理の順番（魂 → 戦闘）はここで決める。Scene は Update を呼ぶだけでいい
// ・DxLib は使わない
// ====================================================================
class Stage
{
	BattleField field;	// 戦場（両チームのユニットと拠点、勝敗）
	SoulWallet  wallet;	// プレイヤーの魂の財布（CPU 側は魂を使わずに出撃するので持たない）

public:
	Stage();

	// 1tick 進める
	void Update();

	// 仮：指定したチームに、魂を使わずに出撃させる（動作確認用）
	// ステップ2で「枠を選んで、魂を使って出撃」に置き換える
	bool Spawn(TeamId team, const UnitData& data);

	// ---- 描画などで読むための関数 ----
	const BattleField& GetField() const { return field; }
	const SoulWallet& GetWallet() const { return wallet; }
};