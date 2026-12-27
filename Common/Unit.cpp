#include "Unit.h"
#include "Tick.h"
#include <algorithm>	// std::min, std::max

namespace
{
	// 射程に入ったかの判定に使う、わずかな余裕（メートル）
	// float の計算では、射程ちょうどの位置に止まったつもりでも
	// 0.0000001 のような誤差で「わずかに射程の外」になることがあるため
	constexpr float RANGE_EPSILON = 0.001f;

	// ---- ノックバック（全ユニット共通。キャラごとに変えたくなったら CSV の列にする） ----
	constexpr int   KNOCKBACK_HP_PERCENT = 50;		// HP が最大 HP の何 % 以下になったらノックバックするか
	constexpr float KNOCKBACK_DISTANCE = 3.0f;		// 下がる距離（メートル）
	constexpr int   KNOCKBACK_TICKS = TICK_PER_SECOND / 2;	// 下がるのにかかる時間（tick）。0.5秒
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

	// 出撃した位置を覚えておく（ノックバックで、ここより後ろには下がらない）
	homeX = startX;

	// ノックバックの状態を戻す
	// 枠は使い回すので、前にこの枠を使っていたユニットの状態が残らないように、必ず初期化する
	knockbackDone = false;
	knockbackTicks = 0;
}

bool Unit::TryAttack(float targetFrontX, bool targetHittable, int dir)
{
	// 待ち時間を1tick 進める（歩いている間も、ノックバック中も進む）
	if (attackCooldown > 0)
	{
		--attackCooldown;
	}

	// 自分がノックバック中なら攻撃しない
	if (IsKnockedBack()) return false;

	// 目標が射程に入っているか
	const float distance = (targetFrontX - x) * dir;
	const bool inRange = (distance <= range + RANGE_EPSILON);

	// 射程の外、目標が攻撃を受けられない、まだ待ち時間が残っている、のどれかなら攻撃しない
	// （目標がノックバック中の間は待つだけ。待ち時間が 0 のまま、戻ってきたらすぐ攻撃できる）
	if (!inRange || !targetHittable || attackCooldown > 0)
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

	// HP が 0 以下になったら倒れる（倒れたらノックバックはしない）
	if (hp <= 0)
	{
		hp = 0;
		Deactivate();
		return;
	}

	// HP が最大 HP の 50% 以下になったら、1回だけノックバックする
	// 「hp / maxHp <= 0.5」を、float を使わずに整数のまま比べるため、両辺に 100 を掛けた形にしている
	if (!knockbackDone && hp * 100 <= maxHp * KNOCKBACK_HP_PERCENT)
	{
		knockbackDone = true;
		knockbackTicks = KNOCKBACK_TICKS;
	}
}

void Unit::Move(float targetFrontX, int dir)
{
	// ---- ノックバック中は、前に進まず後ろへ下がる ----
	if (IsKnockedBack())
	{
		// 3m を 30 tick で下がるので、1 tick に 0.1m ずつ。歩く向きの逆（-dir）へ動く
		x -= (KNOCKBACK_DISTANCE / KNOCKBACK_TICKS) * dir;

		// 自分の拠点より後ろには下がらない
		if ((x - homeX) * dir < 0.0f)
		{
			x = homeX;
		}

		--knockbackTicks;
		return;
	}

	// ---- 攻撃した後、次の攻撃ができるようになるまでは、その場にとどまる ----
	// 攻撃 → 一呼吸 → 前進、という流れにするため
	// ・攻撃間隔が短いキャラは、待ち時間がすぐ終わるので、相手にぴったりついていく
	// ・出撃してから一度も攻撃していない間は、待ち時間が 0 なので普通に歩く
	if (attackCooldown > 0) return;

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