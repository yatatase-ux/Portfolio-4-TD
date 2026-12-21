#include "SceneTitle.h"

#include "KeyAction.h"
#include "SceneManager.h"
#include "DxLib.h"

SceneTitle::SceneTitle()
{
	test = false;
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
	}

	test = key->Check(SPACE); // SPACEキーが押されているかどうかをチェック
}

SCENE_UPDATE(SceneTitle)
{
	// タイトルシーンの更新処理
}

SCENE_DRAW(SceneTitle)
{
	// タイトルシーンの描画処理
	DrawString(100, 100, "Title Scene", GetColor(255, 255, 255));

	if (test)
	{
		DrawCircle(500, 500, 50, GetColor(255, 0, 0), TRUE);
	}
}

SCENE_EXIT(SceneTitle)
{
	// タイトルシーンから出るときの処理
}