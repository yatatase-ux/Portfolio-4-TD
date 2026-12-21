#pragma once
#include <memory>
#include "KeyAction.h"

class SceneBase;

class  SceneManager
{
	std::unique_ptr<SceneBase> currentScene;
	std::unique_ptr<SceneBase> nextScene;
	bool isRunning;
	float gameTime;
	KeyAction key;

public:
	SceneManager(std::unique_ptr<SceneBase> initialState);
	void SaveNextScene(std::unique_ptr<SceneBase> newState);
	void Update(float deltaTime);
	KeyAction& GetKey() { return key; };
};