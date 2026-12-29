#include "StageController.h"
#include "KeyAction.h"
#include "Stage.h"

void StageController::Input(KeyAction& key, Stage& stage)
{
	// 1～6 キーで、その番号の枠から出撃する
	// （出撃できない状態なら Deploy の中で何もせず false が返るので、ここでは確かめない）
	for (int i = 0; i < DEPLOY_SLOT_NUM; ++i)
	{
		if (key.Push(SLOT_1 + i))
		{
			stage.Deploy(i);
		}
	}
}