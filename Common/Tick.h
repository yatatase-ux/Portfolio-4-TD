#pragma once
constexpr int TICK_PER_SECOND = 60;	// 1秒あたりのtick数(≒フレーム数)

// 秒を tick に直す（四捨五入）
inline int SecondsToTicks(float seconds)
{
	return (int)(seconds * TICK_PER_SECOND + 0.5f);
}