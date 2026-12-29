#include "EnemySpawner.h"
#include "BattleField.h"
#include "Tick.h"

void EnemySpawner::Add(const UnitData& data, float firstSeconds, float intervalSeconds)
{
	Entry entry;
	entry.data = data;
	entry.remainingTicks = SecondsToTicks(firstSeconds);
	entry.intervalTicks = SecondsToTicks(intervalSeconds);
	entries.push_back(entry);
}

void EnemySpawner::Update(BattleField& field)
{
	for (Entry& e : entries)
	{
		if (e.finished) continue;

		// 待ち時間を1tick 進めてから判定する（攻撃の待ち時間と同じ順番）
		// 「判定してから減らす」だと、間隔が 1 tick 長くなってしまう
		if (e.remainingTicks > 0) --e.remainingTicks;
		if (e.remainingTicks > 0) continue;

		// 時間になったので出撃させる
		// ユニットの枠が満員で出せなかったら、待ち時間は 0 のままにして、次の tick にもう一度試す
		if (!field.Spawn(TEAM_ENEMY, e.data)) continue;

		// 次の出撃の準備。間隔が 0 なら、1回だけで終わり
		if (e.intervalTicks > 0)
		{
			e.remainingTicks = e.intervalTicks;
		}
		else
		{
			e.finished = true;
		}
	}
}