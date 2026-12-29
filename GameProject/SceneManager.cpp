#include "SceneManager.h"
#include "SceneBase.h"

SceneManager::SceneManager(std::unique_ptr<SceneBase> initialState)
	:currentScene(std::move(initialState)), isRunning(true)
{
	currentScene->Enter(this);
}

void SceneManager::SaveNextScene(std::unique_ptr<SceneBase> newState)
{
	nextScene = std::move(newState);
}

void SceneManager::Update()
{
	// マウスの状態は、このフレームの最初に1回だけ読む
	mouse.Update();

	currentScene->Input(this, &key, &mouse);
	currentScene->Update(this);
	currentScene->Draw();

	if (nextScene)
	{
		currentScene->Exit(this);
		currentScene = std::move(nextScene);	// ムーブしたらnullptrになる
		currentScene->Enter(this);
	}
}