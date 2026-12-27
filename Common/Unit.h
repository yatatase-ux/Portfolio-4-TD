#pragma once
#include "UnitData.h"

// ====================================================================
// 戦場にいる1体
//
// ・Team が持つ配列の1枠。IsActive() が false の枠は「空き」
// ・変数は private にして、外から直接は書き換えられないようにする
// ・1体分の処理（出撃時の初期化、1tick の移動）は Unit 自身が持つ
// ・あらかじめ決まった数の枠を用意して使い回す（オブジェクトプール）ので、
//   new / delete はしない
// ====================================================================
class Unit
{
	bool  active = false;		// この枠が使われているか
	float x = 0.0f;				// ワールド座標（メートル）。キャラの中心
	float speedPerTick = 0.0f;	// 1tick に進む距離（メートル）。出撃時に「秒あたり」から変換済み
	float range = 0.0f;			// 射程（メートル）
	float halfWidth = 0.5f;		// 体の幅の半分（メートル）。1-A では全員同じ値で固定

	int   hp = 0;					// 今の HP
	int   maxHp = 0;				// 最大 HP
	int   attack = 0;				// 攻撃力
	int   attackIntervalTicks = 0;	// 攻撃間隔（tick）。出撃時に秒から変換済み
	int   attackCooldown = 0;		// 次に攻撃できるまで、あと何 tick か（1-B ステップ3で使う）

	float homeX = 0.0f;			// 出撃した位置（＝自分の拠点の前の端）。ノックバックでこれより後ろには下がらない
	bool  knockbackDone = false;	// もうノックバックしたか（1体につき1回だけ）
	int   knockbackTicks = 0;		// ノックバックの残り tick。0 より大きい間はノックバック中

public:
	// 出撃させる。設計図（data）の値をコピーして、startX の位置に置く
	void Init(const UnitData& data, float startX);

	// 攻撃の待ち時間を1tick 進め、攻撃できるかを判定する
	// targetFrontX   : 目標の「こちらを向いている側の端」のワールド座標
	// targetHittable : 目標が単体攻撃を受けられる状態か（ノックバック中の相手なら false）
	// dir            : 歩く向き（+1：右へ、-1：左へ）
	// 戻り値          : この tick に攻撃するなら true（与えるダメージは GetAttack() で読む）
	bool TryAttack(float targetFrontX, bool targetHittable, int dir);

	// ダメージを受ける。HP が 0 以下になったら倒れる（枠が空きに戻る）
	void TakeDamage(int damage);

	// 1tick 分動く
	// targetFrontX：目指す相手の前の端のワールド座標
	// dir         ：歩く向き（+1：右へ、-1：左へ）
	void Move(float targetFrontX, int dir);

	// 枠を空きに戻す（1-B で倒されたときに使う）
	void Deactivate() { active = false; }

	// ---- 読み取り用（const なので中身は書き換えない） ----
	bool  IsActive() const { return active; }
	float GetX() const { return x; }
	float GetRange() const { return range; }
	float GetHalfWidth() const { return halfWidth; }
	int   GetHp() const { return hp; }
	int   GetMaxHp() const { return maxHp; }
	int   GetAttack() const { return attack; }
	// 「相手を向いている側の端」のワールド座標
	// dir：このユニットが歩く向き（+1：右へ、-1：左へ）
	float GetFrontX(int dir) const { return x + halfWidth * dir; }
	// ノックバック中か（ノックバック中は、単体攻撃の対象にならない）
	bool  IsKnockedBack() const { return knockbackTicks > 0; }
};