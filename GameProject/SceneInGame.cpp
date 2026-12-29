#include "SceneInGame.h"
#include "IncludeFiles.h"
#include "SceneTitle.h"

SceneInGame::SceneInGame()
{

}

SceneInGame::~SceneInGame()
{

}

SCENE_ENTER(SceneInGame)
{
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
	}
	const UnitData* unit3 = unitDatabase.Find(3);
	if (unit3 != nullptr)
	{
		stage.SetSlot(2, *unit3);
	}

	// ---- 動作確認用：CPU 側の出撃予定 ----
	// テスト赤：開始 2秒後から、8秒おき
	if (unit2 != nullptr)
	{
		stage.AddEnemySpawn(*unit2, 2.0f, 8.0f);
	}

	// サンドバッグ君：開始 15秒後から、15秒おき
	const UnitData* sandbag = unitDatabase.Find(0);
	if (sandbag != nullptr)
	{
		stage.AddEnemySpawn(*sandbag, 15.0f, 15.0f);
	}
}

SCENE_INPUT(SceneInGame)
{
	// 戦闘中の操作（出撃など）は Controller に任せる
	controller.Input(*key, *mouse, view, stage);

	// SPACE の Push は、条件に関係なく毎フレーム呼ぶ
	// （「決着していたら」の後ろに書くと、決着するまで Push が呼ばれず、
	//   押しっぱなしかどうかの記録が古いままになるため）
	const bool spacePushed = key->Push(SPACE);
	const bool mouseLeftPushed = mouse->Push(MOUSE_LEFT);
	// 戦闘が終わった（または CSV が読めず、戦闘ができない）
	const bool battleOver = (stage.GetResult() != RESULT_NONE || !unitDataLoaded);

	// SPACE：戦闘が終わったら次へ。開発中モードなら戦闘中でも戻れる
	// 左クリック：戦闘が終わったら次へ（戦闘中のクリックは出撃に使うので、戻らない）
	if ((spacePushed && (battleOver || DEVELOP_MODE)) || (mouseLeftPushed && battleOver))
	{
		manager->SaveNextScene(std::make_unique<SceneTitle>());
	}
}

SCENE_UPDATE(SceneInGame)
{
	// 戦闘を 1tick 進める（1フレームに1回 = 1tick）
	stage.Update();

	nowGameTime++;
}

SCENE_DRAW(SceneInGame)
{
	view.Draw(stage);

	// CSV の読み込みに失敗していたら、理由を出す
	if (!unitDataLoaded)
	{
		DrawLeftFormat(20.0f, 100.0f, GetColor(255, 80, 80), 20, "CSV読み込み失敗：%s", unitDatabase.GetErrorMessage().c_str());
	}

	// 確認用：経過時間（Debug ビルドのときだけ表示）
	if (DEVELOP_MODE)
	{
		DrawFormatString(20, 20, GetColor(255, 255, 0), "TotalGameTime : %d秒", nowGameTime / TICK_PER_SECOND);
	}
}

SCENE_EXIT(SceneInGame)
{
	// タイトルシーンから出るときの処理
}