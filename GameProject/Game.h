#pragma once
#include "SceneManager.h"

class Game
{

	std::unique_ptr<SceneManager> SM;

public:
	// コンストラクタ
	Game();
	// デストラクタ
	~Game();
	// ゲームループ
	void GameLoop();
};

