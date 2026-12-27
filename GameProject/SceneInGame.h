#pragma once
#include "SceneBase.h"
#include "BattleField.h"
#include "UnitDataBase.h"

class SceneInGame : public SceneBase
{
	BattleField field;					// 戦場（戦闘ロジック）。描画のことは知らない
	float worldOriginScreenX = 100.0f;	// ワールドの原点（x = 0）が画面のどこに来るか（ピクセル）

	int tickCount = 0;		// 確認用：シーンに入ってから何 tick たったか
	int enterTimeMs = 0;	// 確認用：シーンに入った時刻（ミリ秒）

	UnitDataBase unitDatabase;	// ユニットの設計図の一覧（CSV から読み込む）
	bool unitDataLoaded = false;	// 読み込みに成功したか

public:

	SceneInGame();
	~SceneInGame();

	SCENE_CLASS(SceneInGame)
};