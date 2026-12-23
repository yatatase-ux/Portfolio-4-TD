#pragma once
#include "UnitData.h"
#include <memory>

class Unit;

class UnitFactory
{
	static const TestUnitData UnitDataTable[];
	static const int UnitDataTableSize;

public:

	static Unit* CreateEnemy(int unitID);

	static int GetEnemyTableSize() { return UnitDataTableSize; };

	static int GetID(const TestUnitData& unit) { return unit.ID; };
};

