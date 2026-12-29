#pragma once
#pragma once
#include "UnitData.h"

// ====================================================================
// 出撃枠1つ分
//
// ・編成したキャラの設計図と、出撃のコスト、再出撃までの待ち時間を持つ
// ・魂が足りるかどうかは知らない（魂の財布は Stage が持っている）
// ====================================================================
class DeploySlot
{
	bool     hasUnit = false;		// キャラが編成されているか
	UnitData data;					// 出撃させるキャラの設計図（コピーして持つ）
	int      cost = 0;				// 出撃に必要な魂
	int      cooldownTicks = 0;		// 出撃してから、次に出撃できるまでの時間（tick）
	int      remainingTicks = 0;	// 次に出撃できるまで、あと何 tick か

public:
	// キャラを編成する
	void Set(const UnitData& unitData, int unitCost, int unitCooldownTicks)
	{
		hasUnit = true;
		data = unitData;
		cost = unitCost;
		cooldownTicks = unitCooldownTicks;
		remainingTicks = 0;	// 戦闘が始まった直後から出撃できる
	}

	// 1tick 分、待ち時間を進める
	void Update()
	{
		if (remainingTicks > 0) --remainingTicks;
	}

	// 出撃したので、待ち時間を始める
	void StartCooldown() { remainingTicks = cooldownTicks; }

	// 待ち時間が終わっているか（魂が足りるかは、ここでは見ない）
	bool IsReady() const { return hasUnit && remainingTicks == 0; }

	// ---- 読み取り用 ----
	bool            HasUnit() const { return hasUnit; }
	const UnitData& GetData() const { return data; }
	int             GetCost() const { return cost; }
	int             GetRemainingTicks() const { return remainingTicks; }
};