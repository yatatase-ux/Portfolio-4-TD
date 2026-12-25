#include "Unit.h"
#include "Tick.h"
#include <algorithm>	// std::min, std::max

void Unit::Init(const UnitData& data, float startX)
{
	active = true;
	x = startX;
	speedPerTick = data.moveSpeed / TICK_PER_SECOND;	// 秒あたり → tick あたり（ここで1回だけ変換）
	range = data.range;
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