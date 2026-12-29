#pragma once
#include "Stage.h"

// ====================================================================
// 戦闘画面の描画（View）
//
// ・Stage の状態を読んで描くだけ。Stage は const の参照で受け取るので、書き換えられない
// ・カメラ（ワールドの原点が画面のどこに来るか）は「見え方」の話なので、ここで持つ
// ・DxLib を使う
// ====================================================================
class StageView
{
	float worldOriginScreenX = 100.0f;	// ワールドの原点（x = 0）が画面のどこに来るか（ピクセル）

public:
	// 戦闘画面をすべて描く
	void Draw(const Stage& stage) const;

private:
	void DrawGround() const;										// 地面
	void DrawTeam(const Team& team, TeamId teamId) const;			// 1チーム分（拠点とユニット）
	void DrawUnit(const Unit& unit, int dir, unsigned int color) const;	// ユニット1体
	void DrawSouls(const SoulWallet& wallet) const;					// 魂
	void DrawSlots(const Stage& stage) const;						// 出撃枠
	void DrawResult(BattleResult result) const;						// 勝敗
};