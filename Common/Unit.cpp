#include "Unit.h"
#include "Tick.h"
#include <algorithm>	// std::min, std::max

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

void Unit::Update(float targetFrontX, int dir)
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