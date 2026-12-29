#pragma once
#include "BattleField.h"
#include "SoulWallet.h"
#include "UnitData.h"
#include "DeploySlot.h"

constexpr int DEPLOY_SLOT_NUM = 6;	// 出撃枠の数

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
	DeploySlot slots[DEPLOY_SLOT_NUM];	// プレイヤーの出撃枠

public:
	Stage();

	// 1tick 進める
	void Update();

	// 仮：指定したチームに、魂を使わずに出撃させる（動作確認用）
	// ステップ4で、CPU の出撃の仕組みに置き換える
	bool Spawn(TeamId team, const UnitData& data);

	// 出撃枠にキャラを編成する（今は動作確認用に Scene から呼ぶ。Phase 2 で編成画面から決める）
	void SetSlot(int index, const UnitData& data);

	// その枠から出撃できるか（待ち時間が終わっていて、魂が足りるか）
	bool CanDeploy(int index) const;

	// プレイヤーが、指定した枠から出撃させる
	// 戻り値：出撃できたら true（魂を使い、待ち時間が始まる）。できなければ false（何も変わらない）
	bool Deploy(int index);

	const DeploySlot& GetSlot(int index) const { return slots[index]; }

	// ---- 描画などで読むための関数 ----
	const BattleField& GetField() const { return field; }
	const SoulWallet& GetWallet() const { return wallet; }
	// 戦闘の結果（決着していなければ RESULT_NONE）
	BattleResult GetResult() const { return field.GetResult(); }
};