#include "SceneMainMenu.h"
#include "IncludeFiles.h"

#include "SceneInGame.h"
#include "WindowSize.h"

SceneMainMenu::SceneMainMenu()
{

}

SceneMainMenu::~SceneMainMenu()
{

}

SCENE_ENTER(SceneMainMenu)
{
	// タイトルシーンに入ったときの処理
}

SCENE_INPUT(SceneMainMenu)
{
	const bool checked = (key->Push(SPACE) || mouse->Push(MOUSE_LEFT));
	// タイトルシーンでの入力処理
	if (checked)
	{
		// SPACEキーが押されたときの処理
		manager->SaveNextScene(std::make_unique<SceneInGame>());
	}

}

SCENE_UPDATE(SceneMainMenu)
{
	// タイトルシーンの更新処理
}

SCENE_DRAW(SceneMainMenu)
{
	// タイトルシーンの描画処理
	DrawCenterString(WINDOW_W_HALF, WINDOW_H_HALF, "MainMenu Scene", GetColor(255, 255, 255), 100);
}

SCENE_EXIT(SceneMainMenu)
{
	// タイトルシーンから出るときの処理
}