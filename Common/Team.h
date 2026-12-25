#pragma once
#include "Unit.h"
#include "UnitData.h"

constexpr int MAX_UNIT = 50;	// 1チームが同時に出せるユニットの最大数（仮）

// ====================================================================
// 拠点
// ====================================================================
struct Tower
{
	float x = 0.0f;			// ワールド座標（メートル）。拠点の中心
	float halfWidth = 2.0f;	// 拠点の幅の半分（メートル）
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
	friend class Unit;

	Unit  units[MAX_UNIT];	// ユニットの枠。active が false の枠は空き
	Tower tower;			// 自分の拠点
	int   dir = 1;			// 歩く向き（+1：右へ、-1：左へ）

public:
	// 拠点の位置と、歩く向きを決める。全ての枠を空きにする
	void Init(float towerX, int direction);

	// 空いている枠に、ユニットを1体出撃させる
	// 戻り値：出撃できたら true、枠が満員なら false
	bool Spawn(const UnitData& data);

	// 1tick 分、自分のユニットを動かす
	// enemy：相手のチーム（どこまで進めばいいかを知るために使う）
	void Update(const Team& enemy);

	// 自分の拠点の「相手を向いている側の端」のワールド座標
	float GetTowerFrontX() const;

	// ---- 描画などで読むための関数（const なので中身は書き換えられない） ----
	int          GetDir() const { return dir; }
	const Tower& GetTower() const { return tower; }
	const Unit& GetUnit(int index) const { return units[index]; }
};