#include "Stage.h"

namespace
{
	constexpr int SOUL_START = 0;			// 戦闘開始時の魂（仮）
	constexpr int SOUL_MAX = 1000;			// 魂の上限（仮）
	constexpr int SOUL_PER_SECOND = 30;		// 1秒に増える魂（仮）
}

Stage::Stage()
{
	wallet.Init(SOUL_START, SOUL_MAX, SOUL_PER_SECOND);
}

void Stage::Update()
{
	// 魂をためる（戦闘と同じように、決着した後は止める）
	if (field.GetResult() == RESULT_NONE)
	{
		wallet.Update();
	}

	// 戦闘を 1tick 進める
	field.Update();
}

bool Stage::Spawn(TeamId team, const UnitData& data)
{
	return field.Spawn(team, data);
}