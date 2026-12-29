#include "UnitCost.h"
#include "Tick.h"
#include <cmath>		// std::sqrt
#include <algorithm>	// std::min

namespace
{
	// ---- 出撃コスト（係数はすべて仮。ツールで見ながら調整する） ----
	constexpr float COST_SCALE = 2.0f;				// 全体の倍率
	constexpr float DPS_FLOOR = 5.0f;				// DPS の底上げ。攻撃しない壁役でもコストが 0 にならないように
	constexpr float RANGE_COST_DIVISOR = 20.0f;		// 射程の補正：射程 20m でコスト 2倍
	constexpr float SPEED_COST_DIVISOR = 50.0f;		// 移動速度の補正：秒速 50m でコスト 2倍

	// ---- 再出撃までの待ち時間 ----
	constexpr float COOLDOWN_BASE_SECONDS = 2.0f;		// コストに関係なくかかる時間（秒）
	constexpr float COOLDOWN_SECONDS_PER_COST = 0.02f;	// コスト 1 あたりに増える時間（秒）。コスト 100 で +2秒
	constexpr float COOLDOWN_MAX_SECONDS = 60.0f;		// 待ち時間の上限（秒）
}

int CalcDeployCost(const UnitData& data)
{
	// 1秒あたりのダメージ。攻撃間隔が 0 以下だと割り算できないので、攻撃しないものとして扱う
	const float dps = (data.attackInterval > 0.0f) ? data.attack / data.attackInterval : 0.0f;

	// 1体の強さ。1対1の勝ち負けは「DPS × HP」で決まる
	// 数が2倍になると強さは4倍になる（同時に攻撃できる数も、倒されるまでの時間も2倍になる）ので、
	// 同じ魂で釣り合うように平方根を取る
	const float power = std::sqrt((dps + DPS_FLOOR) * data.hp);

	// 射程が長いほど、近づかれる前に一方的に攻撃できる。移動速度が速いほど、早く前線に着く
	const float rangeRate = 1.0f + data.range / RANGE_COST_DIVISOR;
	const float speedRate = 1.0f + data.moveSpeed / SPEED_COST_DIVISOR;

	// 四捨五入して整数にする（魂は整数で数えているため）
	const float cost = COST_SCALE * power * rangeRate * speedRate;
	return (int)(cost + 0.5f);
}

int CalcCooldownTicks(int cost)
{
	// コストが高いほど、次に出撃できるまで長く待つ（上限あり）
	float seconds = COOLDOWN_BASE_SECONDS + cost * COOLDOWN_SECONDS_PER_COST;
	seconds = (std::min)(seconds, COOLDOWN_MAX_SECONDS);

	// 秒 → tick（四捨五入）
	return (int)(seconds * TICK_PER_SECOND + 0.5f);
}