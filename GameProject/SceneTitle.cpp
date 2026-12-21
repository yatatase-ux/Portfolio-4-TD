#include "SceneTitle.h"
#include "IncludeFiles.h"

#include "SceneMainMenu.h"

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
	if (key->Check(SPACE))
	{
		// SPACEキーが押されたときの処理
		manager->SaveNextScene(std::make_unique<SceneMainMenu>());
		bool check = test;
	}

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

	DrawLineAA(testPosF.x, 0.0f, testPosF.x, 1000.0f, GetColor(0, 0, 255), 5.0f);
	DrawLineAA(0.0f, testPosF.y, 1500.0f, testPosF.y, GetColor(0, 0, 255), 5.0f);
	DrawLineAA(testPosI.x, 0.0f, testPosI.x, 1000.0f, GetColor(0, 255, 0), 5.0f);
	DrawLineAA(0.0f, testPosI.y, 1500.0f, testPosI.y, GetColor(0, 255, 0), 5.0f);

	DrawCenterBox(testPosF, FloatXY(100, 100), GetColor(0, 255, 255), TRUE);
	DrawCenterString(testPosI.x, testPosI.y, "Test", GetColor(255, 255, 255), 30);
	DrawCenterFormat(testPosI.x, testPosI.y, GetColor(255, 255, 255), 30, "TestFormat");
}

SCENE_EXIT(SceneTitle)
{
	// タイトルシーンから出るときの処理
}