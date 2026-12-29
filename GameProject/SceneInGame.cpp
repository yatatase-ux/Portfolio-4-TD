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

		// CPU 側にも ID 2 を1体出す（ステップ4で、一定の間隔で出てくるようにする）
		stage.Spawn(TEAM_ENEMY, *unit2);
	}

	const UnitData* unit3 = unitDatabase.Find(3);
	if (unit3 != nullptr)
	{
		stage.SetSlot(2, *unit3);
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
	const bool mouseLeftPushed = mouse->IsLeftPushed();

	// 決着した後に SPACE を押したら、次のシーンへ（今はタイトル。リザルト画面ができたらそちらへ）
	// CSV の読み込みに失敗したときも、SPACE で戻れるようにしておく
	if ( ( spacePushed && (stage.GetResult() != RESULT_NONE || !unitDataLoaded || DEVELOP_MODE ) ) ||
		 mouseLeftPushed && (stage.GetResult() != RESULT_NONE || !unitDataLoaded ))
	{
		manager->SaveNextScene(std::make_unique<SceneTitle>());
	}
}

SCENE_UPDATE(SceneInGame)
{
	// 戦闘を 1tick 進める（1フレームに1回 = 1tick）
	stage.Update();
}

SCENE_DRAW(SceneInGame)
{
	view.Draw(stage);

	// CSV の読み込みに失敗していたら、理由を出す
	if (!unitDataLoaded)
	{
		DrawLeftFormat(20.0f, 100.0f, GetColor(255, 80, 80), 20, "CSV読み込み失敗：%s", unitDatabase.GetErrorMessage().c_str());
	}
}

SCENE_EXIT(SceneInGame)
{
	// タイトルシーンから出るときの処理
}