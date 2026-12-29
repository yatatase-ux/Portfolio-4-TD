#pragma once
#include "Tick.h"

// ====================================================================
// 魂の財布（出撃に使う資源）
//
// ・時間とともに魂がたまり、出撃するときに使う
// ・1tick ごとの増える量は割り切れないことが多い（例：30/秒 → 0.5/tick）ので、
//   float を使わずに「端数」を整数で数えて、ずれが積み重ならないようにする
// ====================================================================
class SoulWallet
{
	int souls = 0;			// 今の魂
	int maxSouls = 0;		// 魂の上限
	int soulsPerSecond = 0;	// 1秒に増える魂
	int fraction = 0;		// 端数。TICK_PER_SECOND たまるごとに、魂が 1 増える

public:
	// 最初の魂、上限、1秒に増える量を決める
	void Init(int startSouls, int max, int perSecond)
	{
		souls = startSouls;
		maxSouls = max;
		soulsPerSecond = perSecond;
		fraction = 0;
	}

	// 1tick 分、魂をためる
	void Update()
	{
		// 上限に達していたら、端数もためない
		if (souls >= maxSouls)
		{
			souls = maxSouls;
			fraction = 0;
			return;
		}

		// 端数に「1秒に増える量」を足して、TICK_PER_SECOND 分たまった数だけ魂に移す
		// 例：30/秒なら、2 tick ごとに端数が 60 になって魂が 1 増える
		fraction += soulsPerSecond;
		souls += fraction / TICK_PER_SECOND;	// 魂に移せる数（整数の割り算なので、端数は切り捨て）
		fraction %= TICK_PER_SECOND;			// 移せなかった分を端数として残す

		// 上限を超えないようにする
		if (souls > maxSouls) souls = maxSouls;
	}

	// 魂が足りるか（減らさずに確かめるだけ）
	bool CanSpend(int cost) const { return souls >= cost; }

	// 魂を使う
	// 戻り値：足りていれば減らして true、足りなければ何もせず false
	bool TrySpend(int cost)
	{
		if (!CanSpend(cost)) return false;
		souls -= cost;
		return true;
	}

	// ---- 読み取り用 ----
	int GetSouls() const { return souls; }
	int GetMaxSouls() const { return maxSouls; }
};