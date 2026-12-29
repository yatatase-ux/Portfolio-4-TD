#include "Stage.h"
#include "Tick.h"

namespace
{
	constexpr int SOUL_START = 0;			// 戦闘開始時の魂（仮）
	constexpr int SOUL_MAX = 1000;			// 魂の上限（仮）
	constexpr int SOUL_PER_SECOND = 30;		// 1秒に増える魂（仮）

	// ---- 出撃枠（仮）。ステップ3で、ステータスから計算する式に置き換える ----
	constexpr int TEMP_COST = 100;								// 出撃コスト
	constexpr int TEMP_COOLDOWN_TICKS = 3 * TICK_PER_SECOND;	// 再出撃までの待ち時間（3秒）
}

Stage::Stage()
{
	wallet.Init(SOUL_START, SOUL_MAX, SOUL_PER_SECOND);
}

void Stage::Update()
{
	// 魂をためて、出撃枠の待ち時間を進める（戦闘と同じように、決着した後は止める）
	if (field.GetResult() == RESULT_NONE)
	{
		wallet.Update();
		for (DeploySlot& slot : slots)
		{
			slot.Update();
		}
	}

	// 戦闘を 1tick 進める
	field.Update();
}

bool Stage::Spawn(TeamId team, const UnitData& data)
{
	return field.Spawn(team, data);
}

void Stage::SetSlot(int index, const UnitData& data)
{
	if (index < 0 || index >= DEPLOY_SLOT_NUM) return;

	slots[index].Set(data, TEMP_COST, TEMP_COOLDOWN_TICKS);
}

bool Stage::CanDeploy(int index) const
{
	if (index < 0 || index >= DEPLOY_SLOT_NUM) return false;

	const DeploySlot& slot = slots[index];
	return slot.IsReady() && wallet.CanSpend(slot.GetCost());
}

bool Stage::Deploy(int index)
{
	// 1. 出撃できる状態か確かめる（ここではまだ何も変えない）
	if (!CanDeploy(index)) return false;

	DeploySlot& slot = slots[index];

	// 2. 出撃させる（決着した後や、ユニットの枠が満員のときは失敗する）
	if (!field.Spawn(TEAM_PLAYER, slot.GetData())) return false;

	// 3. 出撃できたので、魂を払って、待ち時間を始める
	wallet.TrySpend(slot.GetCost());
	slot.StartCooldown();
	return true;
}