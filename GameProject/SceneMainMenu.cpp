#include "SceneMainMenu.h"
#include "IncludeFiles.h"

#include "SceneTitle.h"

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
	// タイトルシーンでの入力処理
	if (key->Check(SPACE))
	{
		// SPACEキーが押されたときの処理
		manager->SaveNextScene(std::make_unique<SceneTitle>());
	}

}

SCENE_UPDATE(SceneMainMenu)
{
	// タイトルシーンの更新処理
}

SCENE_DRAW(SceneMainMenu)
{
	// タイトルシーンの描画処理
	DrawString(100, 100, "MeinMenu Scene", GetColor(255, 255, 255));
}

SCENE_EXIT(SceneMainMenu)
{
	// タイトルシーンから出るときの処理
}