#pragma once
#include "Team.h"
#include "UnitData.h"

// チームの番号
// 配列の添え字として使うので、0 と 1 にしておく
enum TeamId
{
	TEAM_PLAYER = 0,	// プレイヤー側（左の拠点から右へ歩く）
	TEAM_ENEMY = 1,		// CPU 側（右の拠点から左へ歩く）

	TEAM_NUM			// チームの数（配列の大きさに使う）
};

constexpr float STAGE_LENGTH = 100.0f;	// ステージの長さ（メートル）。両拠点の中心の間の距離（仮）
constexpr int TOWER_HP = 1000;	// 拠点の HP（仮）

// ====================================================================
// 戦場全体
//
// ・2つのチームを持ち、1tick ずつ戦闘を進める
// ・Scene から見た、戦闘の窓口になる
// ・描画・入力・時間計測は一切知らない（DxLib を使わない）
// ====================================================================
class BattleField
{
	Team teams[TEAM_NUM];

public:
	BattleField();

	// 戦闘を 1tick 進める
	void Update();

	// 指定したチームに、ユニットを1体出撃させる
	// 戻り値：出撃できたら true、枠が満員なら false
	bool Spawn(TeamId team, const UnitData& data);

	// 描画などで読むための関数（const なので中身は書き換えられない）
	const Team& GetTeam(TeamId team) const { return teams[team]; }
};