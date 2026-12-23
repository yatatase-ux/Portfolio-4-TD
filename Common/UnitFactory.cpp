#include "UnitFactory.h"
#include "Unit.h"

const TestUnitData UnitFactory::UnitDataTable[] =
{
	{1, FloatXY(10.0f, 10.0f), FloatXY(50.0f, 100.0f), 5.0f, 100.0f},
	{2, FloatXY(1500.0f, 10.0f), FloatXY(50.0f, 100.0f), 10.0f, 20.0f}
};

// データテーブルのサイズ
const int UnitFactory::UnitDataTableSize = sizeof(UnitFactory::UnitDataTable) / sizeof(UnitFactory::UnitDataTable[0]);


Unit* UnitFactory::CreateEnemy(int unitID)
{
	for (int i = 0; i < UnitDataTableSize; ++i) {
		if (UnitDataTable[i].ID == unitID) {
			return new Unit(UnitDataTable[i]);
		}
	}

	// 該当IDなし
	return nullptr;
}