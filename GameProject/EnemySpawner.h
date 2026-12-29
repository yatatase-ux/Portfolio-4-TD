#pragma once
#include "UnitData.h"
#include <vector>

class BattleField;

// ====================================================================
// CPU 側の出撃
//
// ・「どのキャラを、戦闘開始から何秒後に、その後は何秒おきに出すか」を登録しておき、
//   時間になったら CPU 側に出撃させる
// ・今は Scene から登録する。後で、ステージごとのデータ（CSV）から登録するようにする
// ・DxLib は使わない
// ====================================================================
class EnemySpawner
{
	// 登録した出撃予定1つ分
	struct Entry
	{
		UnitData data;				// 出撃させるキャラ
		int      intervalTicks = 0;	// 2体目からの間隔（tick）。0 なら1回だけ出す
		int      remainingTicks = 0;	// 次に出撃するまで、あと何 tick か
		bool     finished = false;		// もう出撃しない（1回だけの予定を出し終えた）
	};

	std::vector<Entry> entries;	// 戦闘の前に登録するだけで、戦闘中に増えたり減ったりしない

public:
	// 出撃予定を登録する
	// firstSeconds   ：戦闘開始から、最初に出るまでの時間（秒）
	// intervalSeconds：2体目からの間隔（秒）。0 なら1回だけ出す
	void Add(const UnitData& data, float firstSeconds, float intervalSeconds);

	// 1tick 進めて、時間になったものを CPU 側に出撃させる
	void Update(BattleField& field);
};