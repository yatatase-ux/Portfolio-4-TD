#include "SceneInGame.h"
#include "IncludeFiles.h"

#include "SceneTitle.h"
#include "WindowSize.h"

SceneInGame::SceneInGame()
{

}

SceneInGame::~SceneInGame()
{

}

SCENE_ENTER(SceneInGame)
{
	// タイトルシーンに入ったときの処理
}

SCENE_INPUT(SceneInGame)
{
	// タイトルシーンでの入力処理
	if (key->Push(SPACE))
	{
		// SPACEキーが押されたときの処理
		manager->SaveNextScene(std::make_unique<SceneTitle>());
	}

}

SCENE_UPDATE(SceneInGame)
{
	// タイトルシーンの更新処理
}

SCENE_DRAW(SceneInGame)
{
	// タイトルシーンの描画処理
	DrawCenterString(100, 20, "InGame Scene", GetColor(255, 255, 255), 20);
}

SCENE_EXIT(SceneInGame)
{
	// タイトルシーンから出るときの処理
}