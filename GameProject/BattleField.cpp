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
	// 決着がついていたら、もう何も進めない（ユニットはその場で止まる）
	if (result != RESULT_NONE) return;

	// ---- 1段階目：攻撃を決める（誰の HP もまだ減らさない） ----
	DamageList damageToEnemy;	// プレイヤー側から CPU 側へのダメージ
	DamageList damageToPlayer;	// CPU 側からプレイヤー側へのダメージ
	teams[TEAM_PLAYER].DecideAttacks(teams[TEAM_ENEMY], damageToEnemy);
	teams[TEAM_ENEMY].DecideAttacks(teams[TEAM_PLAYER], damageToPlayer);

	// ---- 2段階目：ダメージをまとめて反映する（HP が 0 以下のユニットはここで倒れる） ----
	teams[TEAM_ENEMY].ApplyDamage(damageToEnemy);
	teams[TEAM_PLAYER].ApplyDamage(damageToPlayer);

	// ---- 勝敗の判定 ----
	// 両チームのダメージを全部反映した後で判定するので、
	// 同じ tick に両方の拠点が壊れたら、どちらの勝ちでもなく引き分けになる
	const bool playerTowerDestroyed = teams[TEAM_PLAYER].GetTower().IsDestroyed();
	const bool enemyTowerDestroyed = teams[TEAM_ENEMY].GetTower().IsDestroyed();

	if (playerTowerDestroyed && enemyTowerDestroyed)
	{
		result = RESULT_DRAW;
		return;
	}
	if (enemyTowerDestroyed)
	{
		result = RESULT_PLAYER_WIN;
		return;
	}
	if (playerTowerDestroyed)
	{
		result = RESULT_ENEMY_WIN;
		return;
	}

	// ---- 3段階目：生き残ったユニットが動く ----
	teams[TEAM_PLAYER].Move(teams[TEAM_ENEMY]);
	teams[TEAM_ENEMY].Move(teams[TEAM_PLAYER]);
}

bool BattleField::Spawn(TeamId team, const UnitData& data)
{
	// 決着した後は出撃できない
	if (result != RESULT_NONE) return false;

	return teams[team].Spawn(data);
}