#include "Unit.h"
#include "Tick.h"
#include <algorithm>	// std::min, std::max

namespace
{
	// 射程に入ったかの判定に使う、わずかな余裕（メートル）
	// float の計算では、射程ちょうどの位置に止まったつもりでも
	// 0.0000001 のような誤差で「わずかに射程の外」になることがあるため
	constexpr float RANGE_EPSILON = 0.001f;
}

void Unit::Init(const UnitData& data, float startX)
{
	active = true;
	x = startX;
	speedPerTick = data.moveSpeed / TICK_PER_SECOND;	// 秒あたり → tick あたり（ここで1回だけ変換）
	range = data.range;

	hp = data.hp;
	maxHp = data.hp;
	attack = data.attack;

	// 攻撃間隔：秒 → tick に変換する（四捨五入）
	// 0 tick だと毎 tick 攻撃し続けてしまうので、最低でも 1 tick にする
	attackIntervalTicks = (std::max)(1, (int)(data.attackInterval * TICK_PER_SECOND + 0.5f));

	// 出撃した直後は待ち時間なしで、すぐ攻撃できる状態にしておく
	attackCooldown = 0;
}

bool Unit::TryAttack(float targetFrontX, int dir)
{
	// 待ち時間を1tick 進める（歩いている間も進む）
	if (attackCooldown > 0)
	{
		--attackCooldown;
	}

	// 目標が射程に入っているか
	const float distance = (targetFrontX - x) * dir;
	const bool inRange = (distance <= range + RANGE_EPSILON);

	// 射程の外、またはまだ待ち時間が残っているなら、攻撃しない
	if (!inRange || attackCooldown > 0)
	{
		return false;
	}

	// 攻撃する。次に攻撃できるまでの待ち時間をセットする
	attackCooldown = attackIntervalTicks;
	return true;
}

void Unit::TakeDamage(int damage)
{
	hp -= damage;

	// HP が 0 以下になったら倒れる
	if (hp <= 0)
	{
		hp = 0;
		Deactivate();
	}
}

void Unit::Move(float targetFrontX, int dir)
{
	// 相手の前の端までの距離
	// 向き（dir）を掛けることで、右に歩く場合も左に歩く場合も
	// 「前方向がプラス」にそろう
	const float distance = (targetFrontX - x) * dir;

	// 射程ちょうどの位置まで、あと何メートル進めばいいか
	const float remaining = distance - range;

	// 進む距離 ＝ 速さと残りの小さいほう。ただし 0 未満（後ろに下がる）にはしない
	// windows.h の min / max マクロと衝突しないよう、かっこで囲む
	const float step = (std::max)(0.0f, (std::min)(speedPerTick, remaining));

	x += step * dir;
}