#pragma once
#include "Unit.h"
#include "UnitData.h"
#include  "Tower.h"

constexpr int MAX_UNIT = 50;	// 1チームが同時に出せるユニットの最大数（仮）

// ====================================================================
// 目標（移動と攻撃の相手）
// ====================================================================
struct Target
{
	bool  isTower = true;	// true：相手の拠点が目標、false：相手のユニットが目標
	int   unitIndex = 0;	// 相手のユニットの枠番号（isTower が false のときだけ使う）
	float frontX = 0.0f;	// 目標の「こちらを向いている側の端」のワールド座標
	bool  hittable = true;	// 単体攻撃を当てられるか（ノックバック中の相手なら false。拠点は常に true）
};

// ====================================================================
// 1tick 分のダメージの記録
//
// 攻撃を「決める」段階で記録しておき、全員の攻撃が決まってから
// まとめて HP に反映する（処理するチームの順番で有利不利が出ないようにするため）
// ====================================================================
struct DamageList
{
	int toUnit[MAX_UNIT] = {};	// ユニットごとに受けるダメージ（添え字は枠番号）
	int toTower = 0;			// 拠点が受けるダメージ
};

// ====================================================================
// チーム1つ分（プレイヤー側、または CPU 側）
//
// ・拠点1つと、ユニットの枠（オブジェクトプール）を持つ
// ・「プレイヤーか CPU か」は知らない。知っているのは歩く向きだけ
// ・出撃の命令（Spawn）は外から受け取る
// ====================================================================
class Team
{

	Unit  units[MAX_UNIT];	// ユニットの枠。active が false の枠は空き
	Tower tower;			// 自分の拠点
	int   dir = 1;			// 歩く向き（+1：右へ、-1：左へ）

public:
	// 拠点の位置と、歩く向きを決める。全ての枠を空きにする
	void Init(float towerX, int towerHp, int direction);

	// 空いている枠に、ユニットを1体出撃させる
	// 戻り値：出撃できたら true、枠が満員なら false
	bool Spawn(const UnitData& data);

	// 【1段階目】自分のユニットの攻撃を決めて、相手へのダメージを outDamage に記録する
	// まだ誰の HP も減らさない
	void DecideAttacks(const Team& enemy, DamageList& outDamage);

	// 【2段階目】相手から受けたダメージを、自分の拠点とユニットに反映する
	void ApplyDamage(const DamageList& damage);

	// 【3段階目】自分のユニットを1tick 分動かす
	void Move(const Team& enemy);

	// 自分の拠点の「相手を向いている側の端」のワールド座標
	float GetTowerFrontX() const;

	// ---- 描画などで読むための関数（const なので中身は書き換えられない） ----
	int          GetDir() const { return dir; }
	const Tower& GetTower() const { return tower; }
	const Unit& GetUnit(int index) const { return units[index]; }

private:
	// ユニット u にとっての目標（前方で一番近い敵のユニットか、相手の拠点）を探す
	Target FindTarget(const Unit& u, const Team& enemy) const;
};