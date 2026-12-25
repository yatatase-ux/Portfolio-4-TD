#include "Team.h"
#include "Tick.h"
#include <algorithm>	// std::min, std::max

void Team::Init(float towerX, int direction)
{
	tower.x = towerX;
	dir = direction;

	// 全ての枠を空きにする
	for (Unit& u : units)
	{
		u.Deactivate();
	}
}

bool Team::Spawn(const UnitData& data)
{
	for (Unit& u : units)
	{
		// 使用中の枠は飛ばす
		if (u.IsActive()) continue;

		// 空いている枠を見つけたら、自分の拠点の位置から出撃させる
		u.Init(data, tower.x);
		return true;
	}

	// 空き枠がない（出撃上限に達している）
	return false;
}

void Team::Update(const Team& enemy)
{
	// 1-A では、目指す先は相手の拠点の前の端だけ
	// （ユニット同士の戦闘は 1-B で追加する）
	const float targetFrontX = enemy.GetTowerFrontX();

	for (Unit& u : units)
	{
		if (!u.IsActive()) continue;

		// 1体分の動きは Unit に任せる
		u.Update(targetFrontX, dir);
	}
}

float Team::GetTowerFrontX() const
{
	// 拠点の中心から、自分が歩く向きに「幅の半分」だけ進んだ位置が前の端
	return tower.x + tower.halfWidth * dir;
}