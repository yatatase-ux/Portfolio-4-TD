#include "StageView.h"
#include "DxLib.h"
#include "Shape.h"
#include "Text.h"
#include "FloatXY.h"
#include "ScreenConvert.h"
#include "WindowSize.h"
#include "Tick.h"

#include <cmath>	// std::abs

namespace
{
	// ---- 出撃枠の並べ方（描画とクリックの判定の両方で使う） ----
	constexpr float SLOT_W = 200.0f;			// 枠の幅（ピクセル）
	constexpr float SLOT_H = 100.0f;			// 枠の高さ（ピクセル）
	constexpr float SLOT_SPACING = 220.0f;		// 隣の枠との、中心どうしの間隔（ピクセル）
	constexpr float SLOT_BOTTOM_MARGIN = 80.0f;	// 画面の下の端から、枠の中心までの距離（ピクセル）
}

void StageView::Draw(const Stage& stage) const
{
	const BattleField& field = stage.GetField();

	DrawGround();

	for (int t = 0; t < TEAM_NUM; ++t)
	{
		DrawTeam(field.GetTeam((TeamId)t), (TeamId)t);
	}

	DrawSouls(stage.GetWallet());
	DrawSlots(stage);

	// 勝敗は、ほかのものに隠れないように最後に描く（後から描いたものが手前に出る）
	DrawResult(field.GetResult());
}

void StageView::DrawGround() const
{
	DrawLineAA(0.0f, GROUND_Y, (float)WINDOW_W, GROUND_Y, GetColor(200, 200, 200), 2.0f);
}

void StageView::DrawTeam(const Team& team, TeamId teamId) const
{
	// チームの色：プレイヤーは青、CPU は赤
	const unsigned int color = (teamId == TEAM_PLAYER) ? GetColor(80, 160, 255) : GetColor(255, 80, 80);

	// ---- 拠点（高さは見た目だけの仮の値：8m） ----
	const Tower& tower = team.GetTower();
	const float towerW = MeterToPixel(tower.GetHalfWidth() * 2.0f);
	const float towerH = MeterToPixel(8.0f);
	const float towerX = WorldToScreenX(tower.GetX(), worldOriginScreenX);

	// DrawCenterBox は中心を指定するので、足元が地面に来るように高さの半分だけ上げる
	DrawCenterBox(FloatXY(towerX, GROUND_Y - towerH / 2.0f), FloatXY(towerW, towerH), color, false, 2.0f);
	DrawCenterFormat(towerX, GROUND_Y - towerH - 20.0f, color, 16, "%d/%d", tower.GetHp(), tower.GetMaxHp());

	// ---- ユニット ----
	for (int i = 0; i < MAX_UNIT; ++i)
	{
		const Unit& u = team.GetUnit(i);
		if (!u.IsActive()) continue;

		DrawUnit(u, team.GetDir(), color);
	}
}

void StageView::DrawUnit(const Unit& unit, int dir, unsigned int color) const
{
	const float unitX = WorldToScreenX(unit.GetX(), worldOriginScreenX);
	const float unitW = MeterToPixel(unit.GetHalfWidth() * 2.0f);
	const float unitH = MeterToPixel(2.0f);	// 見た目だけの仮の高さ：2m（1-F で体型に合わせて変える）

	// 体（ノックバック中は白）
	const unsigned int bodyColor = unit.IsKnockedBack() ? GetColor(255, 255, 255) : color;
	DrawCenterBox(FloatXY(unitX, GROUND_Y - unitH / 2.0f), FloatXY(unitW, unitH), bodyColor, true);

	// HP
	DrawCenterFormat(unitX, GROUND_Y - unitH - 20.0f, color, 16, "%d", unit.GetHp());

	// 射程：中心から、歩く向きに射程の長さだけ黄色い線を引く
	const float rangeEndX = WorldToScreenX(unit.GetX() + unit.GetRange() * dir, worldOriginScreenX);
	DrawLineAA(unitX, GROUND_Y - unitH, rangeEndX, GROUND_Y - unitH, GetColor(255, 255, 0), 2.0f);
}

void StageView::DrawSouls(const SoulWallet& wallet) const
{
	DrawLeftFormat((float)WINDOW_W - 300.0f, 20.0f, GetColor(200, 160, 255), 24, "魂 %d / %d", wallet.GetSouls(), wallet.GetMaxSouls());
}

void StageView::DrawSlots(const Stage& stage) const
{
	for (int i = 0; i < DEPLOY_SLOT_NUM; ++i)
	{
		const DeploySlot& slot = stage.GetSlot(i);
		const FloatXY center = GetSlotCenter(i);

		// 出撃できる枠は白、できない枠は灰色
		const unsigned int slotColor = stage.CanDeploy(i) ? GetColor(255, 255, 255) : GetColor(100, 100, 100);
		DrawCenterBox(center, FloatXY(SLOT_W, SLOT_H), slotColor, false, 2.0f);

		// 編成されていない枠
		if (!slot.HasUnit())
		{
			DrawCenterFormat(center.x, center.y, slotColor, 20, "%d: ---", i + 1);
			continue;
		}

		DrawCenterFormat(center.x, center.y - 25.0f, slotColor, 20, "%d: %s", i + 1, slot.GetData().name.c_str());
		DrawCenterFormat(center.x, center.y, slotColor, 20, "魂 %d", slot.GetCost());

		// 待ち時間中なら、残りの秒数を出す（表示するときだけ秒に直す）
		if (slot.GetRemainingTicks() > 0)
		{
			DrawCenterFormat(center.x, center.y + 25.0f, slotColor, 20, "あと %.1f秒", slot.GetRemainingTicks() / (float)TICK_PER_SECOND);
		}
	}
}

void StageView::DrawResult(BattleResult result) const
{
	// 「どちらがプレイヤーか」を知っているのは画面の側なので、WIN / LOSE の言葉はここで決める
	const unsigned int resultColor = GetColor(255, 220, 0);
	switch (result)
	{
	case RESULT_PLAYER_WIN:
		DrawCenterString(WINDOW_W_HALF, WINDOW_H_HALF, "WIN", resultColor, 80);
		break;
	case RESULT_ENEMY_WIN:
		DrawCenterString(WINDOW_W_HALF, WINDOW_H_HALF, "LOSE", resultColor, 80);
		break;
	case RESULT_DRAW:
		DrawCenterString(WINDOW_W_HALF, WINDOW_H_HALF, "DRAW", resultColor, 80);
		break;
	default:
		// まだ決着していないので、何も表示しない
		break;
	}
}

FloatXY StageView::GetSlotCenter(int index) const
{
	// 6つの枠を、画面の下に中央そろえで並べる
	const float x = WINDOW_W_HALF + (index - (DEPLOY_SLOT_NUM - 1) / 2.0f) * SLOT_SPACING;
	const float y = (float)WINDOW_H - SLOT_BOTTOM_MARGIN;
	return FloatXY(x, y);
}

int StageView::FindSlotAt(IntXY screenPos) const
{
	for (int i = 0; i < DEPLOY_SLOT_NUM; ++i)
	{
		const FloatXY center = GetSlotCenter(i);

		// 中心からの距離が、横も縦も「大きさの半分」以内なら、枠の中
		const bool insideX = std::abs(screenPos.x - center.x) <= SLOT_W / 2.0f;
		const bool insideY = std::abs(screenPos.y - center.y) <= SLOT_H / 2.0f;
		if (insideX && insideY) return i;
	}
	return -1;
}