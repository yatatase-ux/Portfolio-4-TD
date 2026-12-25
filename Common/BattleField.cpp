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
	// ---- 1段階目：攻撃を決める（誰の HP もまだ減らさない） ----
	DamageList damageToEnemy;	// プレイヤー側から CPU 側へのダメージ
	DamageList damageToPlayer;	// CPU 側からプレイヤー側へのダメージ
	teams[TEAM_PLAYER].DecideAttacks(teams[TEAM_ENEMY], damageToEnemy);
	teams[TEAM_ENEMY].DecideAttacks(teams[TEAM_PLAYER], damageToPlayer);

	// ---- 2段階目：ダメージをまとめて反映する（HP が 0 以下のユニットはここで倒れる） ----
	teams[TEAM_ENEMY].ApplyDamage(damageToEnemy);
	teams[TEAM_PLAYER].ApplyDamage(damageToPlayer);

	// ---- 3段階目：生き残ったユニットが動く ----
	teams[TEAM_PLAYER].Move(teams[TEAM_ENEMY]);
	teams[TEAM_ENEMY].Move(teams[TEAM_PLAYER]);
}

bool BattleField::Spawn(TeamId team, const UnitData& data)
{
	return teams[team].Spawn(data);
}