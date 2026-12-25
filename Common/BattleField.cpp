#include "BattleField.h"

BattleField::BattleField()
{
	// プレイヤー側：左端（x = 0）に拠点を置き、右へ歩く
	teams[TEAM_PLAYER].Init(0.0f, TOWER_HP, +1);

	// CPU 側：右端（x = ステージの長さ）に拠点を置き、左へ歩く
	teams[TEAM_ENEMY].Init(STAGE_LENGTH, TOWER_HP, -1);
}

void BattleField::Update()
{
	// それぞれのチームに、相手チームを渡して動かす
	teams[TEAM_PLAYER].Update(teams[TEAM_ENEMY]);
	teams[TEAM_ENEMY].Update(teams[TEAM_PLAYER]);
}

bool BattleField::Spawn(TeamId team, const UnitData& data)
{
	return teams[team].Spawn(data);
}