#include "StageController.h"
#include "KeyAction.h"
#include "MouseAction.h"
#include "StageView.h"
#include "Stage.h"

void StageController::Input(KeyAction& key, const MouseAction& mouse, const StageView& view, Stage& stage)
{
	// ---- 1～6 キーで、その番号の枠から出撃する ----
	// （出撃できない状態なら Deploy の中で何もせず false が返るので、ここでは確かめない）
	for (int i = 0; i < DEPLOY_SLOT_NUM; ++i)
	{
		if (key.Push(SLOT_1 + i))
		{
			stage.Deploy(i);
		}
	}

	// ---- 左クリックした枠から出撃する ----
	if (mouse.Push(MOUSE_LEFT))
	{
		// どの枠の上でクリックしたかは、枠を描いている View に聞く
		const int slot = view.FindSlotAt(mouse.GetPos());
		if (slot != -1)
		{
			stage.Deploy(slot);
		}
	}
}