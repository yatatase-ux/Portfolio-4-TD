#include "SceneTitle.h"
#include "IncludeFiles.h"

#include "SceneMainMenu.h"
#include "WindowSize.h"

SceneTitle::SceneTitle()
{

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
	const bool checked = (key->Push(SPACE) || mouse->Push(MOUSE_LEFT));

	// タイトルシーンでの入力処理
	if (checked)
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