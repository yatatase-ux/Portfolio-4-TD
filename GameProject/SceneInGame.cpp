#include "SceneInGame.h"
#include "IncludeFiles.h"

#include "SceneTitle.h"
#include "WindowSize.h"

#include "ScreenConvert.h"
#include "FloatXY.h"
#include "Tick.h"

SceneInGame::SceneInGame()
{

}

SceneInGame::~SceneInGame()
{

}

SCENE_ENTER(SceneInGame)
{
	enterTimeMs = GetNowCount();	// 今の時刻（ミリ秒）

	// ユニットの設計図を CSV から読み込む
	// デバッグ実行のときの作業フォルダーは GameProject/ なので、1つ上の CSV フォルダーを見る
	unitDataLoaded = unitDatabase.Load("../CSV/units.csv");

	// 読み込めなかったら出撃させない（失敗した理由は Draw で表示している）
	if (!unitDataLoaded) return;

	// ---- 動作確認用：枠1 に ID 1、枠2 に ID 2 を編成する ----
	const UnitData* unit1 = unitDatabase.Find(1);
	if (unit1 != nullptr)
	{
		stage.SetSlot(0, *unit1);
	}

	const UnitData* unit2 = unitDatabase.Find(2);
	if (unit2 != nullptr)
	{
		stage.SetSlot(1, *unit2);

		// CPU 側にも ID 2 を1体出す（ステップ4で、一定の間隔で出てくるようにする）
		stage.Spawn(TEAM_ENEMY, *unit2);
	}
}

SCENE_INPUT(SceneInGame)
{
	// タイトルシーンでの入力処理
	if (key->Push(SPACE))
	{
		// SPACEキーが押されたときの処理
		manager->SaveNextScene(std::make_unique<SceneTitle>());
	}

	// 1～6 キーで、その番号の枠から出撃する
	// （出撃できない状態なら Deploy の中で何もせず false が返るので、ここでは確かめない）
	for (int i = 0; i < DEPLOY_SLOT_NUM; ++i)
	{
		if (key->Push(SLOT_1 + i))
		{
			stage.Deploy(i);
		}
	}

}

SCENE_UPDATE(SceneInGame)
{
	// 戦闘を 1tick 進める（1フレームに1回 = 1tick）
	stage.Update();

	++tickCount;
}

