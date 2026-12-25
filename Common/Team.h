#pragma once
#include "UnitData.h"

constexpr int MAX_UNIT = 50;	// 出陣できるユニットの最大数（仮）

class Team
{
//	TestUnitData unit[MAX_UNIT];
	UnitData unit;

public:

	Team();
	~Team();
};

