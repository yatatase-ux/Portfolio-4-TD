#pragma once
#include <memory>
#include "KeyAction.h"
#include "MouseAction.h"

class SceneBase;

class  SceneManager
{
	std::unique_ptr<SceneBase> currentScene;
	std::unique_ptr<SceneBase> nextScene;
	bool isRunning;

	KeyAction key;
	MouseAction mouse;

public:

	SceneManager(std::unique_ptr<SceneBase> initialState);

	/// <summary>
	/// シーン遷移先の予約
	/// その場で切り替えると、実行中のシーンが破棄されて未定義動作になるため
	/// </summary>
	/// <param name="newState">次のシーン</param>
	void SaveNextScene(std::unique_ptr<SceneBase> newState);
	void Update();

	KeyAction& GetKey() { return key; };
};