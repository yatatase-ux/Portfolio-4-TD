#include "SceneManager.h"
#include "SceneBase.h"

SceneManager::SceneManager(std::unique_ptr<SceneBase> initialState)
	:currentScene(std::move(initialState)), isRunning(true), gameTime(0.0f)
{
	currentScene->Enter(this);
	nextScene = nullptr;
}

void SceneManager::SaveNextScene(std::unique_ptr<SceneBase> newState)
{
	nextScene = std::move(newState);
}

void SceneManager::Update(float deltaTime)
{
	gameTime += deltaTime;

	currentScene->Input(this, &key);
	currentScene->Update(this, deltaTime);
	currentScene->Draw();

	if (nextScene && currentScene != nextScene)
	{
		currentScene->Exit(this);
		currentScene = std::move(nextScene);
		currentScene->Enter(this);
	}
}