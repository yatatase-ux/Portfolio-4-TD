#include "SceneTitle.h"
#include "IncludeFiles.h"

#include "SceneMainMenu.h"
#include "WindowSize.h"

SceneTitle::SceneTitle()
{
	test = false;
	testPosI = IntXY(500, 100);
	testPosF = FloatXY(1000.0f, 500.0f);
}

SceneTitle::~SceneTitle()
{

}

SCENE_ENTER(SceneTitle)
{
	// タイトルシーンに入ったときの処理
}

SCENE_INPUT(SceneTitle)
{
	// タイトルシーンでの入力処理
	if (key->Push(SPACE))
	{
		// SPACEキーが押されたときの処理
		manager->SaveNextScene(std::make_unique<SceneMainMenu>());
	}

}

SCENE_UPDATE(SceneTitle)
{
	// タイトルシーンの更新処理
}

SCENE_DRAW(SceneTitle)
{
	// タイトルシーンの描画処理
	DrawCenterString(WINDOW_W_HALF, WINDOW_H_HALF, "Title Scene", GetColor(255, 255, 255), 100);
}

SCENE_EXIT(SceneTitle)
{
	// タイトルシーンから出るときの処理
}