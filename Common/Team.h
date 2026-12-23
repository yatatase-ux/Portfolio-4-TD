#pragma once
#include "UnitData.h"
#include "TowerData.h"

constexpr int MAX_UNIT = 50;	// 出陣できるユニットの最大数（仮）

class Team
{
//	TestUnitData unit[MAX_UNIT];
	TestUnitData unit;
	TowerData tower;

public:

	Team();
	~Team();
};

