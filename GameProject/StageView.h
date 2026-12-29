#pragma once
#include "Stage.h"
#include "IntXY.h"
#include "FloatXY.h"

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

	// 画面の座標にある出撃枠の番号を返す。どの枠の上でもなければ -1
	int FindSlotAt(IntXY screenPos) const;

private:

	void DrawGround() const;										// 地面
	void DrawTeam(const Team& team, TeamId teamId) const;			// 1チーム分（拠点とユニット）
	void DrawUnit(const Unit& unit, int dir, unsigned int color) const;	// ユニット1体
	void DrawSouls(const SoulWallet& wallet) const;					// 魂
	void DrawSlots(const Stage& stage) const;						// 出撃枠
	void DrawResult(BattleResult result) const;						// 勝敗

	// i 番目の出撃枠の中心（画面の座標）。描画とクリックの判定で、同じ位置を使うため
	FloatXY GetSlotCenter(int index) const;
};