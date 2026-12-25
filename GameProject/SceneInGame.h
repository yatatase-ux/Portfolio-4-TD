#pragma once
#include "SceneBase.h"
#include "BattleField.h"

class SceneInGame : public SceneBase
{
	BattleField field;					// 戦場（戦闘ロジック）。描画のことは知らない
	float worldOriginScreenX = 100.0f;	// ワールドの原点（x = 0）が画面のどこに来るか（ピクセル）

public:
	SceneInGame();
	~SceneInGame();

	SCENE_CLASS(SceneInGame)
};