#include "Team.h"

void Team::Init(float towerX, int towerHp, int direction)
{
	tower.Init(towerX, towerHp);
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
		u.Init(data, tower.GetFrontX(dir));
		return true;
	}

	// 空き枠がない（出撃上限に達している）
	return false;
}

void Team::DecideAttacks(const Team& enemy, DamageList& outDamage)
{
	for (Unit& u : units)
	{
		if (!u.IsActive()) continue;

		// 前方で一番近い敵を目標にして、攻撃できるかを判定する
		const Target target = FindTarget(u, enemy);
		if (!u.TryAttack(target.frontX, target.hittable, dir)) continue;

		// 攻撃するなら、目標へのダメージを記録する（ここでは HP は減らさない）
		if (target.isTower)
		{
			outDamage.toTower += u.GetAttack();
		}
		else
		{
			outDamage.toUnit[target.unitIndex] += u.GetAttack();
		}
	}
}

void Team::ApplyDamage(const DamageList& damage)
{
	// 拠点へのダメージ
	tower.TakeDamage(damage.toTower);

	// ユニットへのダメージ
	for (int i = 0; i < MAX_UNIT; ++i)
	{
		if (!units[i].IsActive()) continue;
		if (damage.toUnit[i] == 0) continue;

		units[i].TakeDamage(damage.toUnit[i]);
	}
}

void Team::Move(const Team& enemy)
{
	for (Unit& u : units)
	{
		if (!u.IsActive()) continue;

		// 前方で一番近い敵を目標にして、そこへ向かって動く
		const Target target = FindTarget(u, enemy);
		u.Move(target.frontX, dir);
	}
}

float Team::GetTowerFrontX() const
{
	// 拠点の中心から、自分が歩く向きに「幅の半分」だけ進んだ位置が前の端
	return tower.GetFrontX(dir);
}

Target Team::FindTarget(const Unit& u, const Team& enemy) const
{
	// まずは相手の拠点を目標の候補にする（拠点は必ずあるので、何も見つからなければ拠点）
	Target target;
	target.isTower = true;
	target.frontX = enemy.GetTowerFrontX();
	float bestDistance = (target.frontX - u.GetX()) * dir;

	// 相手のユニットの中から、拠点より近いものを探す
	for (int i = 0; i < MAX_UNIT; ++i)
	{
		const Unit& e = enemy.GetUnit(i);
		if (!e.IsActive()) continue;

		// 自分より後ろにいる相手は対象にしない（中心の位置で判定する）
		if ((e.GetX() - u.GetX()) * dir < 0.0f) continue;

		// 相手の「こちらを向いている側の端」までの距離
		// 相手は逆向きに歩いているので、相手自身の向き（enemy.GetDir()）で前の端を求める
		const float frontX = e.GetFrontX(enemy.GetDir());
		const float distance = (frontX - u.GetX()) * dir;

		// 今までの候補より近ければ、目標を差し替える
		if (distance < bestDistance)
		{
			bestDistance = distance;
			target.isTower = false;
			target.unitIndex = i;
			target.frontX = frontX;
			target.hittable = !e.IsKnockedBack();	// ノックバック中なら、追いかけはするが攻撃はできない
		}
	}

	return target;
}