SCENE_DRAW(SceneInGame)
{
	// 戦場の状態を読む（const の参照なので、描画の中から戦場を書き換えることはできない）
	const BattleField& field = stage.GetField();

	DrawCenterString(100, 20, "InGame Scene", GetColor(255, 255, 255), 20);

	// ---- 地面 ----
	DrawLineAA(0.0f, GROUND_Y, (float)WINDOW_W, GROUND_Y, GetColor(200, 200, 200), 2.0f);

	// ---- チームごとに、拠点とユニットを描く ----
	for (int t = 0; t < TEAM_NUM; ++t)
	{
		const Team& team = field.GetTeam((TeamId)t);

		// チームの色：プレイヤーは青、CPU は赤
		const unsigned int color = (t == TEAM_PLAYER) ? GetColor(80, 160, 255) : GetColor(255, 80, 80);

		// ---- 拠点（高さは見た目だけの仮の値：8m） ----
		const Tower& tower = team.GetTower();
		const float towerW = MeterToPixel(tower.GetHalfWidth() * 2.0f);
		const float towerH = MeterToPixel(8.0f);
		const float towerX = WorldToScreenX(tower.GetX(), worldOriginScreenX);

		// DrawCenterBox は中心を指定するので、足元が地面に来るように高さの半分だけ上げる
		DrawCenterBox(FloatXY(towerX, GROUND_Y - towerH / 2.0f), FloatXY(towerW, towerH), color, false, 2.0f);
		// 拠点の HP
		DrawCenterFormat(towerX, GROUND_Y - towerH - 20.0f, color, 16, "%d/%d", tower.GetHp(), tower.GetMaxHp());

		// ---- ユニット ----
		for (int i = 0; i < MAX_UNIT; ++i)
		{
			const Unit& u = team.GetUnit(i);
			if (!u.IsActive()) continue;

			const float unitX = WorldToScreenX(u.GetX(), worldOriginScreenX);
			const float unitW = MeterToPixel(u.GetHalfWidth() * 2.0f);
			const float unitH = MeterToPixel(2.0f);	// 見た目だけの仮の高さ：2m

			// ノックバック中は白で描く（確認用）
			const unsigned int bodyColor = u.IsKnockedBack() ? GetColor(255, 255, 255) : color;
			DrawCenterBox(FloatXY(unitX, GROUND_Y - unitH / 2.0f), FloatXY(unitW, unitH), bodyColor, true);

			// ユニットの HP
			DrawCenterFormat(unitX, GROUND_Y - unitH - 20.0f, color, 16, "%d", u.GetHp());

			// 射程：中心から、歩く向きに射程の長さだけ黄色い線を引く
			const float rangeEndX = WorldToScreenX(u.GetX() + u.GetRange() * team.GetDir(), worldOriginScreenX);
			DrawLineAA(unitX, GROUND_Y - unitH, rangeEndX, GROUND_Y - unitH, GetColor(255, 255, 0), 2.0f);

			// 位置の数値（止まった位置が射程ちょうどか確かめる用）
			DrawCenterFormat(unitX, GROUND_Y + 20.0f + t * 20.0f, color, 16, "x=%.2f", u.GetX());
		}
	}

	// 確認用：tick 数と実際の経過秒数を並べて表示する。「tick/秒」が 60 前後なら正しい
	const float sec = (GetNowCount() - enterTimeMs) / 1000.0f;
	if (sec > 0.0f)
	{
		DrawLeftFormat(20.0f, 60.0f, GetColor(255, 255, 255), 20, "tick=%d  sec=%.2f  tick/sec=%.1f", tickCount, sec, tickCount / sec);
	}

	// ---- 勝敗の表示 ----
// 「どちらがプレイヤーか」を知っているのは Scene なので、WIN / LOSE の言葉はここで決める
	const unsigned int resultColor = GetColor(255, 220, 0);
	switch (field.GetResult())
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

	// 確認用：CSV から読み込んだ内容を表示する
	if (!unitDataLoaded)
	{
		DrawLeftFormat(20.0f, 100.0f, GetColor(255, 80, 80), 20, "CSV読み込み失敗：%s", unitDatabase.GetErrorMessage().c_str());
	}
	else
	{
		for (int i = 0; i < unitDatabase.GetCount(); ++i)
		{
			const UnitData& d = unitDatabase.Get(i);
			DrawLeftFormat(20.0f, 100.0f + i * 24.0f, GetColor(255, 255, 255), 20,
				"ID=%d %s HP=%d 攻撃=%d 間隔=%.2f 射程=%.1f 速度=%.1f",
				d.id, d.name.c_str(), d.hp, d.attack, d.attackInterval, d.range, d.moveSpeed);
		}
	}

	// ---- 魂 ----
	const SoulWallet& wallet = stage.GetWallet();
	DrawLeftFormat((float)WINDOW_W - 300.0f, 20.0f, GetColor(200, 160, 255), 24, "魂 %d / %d", wallet.GetSouls(), wallet.GetMaxSouls());

	// ---- 出撃枠 ----
	for (int i = 0; i < DEPLOY_SLOT_NUM; ++i)
	{
		const DeploySlot& slot = stage.GetSlot(i);

		// 6つの枠を、画面の下に中央そろえで並べる
		const float slotX = WINDOW_W_HALF + (i - (DEPLOY_SLOT_NUM - 1) / 2.0f) * 220.0f;
		const float slotY = (float)WINDOW_H - 80.0f;

		// 出撃できる枠は白、できない枠は灰色
		const unsigned int slotColor = stage.CanDeploy(i) ? GetColor(255, 255, 255) : GetColor(100, 100, 100);
		DrawCenterBox(FloatXY(slotX, slotY), FloatXY(200.0f, 100.0f), slotColor, false, 2.0f);

		// 編成されていない枠
		if (!slot.HasUnit())
		{
			DrawCenterFormat(slotX, slotY, slotColor, 20, "%d: ---", i + 1);
			continue;
		}

		DrawCenterFormat(slotX, slotY - 25.0f, slotColor, 20, "%d: %s", i + 1, slot.GetData().name.c_str());
		DrawCenterFormat(slotX, slotY, slotColor, 20, "魂 %d", slot.GetCost());

		// 待ち時間中なら、残りの秒数を出す（表示するときだけ秒に直す）
		if (slot.GetRemainingTicks() > 0)
		{
			DrawCenterFormat(slotX, slotY + 25.0f, slotColor, 20, "あと %.1f秒", slot.GetRemainingTicks() / (float)TICK_PER_SECOND);
		}
	}
}

SCENE_EXIT(SceneInGame)
{
	// タイトルシーンから出るときの処理
}